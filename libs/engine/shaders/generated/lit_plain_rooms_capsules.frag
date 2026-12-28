// Made from lit_plain_rooms_capsules.frag.hlsl by tools/build_shaders.py; edit that file instead. ee203f4436dd07bc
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
    vec3 _242 = _241.xyz;
    vec3 _247 = _242 * ((_242 * ((_242 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _252 = normalize(pass_TEXCOORD3);
    vec3 _256 = normalize(viewPos - pass_TEXCOORD0);
    float _269;
    if ((surfaceMaps & 1) != 0)
    {
        _269 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _269 = surfaceNumbers.x;
    }
    float _280;
    if ((surfaceMaps & 4) != 0)
    {
        _280 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _280 = surfaceNumbers.y;
    }
    float _290;
    if ((surfaceMaps & 8) != 0)
    {
        _290 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _290 = 1.0;
    }
    vec3 _342;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _305 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _306 = dFdx(pass_TEXCOORD1);
        vec2 _307 = dFdy(pass_TEXCOORD1);
        vec3 _308 = dFdx(pass_TEXCOORD0);
        vec3 _310 = cross(dFdy(pass_TEXCOORD0), _252);
        vec3 _311 = cross(_252, _308);
        vec3 _316 = (_310 * _306.x) + (_311 * _307.x);
        vec3 _321 = (_310 * _306.y) + (_311 * _307.y);
        float _330 = inversesqrt(max(max(dot(_316, _316), dot(_321, _321)), 9.9999996826552253889678874634872e-21)) * ((dot(_308, _310) < 0.0) ? (-1.0) : 1.0);
        _342 = normalize((((_316 * _330) * _305.x) - ((_321 * _330) * _305.y)) + (_252 * _305.z));
    }
    else
    {
        _342 = _252;
    }
    float _343 = clamp(_280, 0.07999999821186065673828125, 1.0);
    vec3 _344 = dFdx(_342);
    vec3 _345 = dFdy(_342);
    float _350 = _343 * _343;
    float _356 = sqrt(sqrt(clamp((_350 * _350) + min(0.25 * (dot(_344, _344) + dot(_345, _345)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _358 = _247 * (1.0 - _269);
    vec3 _365 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _247, vec3(_269));
    vec3 _370 = normalize(sunDirection);
    float _371 = _356 * _356;
    float _372 = max(_371, 0.02999999932944774627685546875);
    vec3 _373 = _342 * _342;
    float _379 = _373.x;
    float _386 = _373.y;
    float _394 = _373.z;
    vec3 _397 = (((ambientCube[int(_342.x < 0.0)] * _379) + (ambientCube[(_342.y < 0.0) ? 3 : 2] * _386)) + (ambientCube[(_342.z < 0.0) ? 5 : 4] * _394)).xyz;
    float _445;
    vec3 _446;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _406 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _411 = _252 * _252;
        vec3 _439 = ((_406 * _406) * bakedRange) * clamp(_397 / max((((ambientCube[int(_252.x < 0.0)] * _411.x) + (ambientCube[(_252.y < 0.0) ? 3 : 2] * _411.y)) + (ambientCube[(_252.z < 0.0) ? 5 : 4] * _411.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _445 = clamp(dot(_439, vec3(0.333000004291534423828125)) / max(dot(_397, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _446 = _439;
    }
    else
    {
        _445 = 1.0;
        _446 = _397;
    }
    vec3 _452 = reflect(-_256, _342);
    vec4 _454 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _356) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _455 = _454.x;
    vec2 _465 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_455 * _455, exp2((-9.27999973297119140625) * max(dot(_342, _256), 0.001000000047497451305389404296875))) * _455) + _454.y)) + _454.zw;
    float _476;
    _476 = 0.0;
    float _477;
    int _479 = 0;
    for (;;)
    {
        bool _489;
        if (_479 < 16)
        {
            _489 = _479 < capsuleCount;
        }
        else
        {
            _489 = false;
        }
        if (_489)
        {
            vec3 _494 = capsuleBodies[_479].xyz - pass_TEXCOORD0;
            if (dot(_494, _494) > (capsuleBodies[_479].w * capsuleBodies[_479].w))
            {
                _477 = _476;
                int _480 = _479 + 1;
                _476 = _477;
                _479 = _480;
                continue;
            }
            int _504 = int(capsuleParts[_479].x);
            int _507 = int(capsuleParts[_479].y);
            float _509;
            _509 = _476;
            float _510;
            int _512 = _504;
            for (;;)
            {
                bool _521;
                if (_512 < (_504 + _507))
                {
                    _521 = _512 < 96;
                }
                else
                {
                    _521 = false;
                }
                if (_521)
                {
                    vec3 _531 = ((capsuleFrom[_512].xyz + capsuleTo[_512].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_531, _531) < (capsuleTo[_512].w * capsuleTo[_512].w))
                    {
                        vec3 _540 = capsuleFrom[_512].xyz - pass_TEXCOORD0;
                        vec3 _541 = capsuleTo[_512].xyz - pass_TEXCOORD0;
                        vec3 _542 = _541 - _540;
                        float _544 = max(dot(_542, _542), 9.9999999392252902907785028219223e-09);
                        float _547 = (-dot(_540, _542)) / _544;
                        vec3 _550 = _540 + (_542 * clamp(_547, 0.0, 1.0));
                        float _552 = max(length(_550), capsuleFrom[_512].w);
                        float _557 = inversesqrt(_544);
                        vec3 _558 = _542 * _557;
                        float _560 = max(length(_540), capsuleFrom[_512].w);
                        float _562 = max(length(_541), capsuleFrom[_512].w);
                        float _588 = capsuleTo[_512].w - ((0.5 * _544) * _557);
                        _510 = _509 + ((clamp((((dot(_342, _540) / _560) + (dot(_342, _541) / _562)) + ((2.0 * dot(_342, _550)) / _552)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _552) * _552) / max(_588 * _588, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_512].w * capsuleFrom[_512].w) / (_552 * _552)) + (((0.6366198062896728515625 * capsuleFrom[_512].w) / max(length(_540 + (_542 * _547)), capsuleFrom[_512].w)) * abs((dot(_541, _558) / _562) - (dot(_540, _558) / _560)))));
                    }
                    else
                    {
                        _510 = _509;
                    }
                    _509 = _510;
                    _512++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _477 = _509;
            int _480 = _479 + 1;
            _476 = _477;
            _479 = _480;
            continue;
        }
        else
        {
            break;
        }
    }
    float _602 = _290 * exp(-_476);
    vec3 _801;
    do
    {
        vec3 _748;
        bool _749;
        int _607 = 0;
        for (;;)
        {
            bool _618;
            if (_607 < 4)
            {
                _618 = _607 < roomCount;
            }
            else
            {
                _618 = false;
            }
            if (_618)
            {
                bool _634;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_607].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _634 = all(lessThan(pass_TEXCOORD0, roomHigh[_607].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _634 = false;
                }
                if (_634)
                {
                    float _641 = _452.x;
                    float _648;
                    if (_641 < 0.0)
                    {
                        _648 = min(_641, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _648 = max(_641, 9.9999997473787516355514526367188e-06);
                    }
                    float _649 = _452.y;
                    float _656;
                    if (_649 < 0.0)
                    {
                        _656 = min(_649, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _656 = max(_649, 9.9999997473787516355514526367188e-06);
                    }
                    float _657 = _452.z;
                    float _664;
                    if (_657 < 0.0)
                    {
                        _664 = min(_657, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _664 = max(_657, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _665 = vec3(_648, _656, _664);
                    vec3 _673 = max((roomLow[_607].xyz - pass_TEXCOORD0) / _665, (roomHigh[_607].xyz - pass_TEXCOORD0) / _665);
                    vec3 _686 = normalize((pass_TEXCOORD0 + (_665 * max(min(_673.x, min(_673.y, _673.z)), 0.0))) - roomPlace[_607].xyz);
                    float _690 = exp2(-floor((clamp((_356 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _696 = reflectionSize * _690;
                    vec3 _706 = _686 / vec3((abs(_686.x) + abs(_686.y)) + abs(_686.z));
                    vec2 _724;
                    if (_706.y >= 0.0)
                    {
                        _724 = _706.xz;
                    }
                    else
                    {
                        _724 = (vec2(1.0) - abs(_706.zx)) * vec2((_706.x < 0.0) ? (-1.0) : 1.0, (_706.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _748 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _690), float(_607)) + ((((((_724 * 0.5) + vec2(0.5)) * (_696 - 2.0)) + vec2(1.0)) / vec2(_696)) * _690)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _445, clamp(_356 * 2.0, 0.0, 1.0));
                    _749 = true;
                    break;
                }
                _607++;
                continue;
            }
            else
            {
                _748 = _217;
                _749 = false;
                break;
            }
        }
        if (_749)
        {
            _801 = _748;
            break;
        }
        vec3 _799;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _758 = _452 * _452;
                _799 = (((ambientCube[int(_452.x < 0.0)] * _758.x) + (ambientCube[(_452.y < 0.0) ? 3 : 2] * _758.y)) + (ambientCube[(_452.z < 0.0) ? 5 : 4] * _758.z)).xyz;
                break;
            }
            float _787 = _452.y;
            _799 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_787, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _371, 0.0199999995529651641845703125 + _371, _787)));
            break;
        } while(false);
        _801 = _799 * _445;
        break;
    } while(false);
    vec3 _804 = (((_446 * (1.0 + surfaceMoreSky)) * _358) + (_801 * ((_365 * _465.x) + vec3(_465.y * clamp(50.0 * _365.y, 0.0, 1.0))))) * _602;
    vec3 _836;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _810 = -_342;
        _836 = _804 + ((((((ambientCube[int(_810.x < 0.0)] * _379) + (ambientCube[(_810.y < 0.0) ? 3 : 2] * _386)) + (ambientCube[(_810.z < 0.0) ? 5 : 4] * _394)).xyz * surfaceGlow.w) * _358) * _602);
    }
    else
    {
        _836 = _804;
    }
    vec3 _1327;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _851;
        int _855;
        float _1082;
        do
        {
            _851 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _852 = dFdx(_851);
            vec3 _853 = dFdy(_851);
            _855 = shadowsEnabled;
            if (_855 == 0)
            {
                _1082 = 0.0;
                break;
            }
            float _859 = dot(_252, _370);
            if (_859 <= 0.0)
            {
                _1082 = 1.0;
                break;
            }
            if (_851.z > 1.0)
            {
                _1082 = 0.0;
                break;
            }
            float _870 = 1.0 - (32.0 * shadowTexel);
            vec2 _874 = _851.xy - vec2(0.5);
            vec2 _879 = abs((_874 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _883 = max(_879.x, _879.y) * 2.0;
            bool _890;
            if (_883 >= _870)
            {
                _890 = shadowCount > 1;
            }
            else
            {
                _890 = false;
            }
            int _891 = int(_890);
            bool _892 = false;
            bool _893 = true;
            float _909;
            if (!_890)
            {
                _909 = _883;
            }
            else
            {
                vec2 _904 = abs((_874 * shadowAreas[1].x) + shadowAreas[1].yz);
                _909 = max(_904.x, _904.y) * 2.0;
            }
            if (_909 >= _870)
            {
                _1082 = 0.0;
                break;
            }
            float _918 = _852.x;
            float _919 = _853.y;
            float _921 = _852.y;
            float _922 = _853.x;
            float _925 = _852.z;
            float _927 = _853.z;
            vec3 _957 = vec3(_852.xy * shadowAreas[_891].x, _925);
            vec3 _962 = vec3(_853.xy * shadowAreas[_891].x, _927);
            int _965 = 0;
            int _966 = 0;
            float _972 = shadowTexel * 0.75;
            float _973 = _851.z - ((shadowTexelDepth / shadowAreas[_891].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_859 * _859, 1.0)) / _859, ((length(vec2((_925 * _919) - (_921 * _927), (_918 * _927) - (_925 * _922))) / max(abs((_918 * _919) - (_921 * _922)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _979 = abs(_957.xy) + abs(_962.xy);
            float _983 = max(max(_979.x, _979.y), 1.0000000116860974230803549289703e-07);
            float _986 = min(1.0, (10.0 * shadowTexel) / _983);
            float _987 = 0.560000002384185791015625 * _986;
            vec3 _988 = _957 * _987;
            float _989 = 0.189999997615814208984375 * _986;
            vec3 _990 = _957 * _989;
            vec3 _991 = _962 * _987;
            vec3 _992 = _962 * _989;
            float _994 = shadowTexel * (-0.75);
            vec3 _996 = (_990 + _991) + vec3(_994, _994, 0.0);
            vec2 _1000 = vec2(float(_891 - 2 * (_891 / 2)), 0.0) + vec3(((_874 * shadowAreas[_891].x) + vec2(0.5)) + shadowAreas[_891].yz, _973).xy;
            vec3 _1013 = (_988 - _992) + vec3(_972, _994, 0.0);
            vec3 _1027 = (_992 - _988) + vec3(_994, _972, 0.0);
            vec3 _1041 = (vec3(_972, _972, 0.0) - _990) - _991;
            float _1054 = 2.5 * shadowTexel;
            float _1065 = clamp(((((((textureLod(shadowMap, vec3((_1000 + _996.xy) * shadowSpace, _973 + min(_996.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1000 + _1013.xy) * shadowSpace, _973 + min(_1013.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1000 + _1027.xy) * shadowSpace, _973 + min(_1027.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1000 + _1041.xy) * shadowSpace, _973 + min(_1041.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1054 / clamp(1.5 * _983, shadowTexel * 0.3125, _1054), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1066 = 2;
            int _1067 = 1;
            float _1081;
            if ((_890 ? 2 : 1) < shadowCount)
            {
                _1081 = 1.0 - _1065;
            }
            else
            {
                _1081 = (1.0 - _1065) * clamp((_870 - _909) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1082 = _1081;
            break;
        } while(false);
        float _1083 = 1.0 - _1082;
        bool _1090;
        if (_855 != 0)
        {
            _1090 = shadowCount == 0;
        }
        else
        {
            _1090 = true;
        }
        bool _1096;
        if (!_1090)
        {
            _1096 = _851.z > 1.0;
        }
        else
        {
            _1096 = true;
        }
        bool _1121;
        if (!_1096)
        {
            int _1102 = shadowCount - 1;
            vec2 _1111 = abs(((_851.xy - vec2(0.5)) * shadowAreas[_1102].x) + shadowAreas[_1102].yz);
            _1121 = (max(_1111.x, _1111.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1121 = true;
        }
        float _1245;
        if (_1121)
        {
            float _1127 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1129;
            _1129 = 1.0;
            float _1130;
            int _1132 = 0;
            for (;;)
            {
                bool _1142;
                if (_1132 < 16)
                {
                    _1142 = _1132 < capsuleCount;
                }
                else
                {
                    _1142 = false;
                }
                if (_1142)
                {
                    vec3 _1147 = capsuleBodies[_1132].xyz - pass_TEXCOORD0;
                    vec3 _1151 = _1147 - (_370 * clamp(dot(_1147, _370), 0.0, 10000.0));
                    if (dot(_1151, _1151) > (capsuleParts[_1132].z * capsuleParts[_1132].z))
                    {
                        _1130 = _1129;
                        int _1133 = _1132 + 1;
                        _1129 = _1130;
                        _1132 = _1133;
                        continue;
                    }
                    int _1161 = int(capsuleParts[_1132].x);
                    int _1164 = int(capsuleParts[_1132].y);
                    float _1166;
                    _1166 = _1129;
                    float _1167;
                    int _1169 = _1161;
                    for (;;)
                    {
                        bool _1178;
                        if (_1169 < (_1161 + _1164))
                        {
                            _1178 = _1169 < 96;
                        }
                        else
                        {
                            _1178 = false;
                        }
                        if (_1178)
                        {
                            float _1243;
                            do
                            {
                                vec3 _1186 = capsuleFrom[_1169].xyz - pass_TEXCOORD0;
                                vec3 _1190 = capsuleTo[_1169].xyz - capsuleFrom[_1169].xyz;
                                float _1192 = max(dot(_1190, _1190), 9.9999999392252902907785028219223e-09);
                                float _1193 = dot(_370, _1190);
                                float _1195 = dot(_1190, _1186);
                                float _1197 = _1192 - (_1193 * _1193);
                                vec3 _1202 = _1186 + (_1190 * clamp((-_1195) / _1192, 0.0, 1.0));
                                if (dot(_1202, _1202) < ((2.25 * capsuleFrom[_1169].w) * capsuleFrom[_1169].w))
                                {
                                    _1243 = 1.0;
                                    break;
                                }
                                float _1218;
                                if (_1197 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1218 = clamp(((dot(_370, _1186) * _1192) - (_1193 * _1195)) / _1197, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1218 = 0.0;
                                }
                                vec3 _1224 = _1186 + (_1190 * clamp(((_1193 * _1218) - _1195) / _1192, 0.0, 1.0));
                                float _1226 = clamp(dot(_370, _1224), 0.0, 10000.0);
                                float _1227 = max(_1226, capsuleFrom[_1169].w);
                                float _1231 = length(_1224 - (_370 * _1226)) / _1227;
                                float _1232 = capsuleFrom[_1169].w / _1227;
                                _1243 = 1.0 - clamp((min(_1231 + _1232, _1127) - max(_1231 - _1232, -_1127)) / (2.0 * _1127), 0.0, 1.0);
                                break;
                            } while(false);
                            _1167 = _1166 * _1243;
                            _1166 = _1167;
                            _1169++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1130 = _1166;
                    int _1133 = _1132 + 1;
                    _1129 = _1130;
                    _1132 = _1133;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1245 = _1083 * _1129;
        }
        else
        {
            _1245 = _1083;
        }
        float _1246 = dot(_342, _370);
        vec3 _1249 = normalize(_370 + _256);
        vec3 _1250 = cross(_342, _1249);
        float _1252 = clamp(dot(_370, _1249), 0.0, 1.0);
        float _1255 = clamp(dot(_342, _1249), 0.0, 1.0) * _372;
        float _1259 = _372 / (dot(_1250, _1250) + (_1255 * _1255));
        float _1323;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1323 = 1.0;
                break;
            }
            vec2 _1300 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1302 = abs(_1300 - vec2(0.5));
            _1323 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1300, 0.0).x, clamp((0.5 - max(_1302.x, _1302.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1327 = _836 + ((((sunColor * clamp(_1246, 0.0, 1.0)) * (_358 + (_365 * min((_1259 * _1259) / (max(_1252 * _1252, 0.100000001490116119384765625) * ((_372 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _358) * (surfaceGlow.w * clamp(-_1246, 0.0, 1.0)))) * (_1245 * _1323));
    }
    else
    {
        _1327 = _836;
    }
    vec3 _1329;
    _1329 = _1327;
    vec3 _1330;
    int _1332 = 0;
    for (;;)
    {
        bool _1342;
        if (_1332 < 32)
        {
            _1342 = _1332 < lightCount;
        }
        else
        {
            _1342 = false;
        }
        if (_1342)
        {
            vec3 _1347 = lightPlace[_1332].xyz - pass_TEXCOORD0;
            float _1348 = dot(_1347, _1347);
            float _1351 = lightPlace[_1332].w * lightPlace[_1332].w;
            if (_1348 < _1351)
            {
                int _1363 = int(lightColor[_1332].w) & 3;
                vec3 _1376;
                if (_1363 >= 2)
                {
                    _1376 = _1347 + (lightSide[_1332].xyz * clamp((-dot(_1347, lightSide[_1332].xyz)) / max(dot(lightSide[_1332].xyz, lightSide[_1332].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1376 = _1347;
                }
                float _1377 = dot(_1376, _1376);
                vec3 _1380 = _1376 * inversesqrt(max(_1377, 9.9999999747524270787835121154785e-07));
                float _1381 = _1348 / _1351;
                float _1384 = clamp(1.0 - (_1381 * _1381), 0.0, 1.0);
                float _1390 = (_1384 * _1384) / max(_1377, max(lightAim[_1332].w * lightAim[_1332].w, 0.00999999977648258209228515625));
                float _1414;
                if (_1363 == 1)
                {
                    float _1402 = clamp((dot(-_1380, lightAim[_1332].xyz) - lightSide[_1332].x) * lightSide[_1332].y, 0.0, 1.0);
                    _1414 = _1390 * (_1402 * _1402);
                }
                else
                {
                    float _1413;
                    if (_1363 == 2)
                    {
                        _1413 = _1390 * clamp(-dot(_1380, lightAim[_1332].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1413 = _1390;
                    }
                    _1414 = _1413;
                }
                bvec3 _1423 = bvec3((int(lightColor[_1332].w) & 64) != 0);
                vec3 _1428 = normalize(_1380 + _256);
                vec3 _1429 = cross(_342, _1428);
                float _1431 = clamp(dot(_1380, _1428), 0.0, 1.0);
                float _1434 = clamp(dot(_342, _1428), 0.0, 1.0) * _372;
                float _1438 = _372 / (dot(_1429, _1429) + (_1434 * _1434));
                vec3 _1450 = (min(lightColor[_1332].xyz * _1414, vec3(1000.0)) * clamp(dot(_342, _1380), 0.0, 1.0)) * (vec3(_1423.x ? vec3(0.0).x : _358.x, _1423.y ? vec3(0.0).y : _358.y, _1423.z ? vec3(0.0).z : _358.z) + (_365 * min((_1438 * _1438) / (max(_1431 * _1431, 0.100000001490116119384765625) * ((_372 * 4.0) + 2.0)), 64.0)));
                bool _1456;
                if (lightColor[_1332].w >= 128.0)
                {
                    _1456 = any(greaterThan(_1450, vec3(0.0)));
                }
                else
                {
                    _1456 = false;
                }
                vec3 _1585;
                if (_1456)
                {
                    float _1460 = max(length(_1347), 0.001000000047497451305389404296875);
                    vec3 _1462 = _1347 / vec3(_1460);
                    float _1467 = max(max(lightAim[_1332].w, 0.0199999995529651641845703125) / _1460, 0.00200000009499490261077880859375);
                    float _1469;
                    _1469 = 1.0;
                    float _1470;
                    int _1472 = 0;
                    for (;;)
                    {
                        bool _1482;
                        if (_1472 < 16)
                        {
                            _1482 = _1472 < capsuleCount;
                        }
                        else
                        {
                            _1482 = false;
                        }
                        if (_1482)
                        {
                            vec3 _1487 = capsuleBodies[_1472].xyz - pass_TEXCOORD0;
                            vec3 _1491 = _1487 - (_1462 * clamp(dot(_1487, _1462), 0.0, _1460));
                            if (dot(_1491, _1491) > (capsuleParts[_1472].z * capsuleParts[_1472].z))
                            {
                                _1470 = _1469;
                                int _1473 = _1472 + 1;
                                _1469 = _1470;
                                _1472 = _1473;
                                continue;
                            }
                            int _1501 = int(capsuleParts[_1472].x);
                            int _1504 = int(capsuleParts[_1472].y);
                            float _1506;
                            _1506 = _1469;
                            float _1507;
                            int _1509 = _1501;
                            for (;;)
                            {
                                bool _1518;
                                if (_1509 < (_1501 + _1504))
                                {
                                    _1518 = _1509 < 96;
                                }
                                else
                                {
                                    _1518 = false;
                                }
                                if (_1518)
                                {
                                    float _1583;
                                    do
                                    {
                                        vec3 _1526 = capsuleFrom[_1509].xyz - pass_TEXCOORD0;
                                        vec3 _1530 = capsuleTo[_1509].xyz - capsuleFrom[_1509].xyz;
                                        float _1532 = max(dot(_1530, _1530), 9.9999999392252902907785028219223e-09);
                                        float _1533 = dot(_1462, _1530);
                                        float _1535 = dot(_1530, _1526);
                                        float _1537 = _1532 - (_1533 * _1533);
                                        vec3 _1542 = _1526 + (_1530 * clamp((-_1535) / _1532, 0.0, 1.0));
                                        if (dot(_1542, _1542) < ((2.25 * capsuleFrom[_1509].w) * capsuleFrom[_1509].w))
                                        {
                                            _1583 = 1.0;
                                            break;
                                        }
                                        float _1558;
                                        if (_1537 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1558 = clamp(((dot(_1462, _1526) * _1532) - (_1533 * _1535)) / _1537, 0.0, _1460);
                                        }
                                        else
                                        {
                                            _1558 = 0.0;
                                        }
                                        vec3 _1564 = _1526 + (_1530 * clamp(((_1533 * _1558) - _1535) / _1532, 0.0, 1.0));
                                        float _1566 = clamp(dot(_1462, _1564), 0.0, _1460);
                                        float _1567 = max(_1566, capsuleFrom[_1509].w);
                                        float _1571 = length(_1564 - (_1462 * _1566)) / _1567;
                                        float _1572 = capsuleFrom[_1509].w / _1567;
                                        _1583 = 1.0 - clamp((min(_1571 + _1572, _1467) - max(_1571 - _1572, -_1467)) / (2.0 * _1467), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1507 = _1506 * _1583;
                                    _1506 = _1507;
                                    _1509++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1470 = _1506;
                            int _1473 = _1472 + 1;
                            _1469 = _1470;
                            _1472 = _1473;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1585 = _1450 * _1469;
                }
                else
                {
                    _1585 = _1450;
                }
                _1330 = _1329 + _1585;
            }
            else
            {
                _1330 = _1329;
            }
            _1329 = _1330;
            _1332++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1605;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1598 = texture(texture5, pass_TEXCOORD1).xyz;
        _1605 = surfaceGlow.xyz * (_1598 * ((_1598 * ((_1598 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1605 = surfaceGlow.xyz;
    }
    vec3 _1609 = (_1329 + _1605) * exposure;
    vec3 _1682;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1682 = _1609;
            break;
        }
        vec3 _1617 = pass_TEXCOORD0 - viewPos;
        float _1619 = max(length(_1617), 0.001000000047497451305389404296875);
        float _1621 = dot(_1617, sunDirection) / _1619;
        float _1624 = airAhead * airAhead;
        float _1630 = inversesqrt(max((1.0 + _1624) - ((2.0 * airAhead) * _1621), 9.9999997473787516355514526367188e-05));
        float _1659 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1662 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1663 = _1662 - _1659;
        float _1677;
        if (abs(_1663) > 0.001000000047497451305389404296875)
        {
            _1677 = (exp(-_1659) - exp(-_1662)) / _1663;
        }
        else
        {
            _1677 = exp(-_1659);
        }
        _1682 = mix(((airEven * (1.0 + (_1621 * _1621))) + (airForward * ((((1.0 - _1624) * _1630) * _1630) * _1630))) + airAround, _1609, exp((-airHides) * (_1619 * _1677)));
        break;
    } while(false);
    vec3 _1720;
    if (isUnbounded != 0)
    {
        _1720 = _1682;
    }
    else
    {
        vec3 _1719;
        do
        {
            float _1695 = max(_1682.x, max(_1682.y, _1682.z));
            if (_1695 < 0.7599999904632568359375)
            {
                _1719 = _1682;
                break;
            }
            float _1701 = 1.0 - (0.0576000027358531951904296875 / (_1695 + (-0.519999980926513671875)));
            _1719 = mix(mix(vec3(_1701), (_1682 * _1701) / vec3(_1695), vec3(1.0 / ((0.1500000059604644775390625 * (_1695 - _1701)) + 1.0))), mix(_1682, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1682, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1682)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1720 = _1719;
    }
    vec3 _1792;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1792 = _1720;
            break;
        }
        vec3 _1728 = pass_TEXCOORD0 - viewPos;
        float _1733 = sqrt(dot(_1728, _1728) * dot(sunDirection.xz, sunDirection.xz));
        float _1742;
        if (_1733 > 9.9999997473787516355514526367188e-05)
        {
            _1742 = clamp(dot(_1728.xz, sunDirection.xz) / _1733, 0.0, 1.0);
        }
        else
        {
            _1742 = 0.0;
        }
        float _1769 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1772 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1773 = _1772 - _1769;
        float _1787;
        if (abs(_1773) > 0.001000000047497451305389404296875)
        {
            _1787 = (exp(-_1769) - exp(-_1772)) / _1773;
        }
        else
        {
            _1787 = exp(-_1769);
        }
        _1792 = mix(mix(fogColor, fogSunColor, vec3(_1742)) + (fogGlow * pow(clamp(dot(normalize(_1728), sunDirection), 0.0, 1.0), 12.0)), _1720, vec3(exp(((-fogThickness) * length(_1728)) * _1787)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1792, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _241.w);
}
