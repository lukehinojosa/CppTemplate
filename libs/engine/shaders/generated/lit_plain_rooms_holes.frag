// Made from lit_plain_rooms_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. c1cf19636c778ece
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
    float _226 = _225.w;
    if (_226 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _232 = _225.xyz;
    vec3 _237 = _232 * ((_232 * ((_232 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _242 = normalize(pass_TEXCOORD3);
    vec3 _246 = normalize(viewPos - pass_TEXCOORD0);
    float _259;
    if ((surfaceMaps & 1) != 0)
    {
        _259 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _259 = surfaceNumbers.x;
    }
    float _270;
    if ((surfaceMaps & 4) != 0)
    {
        _270 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _270 = surfaceNumbers.y;
    }
    float _280;
    if ((surfaceMaps & 8) != 0)
    {
        _280 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _280 = 1.0;
    }
    vec3 _332;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _295 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _296 = dFdx(pass_TEXCOORD0);
        vec2 _298 = dFdx(pass_TEXCOORD1);
        vec2 _299 = dFdy(pass_TEXCOORD1);
        vec3 _300 = cross(dFdy(pass_TEXCOORD0), _242);
        vec3 _301 = cross(_242, _296);
        vec3 _306 = (_300 * _298.x) + (_301 * _299.x);
        vec3 _311 = (_300 * _298.y) + (_301 * _299.y);
        float _320 = inversesqrt(max(max(dot(_306, _306), dot(_311, _311)), 9.9999996826552253889678874634872e-21)) * ((dot(_296, _300) < 0.0) ? (-1.0) : 1.0);
        _332 = normalize((((_306 * _320) * _295.x) - ((_311 * _320) * _295.y)) + (_242 * _295.z));
    }
    else
    {
        _332 = _242;
    }
    float _333 = clamp(_270, 0.07999999821186065673828125, 1.0);
    vec3 _334 = dFdx(_332);
    vec3 _335 = dFdy(_332);
    float _340 = _333 * _333;
    float _346 = sqrt(sqrt(clamp((_340 * _340) + min(0.25 * (dot(_334, _334) + dot(_335, _335)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _348 = _237 * (1.0 - _259);
    vec3 _350 = mix(vec3(0.039999999105930328369140625), _237, vec3(_259));
    vec3 _355 = normalize(sunDirection);
    float _356 = _346 * _346;
    float _357 = max(_356, 0.02999999932944774627685546875);
    vec3 _358 = _332 * _332;
    vec3 _382 = (((ambientCube[int(_332.x < 0.0)] * _358.x) + (ambientCube[(_332.y < 0.0) ? 3 : 2] * _358.y)) + (ambientCube[(_332.z < 0.0) ? 5 : 4] * _358.z)).xyz;
    float _430;
    vec3 _431;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _391 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _396 = _242 * _242;
        vec3 _424 = ((_391 * _391) * bakedRange) * clamp(_382 / max((((ambientCube[int(_242.x < 0.0)] * _396.x) + (ambientCube[(_242.y < 0.0) ? 3 : 2] * _396.y)) + (ambientCube[(_242.z < 0.0) ? 5 : 4] * _396.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _430 = clamp(dot(_424, vec3(0.333000004291534423828125)) / max(dot(_382, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _431 = _424;
    }
    else
    {
        _430 = 1.0;
        _431 = _382;
    }
    vec3 _433 = reflect(-_246, _332);
    vec4 _435 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _346) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _436 = _435.x;
    vec2 _446 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_436 * _436, exp2((-9.27999973297119140625) * max(dot(_332, _246), 0.001000000047497451305389404296875))) * _436) + _435.y)) + _435.zw;
    vec3 _654;
    do
    {
        vec3 _601;
        bool _602;
        int _460 = 0;
        for (;;)
        {
            bool _471;
            if (_460 < 4)
            {
                _471 = _460 < roomCount;
            }
            else
            {
                _471 = false;
            }
            if (_471)
            {
                bool _487;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_460].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _487 = all(lessThan(pass_TEXCOORD0, roomHigh[_460].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _487 = false;
                }
                if (_487)
                {
                    float _494 = _433.x;
                    float _501;
                    if (_494 < 0.0)
                    {
                        _501 = min(_494, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _501 = max(_494, 9.9999997473787516355514526367188e-06);
                    }
                    float _502 = _433.y;
                    float _509;
                    if (_502 < 0.0)
                    {
                        _509 = min(_502, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _509 = max(_502, 9.9999997473787516355514526367188e-06);
                    }
                    float _510 = _433.z;
                    float _517;
                    if (_510 < 0.0)
                    {
                        _517 = min(_510, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _517 = max(_510, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _518 = vec3(_501, _509, _517);
                    vec3 _526 = max((roomLow[_460].xyz - pass_TEXCOORD0) / _518, (roomHigh[_460].xyz - pass_TEXCOORD0) / _518);
                    vec3 _539 = normalize((pass_TEXCOORD0 + (_518 * max(min(_526.x, min(_526.y, _526.z)), 0.0))) - roomPlace[_460].xyz);
                    float _543 = exp2(-floor((clamp((_346 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _549 = reflectionSize * _543;
                    vec3 _559 = _539 / vec3((abs(_539.x) + abs(_539.y)) + abs(_539.z));
                    vec2 _577;
                    if (_559.y >= 0.0)
                    {
                        _577 = _559.xz;
                    }
                    else
                    {
                        _577 = (vec2(1.0) - abs(_559.zx)) * vec2((_559.x < 0.0) ? (-1.0) : 1.0, (_559.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _601 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _543), float(_460)) + ((((((_577 * 0.5) + vec2(0.5)) * (_549 - 2.0)) + vec2(1.0)) / vec2(_549)) * _543)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _430, clamp(_346 * 2.0, 0.0, 1.0));
                    _602 = true;
                    break;
                }
                _460++;
                continue;
            }
            else
            {
                _601 = _201;
                _602 = false;
                break;
            }
        }
        if (_602)
        {
            _654 = _601;
            break;
        }
        vec3 _652;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _611 = _433 * _433;
                _652 = (((ambientCube[int(_433.x < 0.0)] * _611.x) + (ambientCube[(_433.y < 0.0) ? 3 : 2] * _611.y)) + (ambientCube[(_433.z < 0.0) ? 5 : 4] * _611.z)).xyz;
                break;
            }
            float _640 = _433.y;
            _652 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_640, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _356, 0.0199999995529651641845703125 + _356, _640)));
            break;
        } while(false);
        _654 = _652 * _430;
        break;
    } while(false);
    vec3 _657 = ((_431 * _348) + (_654 * ((_350 * _446.x) + vec3(_446.y * clamp(50.0 * _350.y, 0.0, 1.0))))) * _280;
    vec3 _980;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _667 = normalize(_355 + _246);
        vec3 _668 = cross(_332, _667);
        float _670 = clamp(dot(_355, _667), 0.0, 1.0);
        float _673 = clamp(dot(_332, _667), 0.0, 1.0) * _357;
        float _677 = _357 / (dot(_668, _668) + (_673 * _673));
        float _929;
        do
        {
            vec3 _698 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _699 = dFdx(_698);
            vec3 _700 = dFdy(_698);
            if (shadowsEnabled == 0)
            {
                _929 = 0.0;
                break;
            }
            float _706 = dot(_242, _355);
            if (_706 <= 0.0)
            {
                _929 = 1.0;
                break;
            }
            float _710 = _698.z;
            if (_710 > 1.0)
            {
                _929 = 0.0;
                break;
            }
            float _717 = 1.0 - (20.0 * shadowTexel);
            vec2 _721 = _698.xy - vec2(0.5);
            vec2 _726 = abs((_721 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _730 = max(_726.x, _726.y) * 2.0;
            bool _737;
            if (_730 >= _717)
            {
                _737 = shadowCount > 1;
            }
            else
            {
                _737 = false;
            }
            int _738 = int(_737);
            bool _739 = false;
            bool _740 = true;
            float _756;
            if (!_737)
            {
                _756 = _730;
            }
            else
            {
                vec2 _751 = abs((_721 * shadowAreas[1].x) + shadowAreas[1].yz);
                _756 = max(_751.x, _751.y) * 2.0;
            }
            if (_756 >= _717)
            {
                _929 = 0.0;
                break;
            }
            float _765 = _699.x;
            float _766 = _700.y;
            float _768 = _699.y;
            float _769 = _700.x;
            float _772 = _699.z;
            float _774 = _700.z;
            vec3 _804 = vec3(_699.xy * shadowAreas[_738].x, _772);
            vec3 _809 = vec3(_700.xy * shadowAreas[_738].x, _774);
            int _812 = 0;
            int _813 = 0;
            float _819 = shadowTexel * 0.75;
            float _820 = _710 - ((shadowTexelDepth / shadowAreas[_738].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_706 * _706, 1.0)) / _706, ((length(vec2((_772 * _766) - (_768 * _774), (_765 * _774) - (_772 * _769))) / max(abs((_765 * _766) - (_768 * _769)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _826 = abs(_804.xy) + abs(_809.xy);
            float _830 = max(max(_826.x, _826.y), 1.0000000116860974230803549289703e-07);
            float _833 = min(1.0, (10.0 * shadowTexel) / _830);
            float _834 = 0.560000002384185791015625 * _833;
            vec3 _835 = _804 * _834;
            float _836 = 0.189999997615814208984375 * _833;
            vec3 _837 = _804 * _836;
            vec3 _838 = _809 * _834;
            vec3 _839 = _809 * _836;
            float _841 = shadowTexel * (-0.75);
            vec3 _843 = (_837 + _838) + vec3(_841, _841, 0.0);
            vec2 _847 = vec2(float(_738 - 2 * (_738 / 2)), 0.0) + vec3(((_721 * shadowAreas[_738].x) + vec2(0.5)) + shadowAreas[_738].yz, _820).xy;
            vec3 _860 = (_835 - _839) + vec3(_819, _841, 0.0);
            vec3 _874 = (_839 - _835) + vec3(_841, _819, 0.0);
            vec3 _888 = (vec3(_819, _819, 0.0) - _837) - _838;
            float _901 = 2.5 * shadowTexel;
            float _912 = clamp(((((((textureLod(shadowMap, vec3((_847 + _843.xy) * shadowSpace, _820 + min(_843.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_847 + _860.xy) * shadowSpace, _820 + min(_860.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_847 + _874.xy) * shadowSpace, _820 + min(_874.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_847 + _888.xy) * shadowSpace, _820 + min(_888.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _901 / clamp(1.5 * _830, shadowTexel * 0.3125, _901), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _913 = 2;
            int _914 = 1;
            float _928;
            if ((_737 ? 2 : 1) < shadowCount)
            {
                _928 = 1.0 - _912;
            }
            else
            {
                _928 = (1.0 - _912) * clamp((_717 - _756) * 8.3333339691162109375, 0.0, 1.0);
            }
            _929 = _928;
            break;
        } while(false);
        float _976;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _976 = 1.0;
                break;
            }
            vec2 _953 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _955 = abs(_953 - vec2(0.5));
            _976 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _953, 0.0).x, clamp((0.5 - max(_955.x, _955.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _980 = _657 + (((sunColor * clamp(dot(_332, _355), 0.0, 1.0)) * (_348 + (_350 * min((_677 * _677) / (max(_670 * _670, 0.100000001490116119384765625) * ((_357 * 4.0) + 2.0)), 64.0)))) * ((1.0 - _929) * _976));
    }
    else
    {
        _980 = _657;
    }
    vec3 _982;
    _982 = _980;
    vec3 _983;
    int _985 = 0;
    for (;;)
    {
        bool _995;
        if (_985 < 32)
        {
            _995 = _985 < lightCount;
        }
        else
        {
            _995 = false;
        }
        if (_995)
        {
            vec3 _1000 = lightPlace[_985].xyz - pass_TEXCOORD0;
            float _1001 = dot(_1000, _1000);
            float _1004 = lightPlace[_985].w * lightPlace[_985].w;
            if (_1001 < _1004)
            {
                int _1015 = int(lightColor[_985].w);
                int _1016 = _1015 & 3;
                vec3 _1029;
                if (_1016 >= 2)
                {
                    _1029 = _1000 + (lightSide[_985].xyz * clamp((-dot(_1000, lightSide[_985].xyz)) / max(dot(lightSide[_985].xyz, lightSide[_985].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1029 = _1000;
                }
                float _1030 = dot(_1029, _1029);
                vec3 _1033 = _1029 * inversesqrt(max(_1030, 9.9999999747524270787835121154785e-07));
                float _1034 = _1001 / _1004;
                float _1037 = clamp(1.0 - (_1034 * _1034), 0.0, 1.0);
                float _1043 = (_1037 * _1037) / max(_1030, max(lightAim[_985].w * lightAim[_985].w, 0.00999999977648258209228515625));
                float _1067;
                if (_1016 == 1)
                {
                    float _1055 = clamp((dot(-_1033, lightAim[_985].xyz) - lightSide[_985].x) * lightSide[_985].y, 0.0, 1.0);
                    _1067 = _1043 * (_1055 * _1055);
                }
                else
                {
                    float _1066;
                    if (_1016 == 2)
                    {
                        _1066 = _1043 * clamp(-dot(_1033, lightAim[_985].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1066 = _1043;
                    }
                    _1067 = _1066;
                }
                bvec3 _1070 = bvec3((_1015 & 64) != 0);
                vec3 _1078 = normalize(_1033 + _246);
                vec3 _1079 = cross(_332, _1078);
                float _1081 = clamp(dot(_1033, _1078), 0.0, 1.0);
                float _1084 = clamp(dot(_332, _1078), 0.0, 1.0) * _357;
                float _1088 = _357 / (dot(_1079, _1079) + (_1084 * _1084));
                _983 = _982 + ((min(lightColor[_985].xyz * _1067, vec3(1000.0)) * clamp(dot(_332, _1033), 0.0, 1.0)) * (vec3(_1070.x ? vec3(0.0).x : _348.x, _1070.y ? vec3(0.0).y : _348.y, _1070.z ? vec3(0.0).z : _348.z) + (_350 * min((_1088 * _1088) / (max(_1081 * _1081, 0.100000001490116119384765625) * ((_357 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _983 = _982;
            }
            _982 = _983;
            _985++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1120;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1113 = texture(texture5, pass_TEXCOORD1).xyz;
        _1120 = surfaceGlow.xyz * (_1113 * ((_1113 * ((_1113 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1120 = surfaceGlow.xyz;
    }
    vec3 _1124 = (_982 + _1120) * exposure;
    vec3 _1197;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1197 = _1124;
            break;
        }
        vec3 _1132 = pass_TEXCOORD0 - viewPos;
        float _1134 = max(length(_1132), 0.001000000047497451305389404296875);
        float _1136 = dot(_1132, sunDirection) / _1134;
        float _1139 = airAhead * airAhead;
        float _1145 = inversesqrt(max((1.0 + _1139) - ((2.0 * airAhead) * _1136), 9.9999997473787516355514526367188e-05));
        float _1174 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1177 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1178 = _1177 - _1174;
        float _1192;
        if (abs(_1178) > 0.001000000047497451305389404296875)
        {
            _1192 = (exp(-_1174) - exp(-_1177)) / _1178;
        }
        else
        {
            _1192 = exp(-_1174);
        }
        _1197 = mix(((airEven * (1.0 + (_1136 * _1136))) + (airForward * ((((1.0 - _1139) * _1145) * _1145) * _1145))) + airAround, _1124, exp((-airHides) * (_1134 * _1192)));
        break;
    } while(false);
    vec3 _1235;
    if (isUnbounded != 0)
    {
        _1235 = _1197;
    }
    else
    {
        vec3 _1234;
        do
        {
            float _1210 = max(_1197.x, max(_1197.y, _1197.z));
            if (_1210 < 0.7599999904632568359375)
            {
                _1234 = _1197;
                break;
            }
            float _1216 = 1.0 - (0.0576000027358531951904296875 / (_1210 + (-0.519999980926513671875)));
            _1234 = mix(mix(vec3(_1216), (_1197 * _1216) / vec3(_1210), vec3(1.0 / ((0.1500000059604644775390625 * (_1210 - _1216)) + 1.0))), mix(_1197, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1197, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1197)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1235 = _1234;
    }
    vec3 _1307;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1307 = _1235;
            break;
        }
        vec3 _1243 = pass_TEXCOORD0 - viewPos;
        float _1248 = sqrt(dot(_1243, _1243) * dot(sunDirection.xz, sunDirection.xz));
        float _1257;
        if (_1248 > 9.9999997473787516355514526367188e-05)
        {
            _1257 = clamp(dot(_1243.xz, sunDirection.xz) / _1248, 0.0, 1.0);
        }
        else
        {
            _1257 = 0.0;
        }
        float _1284 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1287 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1288 = _1287 - _1284;
        float _1302;
        if (abs(_1288) > 0.001000000047497451305389404296875)
        {
            _1302 = (exp(-_1284) - exp(-_1287)) / _1288;
        }
        else
        {
            _1302 = exp(-_1284);
        }
        _1307 = mix(mix(fogColor, fogSunColor, vec3(_1257)) + (fogGlow * pow(clamp(dot(normalize(_1243), sunDirection), 0.0, 1.0), 12.0)), _1235, vec3(exp(((-fogThickness) * length(_1243)) * _1302)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1307, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _226);
}
