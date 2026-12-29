// Made from lit_plain_rooms_capsules_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 011eb563bc15ddc8
vec3 _217;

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
uniform vec3 patchCentre;
uniform float patchCell;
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
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _236 = texture(texture0, pass_TEXCOORD1);
    vec4 _241 = (_236 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _242 = _241.w;
    if (_242 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _248 = _241.xyz;
    vec3 _253 = _248 * ((_248 * ((_248 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _258 = normalize(pass_TEXCOORD3);
    vec3 _262 = normalize(viewPos - pass_TEXCOORD0);
    float _275;
    if ((surfaceMaps & 1) != 0)
    {
        _275 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _275 = surfaceNumbers.x;
    }
    float _286;
    if ((surfaceMaps & 4) != 0)
    {
        _286 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _286 = surfaceNumbers.y;
    }
    float _296;
    if ((surfaceMaps & 8) != 0)
    {
        _296 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _296 = 1.0;
    }
    vec3 _348;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _311 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _312 = dFdx(pass_TEXCOORD1);
        vec2 _313 = dFdy(pass_TEXCOORD1);
        vec3 _314 = dFdx(pass_TEXCOORD0);
        vec3 _316 = cross(dFdy(pass_TEXCOORD0), _258);
        vec3 _317 = cross(_258, _314);
        vec3 _322 = (_316 * _312.x) + (_317 * _313.x);
        vec3 _327 = (_316 * _312.y) + (_317 * _313.y);
        float _336 = inversesqrt(max(max(dot(_322, _322), dot(_327, _327)), 9.9999996826552253889678874634872e-21)) * ((dot(_314, _316) < 0.0) ? (-1.0) : 1.0);
        _348 = normalize((((_322 * _336) * _311.x) - ((_327 * _336) * _311.y)) + (_258 * _311.z));
    }
    else
    {
        _348 = _258;
    }
    float _349 = clamp(_286, 0.07999999821186065673828125, 1.0);
    vec3 _350 = dFdx(_348);
    vec3 _351 = dFdy(_348);
    float _356 = _349 * _349;
    float _362 = sqrt(sqrt(clamp((_356 * _356) + min(0.25 * (dot(_350, _350) + dot(_351, _351)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _364 = _253 * (1.0 - _275);
    vec3 _371 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _253, vec3(_275));
    vec3 _376 = normalize(sunDirection);
    float _377 = _362 * _362;
    float _378 = max(_377, 0.02999999932944774627685546875);
    vec3 _379 = _348 * _348;
    float _385 = _379.x;
    float _392 = _379.y;
    float _400 = _379.z;
    vec3 _403 = (((ambientCube[int(_348.x < 0.0)] * _385) + (ambientCube[(_348.y < 0.0) ? 3 : 2] * _392)) + (ambientCube[(_348.z < 0.0) ? 5 : 4] * _400)).xyz;
    float _451;
    vec3 _452;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _412 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _417 = _258 * _258;
        vec3 _445 = ((_412 * _412) * bakedRange) * clamp(_403 / max((((ambientCube[int(_258.x < 0.0)] * _417.x) + (ambientCube[(_258.y < 0.0) ? 3 : 2] * _417.y)) + (ambientCube[(_258.z < 0.0) ? 5 : 4] * _417.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _451 = clamp(dot(_445, vec3(0.333000004291534423828125)) / max(dot(_403, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _452 = _445;
    }
    else
    {
        _451 = 1.0;
        _452 = _403;
    }
    vec3 _458 = reflect(-_262, _348);
    vec4 _460 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _362) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _461 = _460.x;
    vec2 _471 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_461 * _461, exp2((-9.27999973297119140625) * max(dot(_348, _262), 0.001000000047497451305389404296875))) * _461) + _460.y)) + _460.zw;
    float _482;
    _482 = 0.0;
    float _483;
    int _485 = 0;
    for (;;)
    {
        bool _495;
        if (_485 < 16)
        {
            _495 = _485 < capsuleCount;
        }
        else
        {
            _495 = false;
        }
        if (_495)
        {
            vec3 _500 = capsuleBodies[_485].xyz - pass_TEXCOORD0;
            if (dot(_500, _500) > (capsuleBodies[_485].w * capsuleBodies[_485].w))
            {
                _483 = _482;
                int _486 = _485 + 1;
                _482 = _483;
                _485 = _486;
                continue;
            }
            int _510 = int(capsuleParts[_485].x);
            int _513 = int(capsuleParts[_485].y);
            float _515;
            _515 = _482;
            float _516;
            int _518 = _510;
            for (;;)
            {
                bool _527;
                if (_518 < (_510 + _513))
                {
                    _527 = _518 < 96;
                }
                else
                {
                    _527 = false;
                }
                if (_527)
                {
                    vec3 _537 = ((capsuleFrom[_518].xyz + capsuleTo[_518].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_537, _537) < (capsuleTo[_518].w * capsuleTo[_518].w))
                    {
                        vec3 _546 = capsuleFrom[_518].xyz - pass_TEXCOORD0;
                        vec3 _547 = capsuleTo[_518].xyz - pass_TEXCOORD0;
                        vec3 _548 = _547 - _546;
                        float _550 = max(dot(_548, _548), 9.9999999392252902907785028219223e-09);
                        float _553 = (-dot(_546, _548)) / _550;
                        vec3 _556 = _546 + (_548 * clamp(_553, 0.0, 1.0));
                        float _558 = max(length(_556), capsuleFrom[_518].w);
                        float _563 = inversesqrt(_550);
                        vec3 _564 = _548 * _563;
                        float _566 = max(length(_546), capsuleFrom[_518].w);
                        float _568 = max(length(_547), capsuleFrom[_518].w);
                        float _594 = capsuleTo[_518].w - ((0.5 * _550) * _563);
                        _516 = _515 + ((clamp((((dot(_348, _546) / _566) + (dot(_348, _547) / _568)) + ((2.0 * dot(_348, _556)) / _558)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _558) * _558) / max(_594 * _594, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_518].w * capsuleFrom[_518].w) / (_558 * _558)) + (((0.6366198062896728515625 * capsuleFrom[_518].w) / max(length(_546 + (_548 * _553)), capsuleFrom[_518].w)) * abs((dot(_547, _564) / _568) - (dot(_546, _564) / _566)))));
                    }
                    else
                    {
                        _516 = _515;
                    }
                    _515 = _516;
                    _518++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _483 = _515;
            int _486 = _485 + 1;
            _482 = _483;
            _485 = _486;
            continue;
        }
        else
        {
            break;
        }
    }
    float _608 = _296 * exp(-_482);
    vec3 _807;
    do
    {
        vec3 _754;
        bool _755;
        int _613 = 0;
        for (;;)
        {
            bool _624;
            if (_613 < 4)
            {
                _624 = _613 < roomCount;
            }
            else
            {
                _624 = false;
            }
            if (_624)
            {
                bool _640;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_613].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _640 = all(lessThan(pass_TEXCOORD0, roomHigh[_613].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _640 = false;
                }
                if (_640)
                {
                    float _647 = _458.x;
                    float _654;
                    if (_647 < 0.0)
                    {
                        _654 = min(_647, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _654 = max(_647, 9.9999997473787516355514526367188e-06);
                    }
                    float _655 = _458.y;
                    float _662;
                    if (_655 < 0.0)
                    {
                        _662 = min(_655, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _662 = max(_655, 9.9999997473787516355514526367188e-06);
                    }
                    float _663 = _458.z;
                    float _670;
                    if (_663 < 0.0)
                    {
                        _670 = min(_663, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _670 = max(_663, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _671 = vec3(_654, _662, _670);
                    vec3 _679 = max((roomLow[_613].xyz - pass_TEXCOORD0) / _671, (roomHigh[_613].xyz - pass_TEXCOORD0) / _671);
                    vec3 _692 = normalize((pass_TEXCOORD0 + (_671 * max(min(_679.x, min(_679.y, _679.z)), 0.0))) - roomPlace[_613].xyz);
                    float _696 = exp2(-floor((clamp((_362 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _702 = reflectionSize * _696;
                    vec3 _712 = _692 / vec3((abs(_692.x) + abs(_692.y)) + abs(_692.z));
                    vec2 _730;
                    if (_712.y >= 0.0)
                    {
                        _730 = _712.xz;
                    }
                    else
                    {
                        _730 = (vec2(1.0) - abs(_712.zx)) * vec2((_712.x < 0.0) ? (-1.0) : 1.0, (_712.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _754 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _696), float(_613)) + ((((((_730 * 0.5) + vec2(0.5)) * (_702 - 2.0)) + vec2(1.0)) / vec2(_702)) * _696)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _451, clamp(_362 * 2.0, 0.0, 1.0));
                    _755 = true;
                    break;
                }
                _613++;
                continue;
            }
            else
            {
                _754 = _217;
                _755 = false;
                break;
            }
        }
        if (_755)
        {
            _807 = _754;
            break;
        }
        vec3 _805;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _764 = _458 * _458;
                _805 = (((ambientCube[int(_458.x < 0.0)] * _764.x) + (ambientCube[(_458.y < 0.0) ? 3 : 2] * _764.y)) + (ambientCube[(_458.z < 0.0) ? 5 : 4] * _764.z)).xyz;
                break;
            }
            float _793 = _458.y;
            _805 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_793, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _377, 0.0199999995529651641845703125 + _377, _793)));
            break;
        } while(false);
        _807 = _805 * _451;
        break;
    } while(false);
    vec3 _810 = (((_452 * (1.0 + surfaceMoreSky)) * _364) + (_807 * ((_371 * _471.x) + vec3(_471.y * clamp(50.0 * _371.y, 0.0, 1.0))))) * _608;
    vec3 _842;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _816 = -_348;
        _842 = _810 + ((((((ambientCube[int(_816.x < 0.0)] * _385) + (ambientCube[(_816.y < 0.0) ? 3 : 2] * _392)) + (ambientCube[(_816.z < 0.0) ? 5 : 4] * _400)).xyz * surfaceGlow.w) * _364) * _608);
    }
    else
    {
        _842 = _810;
    }
    vec3 _1333;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _857;
        int _861;
        float _1088;
        do
        {
            _857 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _858 = dFdx(_857);
            vec3 _859 = dFdy(_857);
            _861 = shadowsEnabled;
            if (_861 == 0)
            {
                _1088 = 0.0;
                break;
            }
            float _865 = dot(_258, _376);
            if (_865 <= 0.0)
            {
                _1088 = 1.0;
                break;
            }
            if (_857.z > 1.0)
            {
                _1088 = 0.0;
                break;
            }
            float _876 = 1.0 - (32.0 * shadowTexel);
            vec2 _880 = _857.xy - vec2(0.5);
            vec2 _885 = abs((_880 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _889 = max(_885.x, _885.y) * 2.0;
            bool _896;
            if (_889 >= _876)
            {
                _896 = shadowCount > 1;
            }
            else
            {
                _896 = false;
            }
            int _897 = int(_896);
            bool _898 = false;
            bool _899 = true;
            float _915;
            if (!_896)
            {
                _915 = _889;
            }
            else
            {
                vec2 _910 = abs((_880 * shadowAreas[1].x) + shadowAreas[1].yz);
                _915 = max(_910.x, _910.y) * 2.0;
            }
            if (_915 >= _876)
            {
                _1088 = 0.0;
                break;
            }
            float _924 = _858.x;
            float _925 = _859.y;
            float _927 = _858.y;
            float _928 = _859.x;
            float _931 = _858.z;
            float _933 = _859.z;
            vec3 _963 = vec3(_858.xy * shadowAreas[_897].x, _931);
            vec3 _968 = vec3(_859.xy * shadowAreas[_897].x, _933);
            int _971 = 0;
            int _972 = 0;
            float _978 = shadowTexel * 0.75;
            float _979 = _857.z - ((shadowTexelDepth / shadowAreas[_897].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_865 * _865, 1.0)) / _865, ((length(vec2((_931 * _925) - (_927 * _933), (_924 * _933) - (_931 * _928))) / max(abs((_924 * _925) - (_927 * _928)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _985 = abs(_963.xy) + abs(_968.xy);
            float _989 = max(max(_985.x, _985.y), 1.0000000116860974230803549289703e-07);
            float _992 = min(1.0, (10.0 * shadowTexel) / _989);
            float _993 = 0.560000002384185791015625 * _992;
            vec3 _994 = _963 * _993;
            float _995 = 0.189999997615814208984375 * _992;
            vec3 _996 = _963 * _995;
            vec3 _997 = _968 * _993;
            vec3 _998 = _968 * _995;
            float _1000 = shadowTexel * (-0.75);
            vec3 _1002 = (_996 + _997) + vec3(_1000, _1000, 0.0);
            vec2 _1006 = vec2(float(_897 - 2 * (_897 / 2)), 0.0) + vec3(((_880 * shadowAreas[_897].x) + vec2(0.5)) + shadowAreas[_897].yz, _979).xy;
            vec3 _1019 = (_994 - _998) + vec3(_978, _1000, 0.0);
            vec3 _1033 = (_998 - _994) + vec3(_1000, _978, 0.0);
            vec3 _1047 = (vec3(_978, _978, 0.0) - _996) - _997;
            float _1060 = 2.5 * shadowTexel;
            float _1071 = clamp(((((((textureLod(shadowMap, vec3((_1006 + _1002.xy) * shadowSpace, _979 + min(_1002.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1006 + _1019.xy) * shadowSpace, _979 + min(_1019.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1006 + _1033.xy) * shadowSpace, _979 + min(_1033.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1006 + _1047.xy) * shadowSpace, _979 + min(_1047.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1060 / clamp(1.5 * _989, shadowTexel * 0.3125, _1060), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1072 = 2;
            int _1073 = 1;
            float _1087;
            if ((_896 ? 2 : 1) < shadowCount)
            {
                _1087 = 1.0 - _1071;
            }
            else
            {
                _1087 = (1.0 - _1071) * clamp((_876 - _915) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1088 = _1087;
            break;
        } while(false);
        float _1089 = 1.0 - _1088;
        bool _1096;
        if (_861 != 0)
        {
            _1096 = shadowCount == 0;
        }
        else
        {
            _1096 = true;
        }
        bool _1102;
        if (!_1096)
        {
            _1102 = _857.z > 1.0;
        }
        else
        {
            _1102 = true;
        }
        bool _1127;
        if (!_1102)
        {
            int _1108 = shadowCount - 1;
            vec2 _1117 = abs(((_857.xy - vec2(0.5)) * shadowAreas[_1108].x) + shadowAreas[_1108].yz);
            _1127 = (max(_1117.x, _1117.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1127 = true;
        }
        float _1251;
        if (_1127)
        {
            float _1133 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1135;
            _1135 = 1.0;
            float _1136;
            int _1138 = 0;
            for (;;)
            {
                bool _1148;
                if (_1138 < 16)
                {
                    _1148 = _1138 < capsuleCount;
                }
                else
                {
                    _1148 = false;
                }
                if (_1148)
                {
                    vec3 _1153 = capsuleBodies[_1138].xyz - pass_TEXCOORD0;
                    vec3 _1157 = _1153 - (_376 * clamp(dot(_1153, _376), 0.0, 10000.0));
                    if (dot(_1157, _1157) > (capsuleParts[_1138].z * capsuleParts[_1138].z))
                    {
                        _1136 = _1135;
                        int _1139 = _1138 + 1;
                        _1135 = _1136;
                        _1138 = _1139;
                        continue;
                    }
                    int _1167 = int(capsuleParts[_1138].x);
                    int _1170 = int(capsuleParts[_1138].y);
                    float _1172;
                    _1172 = _1135;
                    float _1173;
                    int _1175 = _1167;
                    for (;;)
                    {
                        bool _1184;
                        if (_1175 < (_1167 + _1170))
                        {
                            _1184 = _1175 < 96;
                        }
                        else
                        {
                            _1184 = false;
                        }
                        if (_1184)
                        {
                            float _1249;
                            do
                            {
                                vec3 _1192 = capsuleFrom[_1175].xyz - pass_TEXCOORD0;
                                vec3 _1196 = capsuleTo[_1175].xyz - capsuleFrom[_1175].xyz;
                                float _1198 = max(dot(_1196, _1196), 9.9999999392252902907785028219223e-09);
                                float _1199 = dot(_376, _1196);
                                float _1201 = dot(_1196, _1192);
                                float _1203 = _1198 - (_1199 * _1199);
                                vec3 _1208 = _1192 + (_1196 * clamp((-_1201) / _1198, 0.0, 1.0));
                                if (dot(_1208, _1208) < ((2.25 * capsuleFrom[_1175].w) * capsuleFrom[_1175].w))
                                {
                                    _1249 = 1.0;
                                    break;
                                }
                                float _1224;
                                if (_1203 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1224 = clamp(((dot(_376, _1192) * _1198) - (_1199 * _1201)) / _1203, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1224 = 0.0;
                                }
                                vec3 _1230 = _1192 + (_1196 * clamp(((_1199 * _1224) - _1201) / _1198, 0.0, 1.0));
                                float _1232 = clamp(dot(_376, _1230), 0.0, 10000.0);
                                float _1233 = max(_1232, capsuleFrom[_1175].w);
                                float _1237 = length(_1230 - (_376 * _1232)) / _1233;
                                float _1238 = capsuleFrom[_1175].w / _1233;
                                _1249 = 1.0 - clamp((min(_1237 + _1238, _1133) - max(_1237 - _1238, -_1133)) / (2.0 * _1133), 0.0, 1.0);
                                break;
                            } while(false);
                            _1173 = _1172 * _1249;
                            _1172 = _1173;
                            _1175++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1136 = _1172;
                    int _1139 = _1138 + 1;
                    _1135 = _1136;
                    _1138 = _1139;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1251 = _1089 * _1135;
        }
        else
        {
            _1251 = _1089;
        }
        float _1252 = dot(_348, _376);
        vec3 _1255 = normalize(_376 + _262);
        vec3 _1256 = cross(_348, _1255);
        float _1258 = clamp(dot(_376, _1255), 0.0, 1.0);
        float _1261 = clamp(dot(_348, _1255), 0.0, 1.0) * _378;
        float _1265 = _378 / (dot(_1256, _1256) + (_1261 * _1261));
        float _1329;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1329 = 1.0;
                break;
            }
            vec2 _1306 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1308 = abs(_1306 - vec2(0.5));
            _1329 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1306, 0.0).x, clamp((0.5 - max(_1308.x, _1308.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1333 = _842 + ((((sunColor * clamp(_1252, 0.0, 1.0)) * (_364 + (_371 * min((_1265 * _1265) / (max(_1258 * _1258, 0.100000001490116119384765625) * ((_378 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _364) * (surfaceGlow.w * clamp(-_1252, 0.0, 1.0)))) * (_1251 * _1329));
    }
    else
    {
        _1333 = _842;
    }
    vec3 _1335;
    _1335 = _1333;
    vec3 _1336;
    int _1338 = 0;
    for (;;)
    {
        bool _1348;
        if (_1338 < 32)
        {
            _1348 = _1338 < lightCount;
        }
        else
        {
            _1348 = false;
        }
        if (_1348)
        {
            vec3 _1353 = lightPlace[_1338].xyz - pass_TEXCOORD0;
            float _1354 = dot(_1353, _1353);
            float _1357 = lightPlace[_1338].w * lightPlace[_1338].w;
            if (_1354 < _1357)
            {
                int _1369 = int(lightColor[_1338].w) & 3;
                vec3 _1382;
                if (_1369 >= 2)
                {
                    _1382 = _1353 + (lightSide[_1338].xyz * clamp((-dot(_1353, lightSide[_1338].xyz)) / max(dot(lightSide[_1338].xyz, lightSide[_1338].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1382 = _1353;
                }
                float _1383 = dot(_1382, _1382);
                vec3 _1386 = _1382 * inversesqrt(max(_1383, 9.9999999747524270787835121154785e-07));
                float _1387 = _1354 / _1357;
                float _1390 = clamp(1.0 - (_1387 * _1387), 0.0, 1.0);
                float _1396 = (_1390 * _1390) / max(_1383, max(lightAim[_1338].w * lightAim[_1338].w, 0.00999999977648258209228515625));
                float _1420;
                if (_1369 == 1)
                {
                    float _1408 = clamp((dot(-_1386, lightAim[_1338].xyz) - lightSide[_1338].x) * lightSide[_1338].y, 0.0, 1.0);
                    _1420 = _1396 * (_1408 * _1408);
                }
                else
                {
                    float _1419;
                    if (_1369 == 2)
                    {
                        _1419 = _1396 * clamp(-dot(_1386, lightAim[_1338].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1419 = _1396;
                    }
                    _1420 = _1419;
                }
                bvec3 _1429 = bvec3((int(lightColor[_1338].w) & 64) != 0);
                vec3 _1434 = normalize(_1386 + _262);
                vec3 _1435 = cross(_348, _1434);
                float _1437 = clamp(dot(_1386, _1434), 0.0, 1.0);
                float _1440 = clamp(dot(_348, _1434), 0.0, 1.0) * _378;
                float _1444 = _378 / (dot(_1435, _1435) + (_1440 * _1440));
                vec3 _1456 = (min(lightColor[_1338].xyz * _1420, vec3(1000.0)) * clamp(dot(_348, _1386), 0.0, 1.0)) * (vec3(_1429.x ? vec3(0.0).x : _364.x, _1429.y ? vec3(0.0).y : _364.y, _1429.z ? vec3(0.0).z : _364.z) + (_371 * min((_1444 * _1444) / (max(_1437 * _1437, 0.100000001490116119384765625) * ((_378 * 4.0) + 2.0)), 64.0)));
                bool _1462;
                if (lightColor[_1338].w >= 128.0)
                {
                    _1462 = any(greaterThan(_1456, vec3(0.0)));
                }
                else
                {
                    _1462 = false;
                }
                vec3 _1591;
                if (_1462)
                {
                    float _1466 = max(length(_1353), 0.001000000047497451305389404296875);
                    vec3 _1468 = _1353 / vec3(_1466);
                    float _1473 = max(max(lightAim[_1338].w, 0.0199999995529651641845703125) / _1466, 0.00200000009499490261077880859375);
                    float _1475;
                    _1475 = 1.0;
                    float _1476;
                    int _1478 = 0;
                    for (;;)
                    {
                        bool _1488;
                        if (_1478 < 16)
                        {
                            _1488 = _1478 < capsuleCount;
                        }
                        else
                        {
                            _1488 = false;
                        }
                        if (_1488)
                        {
                            vec3 _1493 = capsuleBodies[_1478].xyz - pass_TEXCOORD0;
                            vec3 _1497 = _1493 - (_1468 * clamp(dot(_1493, _1468), 0.0, _1466));
                            if (dot(_1497, _1497) > (capsuleParts[_1478].z * capsuleParts[_1478].z))
                            {
                                _1476 = _1475;
                                int _1479 = _1478 + 1;
                                _1475 = _1476;
                                _1478 = _1479;
                                continue;
                            }
                            int _1507 = int(capsuleParts[_1478].x);
                            int _1510 = int(capsuleParts[_1478].y);
                            float _1512;
                            _1512 = _1475;
                            float _1513;
                            int _1515 = _1507;
                            for (;;)
                            {
                                bool _1524;
                                if (_1515 < (_1507 + _1510))
                                {
                                    _1524 = _1515 < 96;
                                }
                                else
                                {
                                    _1524 = false;
                                }
                                if (_1524)
                                {
                                    float _1589;
                                    do
                                    {
                                        vec3 _1532 = capsuleFrom[_1515].xyz - pass_TEXCOORD0;
                                        vec3 _1536 = capsuleTo[_1515].xyz - capsuleFrom[_1515].xyz;
                                        float _1538 = max(dot(_1536, _1536), 9.9999999392252902907785028219223e-09);
                                        float _1539 = dot(_1468, _1536);
                                        float _1541 = dot(_1536, _1532);
                                        float _1543 = _1538 - (_1539 * _1539);
                                        vec3 _1548 = _1532 + (_1536 * clamp((-_1541) / _1538, 0.0, 1.0));
                                        if (dot(_1548, _1548) < ((2.25 * capsuleFrom[_1515].w) * capsuleFrom[_1515].w))
                                        {
                                            _1589 = 1.0;
                                            break;
                                        }
                                        float _1564;
                                        if (_1543 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1564 = clamp(((dot(_1468, _1532) * _1538) - (_1539 * _1541)) / _1543, 0.0, _1466);
                                        }
                                        else
                                        {
                                            _1564 = 0.0;
                                        }
                                        vec3 _1570 = _1532 + (_1536 * clamp(((_1539 * _1564) - _1541) / _1538, 0.0, 1.0));
                                        float _1572 = clamp(dot(_1468, _1570), 0.0, _1466);
                                        float _1573 = max(_1572, capsuleFrom[_1515].w);
                                        float _1577 = length(_1570 - (_1468 * _1572)) / _1573;
                                        float _1578 = capsuleFrom[_1515].w / _1573;
                                        _1589 = 1.0 - clamp((min(_1577 + _1578, _1473) - max(_1577 - _1578, -_1473)) / (2.0 * _1473), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1513 = _1512 * _1589;
                                    _1512 = _1513;
                                    _1515++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1476 = _1512;
                            int _1479 = _1478 + 1;
                            _1475 = _1476;
                            _1478 = _1479;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1591 = _1456 * _1475;
                }
                else
                {
                    _1591 = _1456;
                }
                _1336 = _1335 + _1591;
            }
            else
            {
                _1336 = _1335;
            }
            _1335 = _1336;
            _1338++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1611;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1604 = texture(texture5, pass_TEXCOORD1).xyz;
        _1611 = surfaceGlow.xyz * (_1604 * ((_1604 * ((_1604 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1611 = surfaceGlow.xyz;
    }
    vec3 _1615 = (_1335 + _1611) * exposure;
    vec3 _1688;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1688 = _1615;
            break;
        }
        vec3 _1623 = pass_TEXCOORD0 - viewPos;
        float _1625 = max(length(_1623), 0.001000000047497451305389404296875);
        float _1627 = dot(_1623, sunDirection) / _1625;
        float _1630 = airAhead * airAhead;
        float _1636 = inversesqrt(max((1.0 + _1630) - ((2.0 * airAhead) * _1627), 9.9999997473787516355514526367188e-05));
        float _1665 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1668 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1669 = _1668 - _1665;
        float _1683;
        if (abs(_1669) > 0.001000000047497451305389404296875)
        {
            _1683 = (exp(-_1665) - exp(-_1668)) / _1669;
        }
        else
        {
            _1683 = exp(-_1665);
        }
        _1688 = mix(((airEven * (1.0 + (_1627 * _1627))) + (airForward * ((((1.0 - _1630) * _1636) * _1636) * _1636))) + airAround, _1615, exp((-airHides) * (_1625 * _1683)));
        break;
    } while(false);
    vec3 _1726;
    if (isUnbounded != 0)
    {
        _1726 = _1688;
    }
    else
    {
        vec3 _1725;
        do
        {
            float _1701 = max(_1688.x, max(_1688.y, _1688.z));
            if (_1701 < 0.7599999904632568359375)
            {
                _1725 = _1688;
                break;
            }
            float _1707 = 1.0 - (0.0576000027358531951904296875 / (_1701 + (-0.519999980926513671875)));
            _1725 = mix(mix(vec3(_1707), (_1688 * _1707) / vec3(_1701), vec3(1.0 / ((0.1500000059604644775390625 * (_1701 - _1707)) + 1.0))), mix(_1688, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1688, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1688)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1726 = _1725;
    }
    vec3 _1798;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1798 = _1726;
            break;
        }
        vec3 _1734 = pass_TEXCOORD0 - viewPos;
        float _1739 = sqrt(dot(_1734, _1734) * dot(sunDirection.xz, sunDirection.xz));
        float _1748;
        if (_1739 > 9.9999997473787516355514526367188e-05)
        {
            _1748 = clamp(dot(_1734.xz, sunDirection.xz) / _1739, 0.0, 1.0);
        }
        else
        {
            _1748 = 0.0;
        }
        float _1775 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1778 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1779 = _1778 - _1775;
        float _1793;
        if (abs(_1779) > 0.001000000047497451305389404296875)
        {
            _1793 = (exp(-_1775) - exp(-_1778)) / _1779;
        }
        else
        {
            _1793 = exp(-_1775);
        }
        _1798 = mix(mix(fogColor, fogSunColor, vec3(_1748)) + (fogGlow * pow(clamp(dot(normalize(_1734), sunDirection), 0.0, 1.0), 12.0)), _1726, vec3(exp(((-fogThickness) * length(_1734)) * _1793)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1798, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _242);
}
