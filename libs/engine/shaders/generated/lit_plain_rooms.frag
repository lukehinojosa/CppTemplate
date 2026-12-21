// Made from lit_plain_rooms.frag.hlsl by tools/build_shaders.py; edit that file instead. f1ba9537acc90c5d
vec3 _205;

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
    vec4 _224 = texture(texture0, pass_TEXCOORD1);
    vec4 _229 = (_224 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _230 = _229.xyz;
    vec3 _235 = _230 * ((_230 * ((_230 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _240 = normalize(pass_TEXCOORD3);
    vec3 _244 = normalize(viewPos - pass_TEXCOORD0);
    float _257;
    if ((surfaceMaps & 1) != 0)
    {
        _257 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _257 = surfaceNumbers.x;
    }
    float _268;
    if ((surfaceMaps & 4) != 0)
    {
        _268 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _268 = surfaceNumbers.y;
    }
    float _278;
    if ((surfaceMaps & 8) != 0)
    {
        _278 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _278 = 1.0;
    }
    vec3 _330;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _293 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _294 = dFdx(pass_TEXCOORD0);
        vec2 _296 = dFdx(pass_TEXCOORD1);
        vec2 _297 = dFdy(pass_TEXCOORD1);
        vec3 _298 = cross(dFdy(pass_TEXCOORD0), _240);
        vec3 _299 = cross(_240, _294);
        vec3 _304 = (_298 * _296.x) + (_299 * _297.x);
        vec3 _309 = (_298 * _296.y) + (_299 * _297.y);
        float _318 = inversesqrt(max(max(dot(_304, _304), dot(_309, _309)), 9.9999996826552253889678874634872e-21)) * ((dot(_294, _298) < 0.0) ? (-1.0) : 1.0);
        _330 = normalize((((_304 * _318) * _293.x) - ((_309 * _318) * _293.y)) + (_240 * _293.z));
    }
    else
    {
        _330 = _240;
    }
    float _331 = clamp(_268, 0.07999999821186065673828125, 1.0);
    vec3 _332 = dFdx(_330);
    vec3 _333 = dFdy(_330);
    float _338 = _331 * _331;
    float _344 = sqrt(sqrt(clamp((_338 * _338) + min(0.25 * (dot(_332, _332) + dot(_333, _333)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _346 = _235 * (1.0 - _257);
    vec3 _348 = mix(vec3(0.039999999105930328369140625), _235, vec3(_257));
    vec3 _353 = normalize(sunDirection);
    float _354 = _344 * _344;
    float _355 = max(_354, 0.02999999932944774627685546875);
    vec3 _356 = _330 * _330;
    vec3 _380 = (((ambientCube[int(_330.x < 0.0)] * _356.x) + (ambientCube[(_330.y < 0.0) ? 3 : 2] * _356.y)) + (ambientCube[(_330.z < 0.0) ? 5 : 4] * _356.z)).xyz;
    float _428;
    vec3 _429;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _389 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _394 = _240 * _240;
        vec3 _422 = ((_389 * _389) * bakedRange) * clamp(_380 / max((((ambientCube[int(_240.x < 0.0)] * _394.x) + (ambientCube[(_240.y < 0.0) ? 3 : 2] * _394.y)) + (ambientCube[(_240.z < 0.0) ? 5 : 4] * _394.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _428 = clamp(dot(_422, vec3(0.333000004291534423828125)) / max(dot(_380, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _429 = _422;
    }
    else
    {
        _428 = 1.0;
        _429 = _380;
    }
    vec3 _431 = reflect(-_244, _330);
    vec4 _433 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _344) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _434 = _433.x;
    vec2 _444 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_434 * _434, exp2((-9.27999973297119140625) * max(dot(_330, _244), 0.001000000047497451305389404296875))) * _434) + _433.y)) + _433.zw;
    vec3 _652;
    do
    {
        vec3 _599;
        bool _600;
        int _458 = 0;
        for (;;)
        {
            bool _469;
            if (_458 < 4)
            {
                _469 = _458 < roomCount;
            }
            else
            {
                _469 = false;
            }
            if (_469)
            {
                bool _485;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_458].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _485 = all(lessThan(pass_TEXCOORD0, roomHigh[_458].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _485 = false;
                }
                if (_485)
                {
                    float _492 = _431.x;
                    float _499;
                    if (_492 < 0.0)
                    {
                        _499 = min(_492, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _499 = max(_492, 9.9999997473787516355514526367188e-06);
                    }
                    float _500 = _431.y;
                    float _507;
                    if (_500 < 0.0)
                    {
                        _507 = min(_500, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _507 = max(_500, 9.9999997473787516355514526367188e-06);
                    }
                    float _508 = _431.z;
                    float _515;
                    if (_508 < 0.0)
                    {
                        _515 = min(_508, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _515 = max(_508, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _516 = vec3(_499, _507, _515);
                    vec3 _524 = max((roomLow[_458].xyz - pass_TEXCOORD0) / _516, (roomHigh[_458].xyz - pass_TEXCOORD0) / _516);
                    vec3 _537 = normalize((pass_TEXCOORD0 + (_516 * max(min(_524.x, min(_524.y, _524.z)), 0.0))) - roomPlace[_458].xyz);
                    float _541 = exp2(-floor((clamp((_344 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _547 = reflectionSize * _541;
                    vec3 _557 = _537 / vec3((abs(_537.x) + abs(_537.y)) + abs(_537.z));
                    vec2 _575;
                    if (_557.y >= 0.0)
                    {
                        _575 = _557.xz;
                    }
                    else
                    {
                        _575 = (vec2(1.0) - abs(_557.zx)) * vec2((_557.x < 0.0) ? (-1.0) : 1.0, (_557.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _599 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _541), float(_458)) + ((((((_575 * 0.5) + vec2(0.5)) * (_547 - 2.0)) + vec2(1.0)) / vec2(_547)) * _541)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _428, clamp(_344 * 2.0, 0.0, 1.0));
                    _600 = true;
                    break;
                }
                _458++;
                continue;
            }
            else
            {
                _599 = _205;
                _600 = false;
                break;
            }
        }
        if (_600)
        {
            _652 = _599;
            break;
        }
        vec3 _650;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _609 = _431 * _431;
                _650 = (((ambientCube[int(_431.x < 0.0)] * _609.x) + (ambientCube[(_431.y < 0.0) ? 3 : 2] * _609.y)) + (ambientCube[(_431.z < 0.0) ? 5 : 4] * _609.z)).xyz;
                break;
            }
            float _638 = _431.y;
            _650 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_638, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _354, 0.0199999995529651641845703125 + _354, _638)));
            break;
        } while(false);
        _652 = _650 * _428;
        break;
    } while(false);
    vec3 _655 = ((_429 * _346) + (_652 * ((_348 * _444.x) + vec3(_444.y * clamp(50.0 * _348.y, 0.0, 1.0))))) * _278;
    vec3 _978;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _901;
        do
        {
            vec3 _670 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _671 = dFdx(_670);
            vec3 _672 = dFdy(_670);
            if (shadowsEnabled == 0)
            {
                _901 = 0.0;
                break;
            }
            float _678 = dot(_240, _353);
            if (_678 <= 0.0)
            {
                _901 = 1.0;
                break;
            }
            float _682 = _670.z;
            if (_682 > 1.0)
            {
                _901 = 0.0;
                break;
            }
            float _689 = 1.0 - (32.0 * shadowTexel);
            vec2 _693 = _670.xy - vec2(0.5);
            vec2 _698 = abs((_693 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _702 = max(_698.x, _698.y) * 2.0;
            bool _709;
            if (_702 >= _689)
            {
                _709 = shadowCount > 1;
            }
            else
            {
                _709 = false;
            }
            int _710 = int(_709);
            bool _711 = false;
            bool _712 = true;
            float _728;
            if (!_709)
            {
                _728 = _702;
            }
            else
            {
                vec2 _723 = abs((_693 * shadowAreas[1].x) + shadowAreas[1].yz);
                _728 = max(_723.x, _723.y) * 2.0;
            }
            if (_728 >= _689)
            {
                _901 = 0.0;
                break;
            }
            float _737 = _671.x;
            float _738 = _672.y;
            float _740 = _671.y;
            float _741 = _672.x;
            float _744 = _671.z;
            float _746 = _672.z;
            vec3 _776 = vec3(_671.xy * shadowAreas[_710].x, _744);
            vec3 _781 = vec3(_672.xy * shadowAreas[_710].x, _746);
            int _784 = 0;
            int _785 = 0;
            float _791 = shadowTexel * 0.75;
            float _792 = _682 - ((shadowTexelDepth / shadowAreas[_710].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_678 * _678, 1.0)) / _678, ((length(vec2((_744 * _738) - (_740 * _746), (_737 * _746) - (_744 * _741))) / max(abs((_737 * _738) - (_740 * _741)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _798 = abs(_776.xy) + abs(_781.xy);
            float _802 = max(max(_798.x, _798.y), 1.0000000116860974230803549289703e-07);
            float _805 = min(1.0, (10.0 * shadowTexel) / _802);
            float _806 = 0.560000002384185791015625 * _805;
            vec3 _807 = _776 * _806;
            float _808 = 0.189999997615814208984375 * _805;
            vec3 _809 = _776 * _808;
            vec3 _810 = _781 * _806;
            vec3 _811 = _781 * _808;
            float _813 = shadowTexel * (-0.75);
            vec3 _815 = (_809 + _810) + vec3(_813, _813, 0.0);
            vec2 _819 = vec2(float(_710 - 2 * (_710 / 2)), 0.0) + vec3(((_693 * shadowAreas[_710].x) + vec2(0.5)) + shadowAreas[_710].yz, _792).xy;
            vec3 _832 = (_807 - _811) + vec3(_791, _813, 0.0);
            vec3 _846 = (_811 - _807) + vec3(_813, _791, 0.0);
            vec3 _860 = (vec3(_791, _791, 0.0) - _809) - _810;
            float _873 = 2.5 * shadowTexel;
            float _884 = clamp(((((((textureLod(shadowMap, vec3((_819 + _815.xy) * shadowSpace, _792 + min(_815.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_819 + _832.xy) * shadowSpace, _792 + min(_832.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_819 + _846.xy) * shadowSpace, _792 + min(_846.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_819 + _860.xy) * shadowSpace, _792 + min(_860.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _873 / clamp(1.5 * _802, shadowTexel * 0.3125, _873), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _885 = 2;
            int _886 = 1;
            float _900;
            if ((_709 ? 2 : 1) < shadowCount)
            {
                _900 = 1.0 - _884;
            }
            else
            {
                _900 = (1.0 - _884) * clamp((_689 - _728) * 8.3333339691162109375, 0.0, 1.0);
            }
            _901 = _900;
            break;
        } while(false);
        vec3 _906 = normalize(_353 + _244);
        vec3 _907 = cross(_330, _906);
        float _909 = clamp(dot(_353, _906), 0.0, 1.0);
        float _912 = clamp(dot(_330, _906), 0.0, 1.0) * _355;
        float _916 = _355 / (dot(_907, _907) + (_912 * _912));
        float _974;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _974 = 1.0;
                break;
            }
            vec2 _951 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _953 = abs(_951 - vec2(0.5));
            _974 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _951, 0.0).x, clamp((0.5 - max(_953.x, _953.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _978 = _655 + (((sunColor * clamp(dot(_330, _353), 0.0, 1.0)) * (_346 + (_348 * min((_916 * _916) / (max(_909 * _909, 0.100000001490116119384765625) * ((_355 * 4.0) + 2.0)), 64.0)))) * ((1.0 - _901) * _974));
    }
    else
    {
        _978 = _655;
    }
    vec3 _980;
    _980 = _978;
    vec3 _981;
    int _983 = 0;
    for (;;)
    {
        bool _993;
        if (_983 < 32)
        {
            _993 = _983 < lightCount;
        }
        else
        {
            _993 = false;
        }
        if (_993)
        {
            vec3 _998 = lightPlace[_983].xyz - pass_TEXCOORD0;
            float _999 = dot(_998, _998);
            float _1002 = lightPlace[_983].w * lightPlace[_983].w;
            if (_999 < _1002)
            {
                int _1013 = int(lightColor[_983].w);
                int _1014 = _1013 & 3;
                vec3 _1027;
                if (_1014 >= 2)
                {
                    _1027 = _998 + (lightSide[_983].xyz * clamp((-dot(_998, lightSide[_983].xyz)) / max(dot(lightSide[_983].xyz, lightSide[_983].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1027 = _998;
                }
                float _1028 = dot(_1027, _1027);
                vec3 _1031 = _1027 * inversesqrt(max(_1028, 9.9999999747524270787835121154785e-07));
                float _1032 = _999 / _1002;
                float _1035 = clamp(1.0 - (_1032 * _1032), 0.0, 1.0);
                float _1041 = (_1035 * _1035) / max(_1028, max(lightAim[_983].w * lightAim[_983].w, 0.00999999977648258209228515625));
                float _1065;
                if (_1014 == 1)
                {
                    float _1053 = clamp((dot(-_1031, lightAim[_983].xyz) - lightSide[_983].x) * lightSide[_983].y, 0.0, 1.0);
                    _1065 = _1041 * (_1053 * _1053);
                }
                else
                {
                    float _1064;
                    if (_1014 == 2)
                    {
                        _1064 = _1041 * clamp(-dot(_1031, lightAim[_983].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1064 = _1041;
                    }
                    _1065 = _1064;
                }
                bvec3 _1068 = bvec3((_1013 & 64) != 0);
                vec3 _1076 = normalize(_1031 + _244);
                vec3 _1077 = cross(_330, _1076);
                float _1079 = clamp(dot(_1031, _1076), 0.0, 1.0);
                float _1082 = clamp(dot(_330, _1076), 0.0, 1.0) * _355;
                float _1086 = _355 / (dot(_1077, _1077) + (_1082 * _1082));
                _981 = _980 + ((min(lightColor[_983].xyz * _1065, vec3(1000.0)) * clamp(dot(_330, _1031), 0.0, 1.0)) * (vec3(_1068.x ? vec3(0.0).x : _346.x, _1068.y ? vec3(0.0).y : _346.y, _1068.z ? vec3(0.0).z : _346.z) + (_348 * min((_1086 * _1086) / (max(_1079 * _1079, 0.100000001490116119384765625) * ((_355 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _981 = _980;
            }
            _980 = _981;
            _983++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1118;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1111 = texture(texture5, pass_TEXCOORD1).xyz;
        _1118 = surfaceGlow.xyz * (_1111 * ((_1111 * ((_1111 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1118 = surfaceGlow.xyz;
    }
    vec3 _1122 = (_980 + _1118) * exposure;
    vec3 _1195;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1195 = _1122;
            break;
        }
        vec3 _1130 = pass_TEXCOORD0 - viewPos;
        float _1132 = max(length(_1130), 0.001000000047497451305389404296875);
        float _1134 = dot(_1130, sunDirection) / _1132;
        float _1137 = airAhead * airAhead;
        float _1143 = inversesqrt(max((1.0 + _1137) - ((2.0 * airAhead) * _1134), 9.9999997473787516355514526367188e-05));
        float _1172 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1175 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1176 = _1175 - _1172;
        float _1190;
        if (abs(_1176) > 0.001000000047497451305389404296875)
        {
            _1190 = (exp(-_1172) - exp(-_1175)) / _1176;
        }
        else
        {
            _1190 = exp(-_1172);
        }
        _1195 = mix(((airEven * (1.0 + (_1134 * _1134))) + (airForward * ((((1.0 - _1137) * _1143) * _1143) * _1143))) + airAround, _1122, exp((-airHides) * (_1132 * _1190)));
        break;
    } while(false);
    vec3 _1233;
    if (isUnbounded != 0)
    {
        _1233 = _1195;
    }
    else
    {
        vec3 _1232;
        do
        {
            float _1208 = max(_1195.x, max(_1195.y, _1195.z));
            if (_1208 < 0.7599999904632568359375)
            {
                _1232 = _1195;
                break;
            }
            float _1214 = 1.0 - (0.0576000027358531951904296875 / (_1208 + (-0.519999980926513671875)));
            _1232 = mix(mix(vec3(_1214), (_1195 * _1214) / vec3(_1208), vec3(1.0 / ((0.1500000059604644775390625 * (_1208 - _1214)) + 1.0))), mix(_1195, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1195, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1195)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1233 = _1232;
    }
    vec3 _1305;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1305 = _1233;
            break;
        }
        vec3 _1241 = pass_TEXCOORD0 - viewPos;
        float _1246 = sqrt(dot(_1241, _1241) * dot(sunDirection.xz, sunDirection.xz));
        float _1255;
        if (_1246 > 9.9999997473787516355514526367188e-05)
        {
            _1255 = clamp(dot(_1241.xz, sunDirection.xz) / _1246, 0.0, 1.0);
        }
        else
        {
            _1255 = 0.0;
        }
        float _1282 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1285 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1286 = _1285 - _1282;
        float _1300;
        if (abs(_1286) > 0.001000000047497451305389404296875)
        {
            _1300 = (exp(-_1282) - exp(-_1285)) / _1286;
        }
        else
        {
            _1300 = exp(-_1282);
        }
        _1305 = mix(mix(fogColor, fogSunColor, vec3(_1255)) + (fogGlow * pow(clamp(dot(normalize(_1241), sunDirection), 0.0, 1.0), 12.0)), _1233, vec3(exp(((-fogThickness) * length(_1241)) * _1300)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1305, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _229.w);
}
