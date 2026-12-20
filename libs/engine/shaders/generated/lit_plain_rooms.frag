// Made from lit_plain_rooms.frag.hlsl by tools/build_shaders.py; edit that file instead. 1c61c9bbdc754081
vec3 _201;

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

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
INSIDE in vec4 pass_TEXCOORD2;
INSIDE in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _220 = texture(texture0, pass_TEXCOORD1);
    vec4 _225 = (_220 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _226 = _225.xyz;
    vec3 _231 = _226 * ((_226 * ((_226 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _236 = normalize(pass_TEXCOORD3);
    vec3 _240 = normalize(viewPos - pass_TEXCOORD0);
    float _253;
    if ((surfaceMaps & 1) != 0)
    {
        _253 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _253 = surfaceNumbers.x;
    }
    float _264;
    if ((surfaceMaps & 4) != 0)
    {
        _264 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _264 = surfaceNumbers.y;
    }
    float _274;
    if ((surfaceMaps & 8) != 0)
    {
        _274 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _274 = 1.0;
    }
    vec3 _326;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _289 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _290 = dFdx(pass_TEXCOORD0);
        vec2 _292 = dFdx(pass_TEXCOORD1);
        vec2 _293 = dFdy(pass_TEXCOORD1);
        vec3 _294 = cross(dFdy(pass_TEXCOORD0), _236);
        vec3 _295 = cross(_236, _290);
        vec3 _300 = (_294 * _292.x) + (_295 * _293.x);
        vec3 _305 = (_294 * _292.y) + (_295 * _293.y);
        float _314 = inversesqrt(max(max(dot(_300, _300), dot(_305, _305)), 9.9999996826552253889678874634872e-21)) * ((dot(_290, _294) < 0.0) ? (-1.0) : 1.0);
        _326 = normalize((((_300 * _314) * _289.x) - ((_305 * _314) * _289.y)) + (_236 * _289.z));
    }
    else
    {
        _326 = _236;
    }
    float _327 = clamp(_264, 0.07999999821186065673828125, 1.0);
    vec3 _328 = dFdx(_326);
    vec3 _329 = dFdy(_326);
    float _334 = _327 * _327;
    float _340 = sqrt(sqrt(clamp((_334 * _334) + min(0.25 * (dot(_328, _328) + dot(_329, _329)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _342 = _231 * (1.0 - _253);
    vec3 _344 = mix(vec3(0.039999999105930328369140625), _231, vec3(_253));
    vec3 _349 = normalize(sunDirection);
    float _350 = _340 * _340;
    float _351 = max(_350, 0.02999999932944774627685546875);
    vec3 _352 = _326 * _326;
    vec3 _376 = (((ambientCube[int(_326.x < 0.0)] * _352.x) + (ambientCube[(_326.y < 0.0) ? 3 : 2] * _352.y)) + (ambientCube[(_326.z < 0.0) ? 5 : 4] * _352.z)).xyz;
    float _424;
    vec3 _425;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _385 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _390 = _236 * _236;
        vec3 _418 = ((_385 * _385) * bakedRange) * clamp(_376 / max((((ambientCube[int(_236.x < 0.0)] * _390.x) + (ambientCube[(_236.y < 0.0) ? 3 : 2] * _390.y)) + (ambientCube[(_236.z < 0.0) ? 5 : 4] * _390.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _424 = clamp(dot(_418, vec3(0.333000004291534423828125)) / max(dot(_376, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _425 = _418;
    }
    else
    {
        _424 = 1.0;
        _425 = _376;
    }
    vec3 _427 = reflect(-_240, _326);
    vec4 _429 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _340) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _430 = _429.x;
    vec2 _440 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_430 * _430, exp2((-9.27999973297119140625) * max(dot(_326, _240), 0.001000000047497451305389404296875))) * _430) + _429.y)) + _429.zw;
    vec3 _648;
    do
    {
        vec3 _595;
        bool _596;
        int _454 = 0;
        for (;;)
        {
            bool _465;
            if (_454 < 4)
            {
                _465 = _454 < roomCount;
            }
            else
            {
                _465 = false;
            }
            if (_465)
            {
                bool _481;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_454].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _481 = all(lessThan(pass_TEXCOORD0, roomHigh[_454].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _481 = false;
                }
                if (_481)
                {
                    float _488 = _427.x;
                    float _495;
                    if (_488 < 0.0)
                    {
                        _495 = min(_488, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _495 = max(_488, 9.9999997473787516355514526367188e-06);
                    }
                    float _496 = _427.y;
                    float _503;
                    if (_496 < 0.0)
                    {
                        _503 = min(_496, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _503 = max(_496, 9.9999997473787516355514526367188e-06);
                    }
                    float _504 = _427.z;
                    float _511;
                    if (_504 < 0.0)
                    {
                        _511 = min(_504, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _511 = max(_504, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _512 = vec3(_495, _503, _511);
                    vec3 _520 = max((roomLow[_454].xyz - pass_TEXCOORD0) / _512, (roomHigh[_454].xyz - pass_TEXCOORD0) / _512);
                    vec3 _533 = normalize((pass_TEXCOORD0 + (_512 * max(min(_520.x, min(_520.y, _520.z)), 0.0))) - roomPlace[_454].xyz);
                    float _537 = exp2(-floor((clamp((_340 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _543 = reflectionSize * _537;
                    vec3 _553 = _533 / vec3((abs(_533.x) + abs(_533.y)) + abs(_533.z));
                    vec2 _571;
                    if (_553.y >= 0.0)
                    {
                        _571 = _553.xz;
                    }
                    else
                    {
                        _571 = (vec2(1.0) - abs(_553.zx)) * vec2((_553.x < 0.0) ? (-1.0) : 1.0, (_553.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _595 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _537), float(_454)) + ((((((_571 * 0.5) + vec2(0.5)) * (_543 - 2.0)) + vec2(1.0)) / vec2(_543)) * _537)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _424, clamp(_340 * 2.0, 0.0, 1.0));
                    _596 = true;
                    break;
                }
                _454++;
                continue;
            }
            else
            {
                _595 = _201;
                _596 = false;
                break;
            }
        }
        if (_596)
        {
            _648 = _595;
            break;
        }
        vec3 _646;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _605 = _427 * _427;
                _646 = (((ambientCube[int(_427.x < 0.0)] * _605.x) + (ambientCube[(_427.y < 0.0) ? 3 : 2] * _605.y)) + (ambientCube[(_427.z < 0.0) ? 5 : 4] * _605.z)).xyz;
                break;
            }
            float _634 = _427.y;
            _646 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_634, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _350, 0.0199999995529651641845703125 + _350, _634)));
            break;
        } while(false);
        _648 = _646 * _424;
        break;
    } while(false);
    vec3 _651 = ((_425 * _342) + (_648 * ((_344 * _440.x) + vec3(_440.y * clamp(50.0 * _344.y, 0.0, 1.0))))) * _274;
    vec3 _974;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _661 = normalize(_349 + _240);
        vec3 _662 = cross(_326, _661);
        float _664 = clamp(dot(_349, _661), 0.0, 1.0);
        float _667 = clamp(dot(_326, _661), 0.0, 1.0) * _351;
        float _671 = _351 / (dot(_662, _662) + (_667 * _667));
        float _923;
        do
        {
            vec3 _692 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _693 = dFdx(_692);
            vec3 _694 = dFdy(_692);
            if (shadowsEnabled == 0)
            {
                _923 = 0.0;
                break;
            }
            float _700 = dot(_236, _349);
            if (_700 <= 0.0)
            {
                _923 = 1.0;
                break;
            }
            float _704 = _692.z;
            if (_704 > 1.0)
            {
                _923 = 0.0;
                break;
            }
            float _711 = 1.0 - (20.0 * shadowTexel);
            vec2 _715 = _692.xy - vec2(0.5);
            vec2 _720 = abs((_715 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _724 = max(_720.x, _720.y) * 2.0;
            bool _731;
            if (_724 >= _711)
            {
                _731 = shadowCount > 1;
            }
            else
            {
                _731 = false;
            }
            int _732 = int(_731);
            bool _733 = false;
            bool _734 = true;
            float _750;
            if (!_731)
            {
                _750 = _724;
            }
            else
            {
                vec2 _745 = abs((_715 * shadowAreas[1].x) + shadowAreas[1].yz);
                _750 = max(_745.x, _745.y) * 2.0;
            }
            if (_750 >= _711)
            {
                _923 = 0.0;
                break;
            }
            float _759 = _693.x;
            float _760 = _694.y;
            float _762 = _693.y;
            float _763 = _694.x;
            float _766 = _693.z;
            float _768 = _694.z;
            vec3 _798 = vec3(_693.xy * shadowAreas[_732].x, _766);
            vec3 _803 = vec3(_694.xy * shadowAreas[_732].x, _768);
            int _806 = 0;
            int _807 = 0;
            float _813 = shadowTexel * 0.75;
            float _814 = _704 - ((shadowTexelDepth / shadowAreas[_732].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_700 * _700, 1.0)) / _700, ((length(vec2((_766 * _760) - (_762 * _768), (_759 * _768) - (_766 * _763))) / max(abs((_759 * _760) - (_762 * _763)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _820 = abs(_798.xy) + abs(_803.xy);
            float _824 = max(max(_820.x, _820.y), 1.0000000116860974230803549289703e-07);
            float _827 = min(1.0, (10.0 * shadowTexel) / _824);
            float _828 = 0.560000002384185791015625 * _827;
            vec3 _829 = _798 * _828;
            float _830 = 0.189999997615814208984375 * _827;
            vec3 _831 = _798 * _830;
            vec3 _832 = _803 * _828;
            vec3 _833 = _803 * _830;
            float _835 = shadowTexel * (-0.75);
            vec3 _837 = (_831 + _832) + vec3(_835, _835, 0.0);
            vec2 _841 = vec2(float(_732 - 2 * (_732 / 2)), 0.0) + vec3(((_715 * shadowAreas[_732].x) + vec2(0.5)) + shadowAreas[_732].yz, _814).xy;
            vec3 _854 = (_829 - _833) + vec3(_813, _835, 0.0);
            vec3 _868 = (_833 - _829) + vec3(_835, _813, 0.0);
            vec3 _882 = (vec3(_813, _813, 0.0) - _831) - _832;
            float _895 = 2.5 * shadowTexel;
            float _906 = clamp(((((((textureLod(shadowMap, vec3((_841 + _837.xy) * shadowSpace, _814 + min(_837.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_841 + _854.xy) * shadowSpace, _814 + min(_854.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_841 + _868.xy) * shadowSpace, _814 + min(_868.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_841 + _882.xy) * shadowSpace, _814 + min(_882.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _895 / clamp(1.5 * _824, shadowTexel * 0.3125, _895), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _907 = 2;
            int _908 = 1;
            float _922;
            if ((_731 ? 2 : 1) < shadowCount)
            {
                _922 = 1.0 - _906;
            }
            else
            {
                _922 = (1.0 - _906) * clamp((_711 - _750) * 8.3333339691162109375, 0.0, 1.0);
            }
            _923 = _922;
            break;
        } while(false);
        float _970;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _970 = 1.0;
                break;
            }
            vec2 _947 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _949 = abs(_947 - vec2(0.5));
            _970 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _947, 0.0).x, clamp((0.5 - max(_949.x, _949.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _974 = _651 + (((sunColor * clamp(dot(_326, _349), 0.0, 1.0)) * (_342 + (_344 * min((_671 * _671) / (max(_664 * _664, 0.100000001490116119384765625) * ((_351 * 4.0) + 2.0)), 64.0)))) * ((1.0 - _923) * _970));
    }
    else
    {
        _974 = _651;
    }
    vec3 _976;
    _976 = _974;
    vec3 _977;
    int _979 = 0;
    for (;;)
    {
        bool _989;
        if (_979 < 32)
        {
            _989 = _979 < lightCount;
        }
        else
        {
            _989 = false;
        }
        if (_989)
        {
            vec3 _994 = lightPlace[_979].xyz - pass_TEXCOORD0;
            float _995 = dot(_994, _994);
            float _998 = lightPlace[_979].w * lightPlace[_979].w;
            if (_995 < _998)
            {
                int _1009 = int(lightColor[_979].w);
                int _1010 = _1009 & 3;
                vec3 _1023;
                if (_1010 >= 2)
                {
                    _1023 = _994 + (lightSide[_979].xyz * clamp((-dot(_994, lightSide[_979].xyz)) / max(dot(lightSide[_979].xyz, lightSide[_979].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1023 = _994;
                }
                float _1024 = dot(_1023, _1023);
                vec3 _1027 = _1023 * inversesqrt(max(_1024, 9.9999999747524270787835121154785e-07));
                float _1028 = _995 / _998;
                float _1031 = clamp(1.0 - (_1028 * _1028), 0.0, 1.0);
                float _1037 = (_1031 * _1031) / max(_1024, max(lightAim[_979].w * lightAim[_979].w, 0.00999999977648258209228515625));
                float _1061;
                if (_1010 == 1)
                {
                    float _1049 = clamp((dot(-_1027, lightAim[_979].xyz) - lightSide[_979].x) * lightSide[_979].y, 0.0, 1.0);
                    _1061 = _1037 * (_1049 * _1049);
                }
                else
                {
                    float _1060;
                    if (_1010 == 2)
                    {
                        _1060 = _1037 * clamp(-dot(_1027, lightAim[_979].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1060 = _1037;
                    }
                    _1061 = _1060;
                }
                bvec3 _1064 = bvec3((_1009 & 64) != 0);
                vec3 _1072 = normalize(_1027 + _240);
                vec3 _1073 = cross(_326, _1072);
                float _1075 = clamp(dot(_1027, _1072), 0.0, 1.0);
                float _1078 = clamp(dot(_326, _1072), 0.0, 1.0) * _351;
                float _1082 = _351 / (dot(_1073, _1073) + (_1078 * _1078));
                _977 = _976 + ((min(lightColor[_979].xyz * _1061, vec3(1000.0)) * clamp(dot(_326, _1027), 0.0, 1.0)) * (vec3(_1064.x ? vec3(0.0).x : _342.x, _1064.y ? vec3(0.0).y : _342.y, _1064.z ? vec3(0.0).z : _342.z) + (_344 * min((_1082 * _1082) / (max(_1075 * _1075, 0.100000001490116119384765625) * ((_351 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _977 = _976;
            }
            _976 = _977;
            _979++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1114;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1107 = texture(texture5, pass_TEXCOORD1).xyz;
        _1114 = surfaceGlow.xyz * (_1107 * ((_1107 * ((_1107 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1114 = surfaceGlow.xyz;
    }
    vec3 _1118 = (_976 + _1114) * exposure;
    vec3 _1191;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1191 = _1118;
            break;
        }
        vec3 _1126 = pass_TEXCOORD0 - viewPos;
        float _1128 = max(length(_1126), 0.001000000047497451305389404296875);
        float _1130 = dot(_1126, sunDirection) / _1128;
        float _1133 = airAhead * airAhead;
        float _1139 = inversesqrt(max((1.0 + _1133) - ((2.0 * airAhead) * _1130), 9.9999997473787516355514526367188e-05));
        float _1168 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1171 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1172 = _1171 - _1168;
        float _1186;
        if (abs(_1172) > 0.001000000047497451305389404296875)
        {
            _1186 = (exp(-_1168) - exp(-_1171)) / _1172;
        }
        else
        {
            _1186 = exp(-_1168);
        }
        _1191 = mix(((airEven * (1.0 + (_1130 * _1130))) + (airForward * ((((1.0 - _1133) * _1139) * _1139) * _1139))) + airAround, _1118, exp((-airHides) * (_1128 * _1186)));
        break;
    } while(false);
    vec3 _1229;
    if (isUnbounded != 0)
    {
        _1229 = _1191;
    }
    else
    {
        vec3 _1228;
        do
        {
            float _1204 = max(_1191.x, max(_1191.y, _1191.z));
            if (_1204 < 0.7599999904632568359375)
            {
                _1228 = _1191;
                break;
            }
            float _1210 = 1.0 - (0.0576000027358531951904296875 / (_1204 + (-0.519999980926513671875)));
            _1228 = mix(mix(vec3(_1210), (_1191 * _1210) / vec3(_1204), vec3(1.0 / ((0.1500000059604644775390625 * (_1204 - _1210)) + 1.0))), mix(_1191, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1191, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1191)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1229 = _1228;
    }
    vec3 _1301;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1301 = _1229;
            break;
        }
        vec3 _1237 = pass_TEXCOORD0 - viewPos;
        float _1242 = sqrt(dot(_1237, _1237) * dot(sunDirection.xz, sunDirection.xz));
        float _1251;
        if (_1242 > 9.9999997473787516355514526367188e-05)
        {
            _1251 = clamp(dot(_1237.xz, sunDirection.xz) / _1242, 0.0, 1.0);
        }
        else
        {
            _1251 = 0.0;
        }
        float _1278 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1281 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1282 = _1281 - _1278;
        float _1296;
        if (abs(_1282) > 0.001000000047497451305389404296875)
        {
            _1296 = (exp(-_1278) - exp(-_1281)) / _1282;
        }
        else
        {
            _1296 = exp(-_1278);
        }
        _1301 = mix(mix(fogColor, fogSunColor, vec3(_1251)) + (fogGlow * pow(clamp(dot(normalize(_1237), sunDirection), 0.0, 1.0), 12.0)), _1229, vec3(exp(((-fogThickness) * length(_1237)) * _1296)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1301, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _225.w);
}
