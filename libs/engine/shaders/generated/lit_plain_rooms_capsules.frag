// Made from lit_plain_rooms_capsules.frag.hlsl by tools/build_shaders.py; edit that file instead. e6e8af5b4d049a8b
vec3 _230;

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
uniform vec4 surfaceWet;
uniform float surfaceWetness;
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
    vec4 _248 = texture(texture0, pass_TEXCOORD1);
    vec4 _253 = (_248 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _254 = _253.xyz;
    vec3 _259 = _254 * ((_254 * ((_254 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _264 = normalize(pass_TEXCOORD3);
    vec3 _268 = normalize(viewPos - pass_TEXCOORD0);
    float _281;
    if ((surfaceMaps & 1) != 0)
    {
        _281 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _281 = surfaceNumbers.x;
    }
    float _292;
    if ((surfaceMaps & 4) != 0)
    {
        _292 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _292 = surfaceNumbers.y;
    }
    float _302;
    if ((surfaceMaps & 8) != 0)
    {
        _302 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _302 = 1.0;
    }
    vec3 _354;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _317 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _318 = dFdx(pass_TEXCOORD1);
        vec2 _319 = dFdy(pass_TEXCOORD1);
        vec3 _320 = dFdx(pass_TEXCOORD0);
        vec3 _322 = cross(dFdy(pass_TEXCOORD0), _264);
        vec3 _323 = cross(_264, _320);
        vec3 _328 = (_322 * _318.x) + (_323 * _319.x);
        vec3 _333 = (_322 * _318.y) + (_323 * _319.y);
        float _342 = inversesqrt(max(max(dot(_328, _328), dot(_333, _333)), 9.9999996826552253889678874634872e-21)) * ((dot(_320, _322) < 0.0) ? (-1.0) : 1.0);
        _354 = normalize((((_328 * _342) * _317.x) - ((_333 * _342) * _317.y)) + (_264 * _317.z));
    }
    else
    {
        _354 = _264;
    }
    vec3 _402;
    float _403;
    if (surfaceWetness > 0.0)
    {
        vec3 _360 = pass_TEXCOORD0 * 9.0;
        float _361 = _360.x;
        float _362 = _360.z;
        float _370 = _360.y;
        float _395 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_361 + (2.099999904632568359375 * sin(_362 * 0.699999988079071044921875))) + sin((_362 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_361 * 0.800000011920928955078125) + _370)))) + (0.5 * sin(((_361 + _362) * 2.900000095367431640625) + (_370 * 2.0)))) * 0.01200000010430812835693359375)));
        _402 = _259 * mix(1.0, 0.5, _395 * (1.0 - _281));
        _403 = mix(_292, min(_292, 0.180000007152557373046875), _395);
    }
    else
    {
        _402 = _259;
        _403 = _292;
    }
    float _404 = clamp(_403, 0.07999999821186065673828125, 1.0);
    vec3 _405 = dFdx(_354);
    vec3 _406 = dFdy(_354);
    float _411 = _404 * _404;
    float _417 = sqrt(sqrt(clamp((_411 * _411) + min(0.25 * (dot(_405, _405) + dot(_406, _406)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _419 = _402 * (1.0 - _281);
    vec3 _426 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _402, vec3(_281));
    vec3 _431 = normalize(sunDirection);
    float _432 = _417 * _417;
    float _433 = max(_432, 0.02999999932944774627685546875);
    vec3 _434 = _354 * _354;
    float _440 = _434.x;
    float _447 = _434.y;
    float _455 = _434.z;
    vec3 _458 = (((ambientCube[int(_354.x < 0.0)] * _440) + (ambientCube[(_354.y < 0.0) ? 3 : 2] * _447)) + (ambientCube[(_354.z < 0.0) ? 5 : 4] * _455)).xyz;
    float _506;
    vec3 _507;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _467 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _472 = _264 * _264;
        vec3 _500 = ((_467 * _467) * bakedRange) * clamp(_458 / max((((ambientCube[int(_264.x < 0.0)] * _472.x) + (ambientCube[(_264.y < 0.0) ? 3 : 2] * _472.y)) + (ambientCube[(_264.z < 0.0) ? 5 : 4] * _472.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _506 = clamp(dot(_500, vec3(0.333000004291534423828125)) / max(dot(_458, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _507 = _500;
    }
    else
    {
        _506 = 1.0;
        _507 = _458;
    }
    vec3 _513 = reflect(-_268, _354);
    vec4 _515 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _417) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _516 = _515.x;
    vec2 _526 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_516 * _516, exp2((-9.27999973297119140625) * max(dot(_354, _268), 0.001000000047497451305389404296875))) * _516) + _515.y)) + _515.zw;
    float _537;
    _537 = 0.0;
    float _538;
    int _540 = 0;
    for (;;)
    {
        bool _550;
        if (_540 < 16)
        {
            _550 = _540 < capsuleCount;
        }
        else
        {
            _550 = false;
        }
        if (_550)
        {
            vec3 _555 = capsuleBodies[_540].xyz - pass_TEXCOORD0;
            if (dot(_555, _555) > (capsuleBodies[_540].w * capsuleBodies[_540].w))
            {
                _538 = _537;
                int _541 = _540 + 1;
                _537 = _538;
                _540 = _541;
                continue;
            }
            int _565 = int(capsuleParts[_540].x);
            int _568 = int(capsuleParts[_540].y);
            float _570;
            _570 = _537;
            float _571;
            int _573 = _565;
            for (;;)
            {
                bool _582;
                if (_573 < (_565 + _568))
                {
                    _582 = _573 < 96;
                }
                else
                {
                    _582 = false;
                }
                if (_582)
                {
                    vec3 _592 = ((capsuleFrom[_573].xyz + capsuleTo[_573].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_592, _592) < (capsuleTo[_573].w * capsuleTo[_573].w))
                    {
                        vec3 _601 = capsuleFrom[_573].xyz - pass_TEXCOORD0;
                        vec3 _602 = capsuleTo[_573].xyz - pass_TEXCOORD0;
                        vec3 _603 = _602 - _601;
                        float _605 = max(dot(_603, _603), 9.9999999392252902907785028219223e-09);
                        float _608 = (-dot(_601, _603)) / _605;
                        vec3 _611 = _601 + (_603 * clamp(_608, 0.0, 1.0));
                        float _613 = max(length(_611), capsuleFrom[_573].w);
                        float _618 = inversesqrt(_605);
                        vec3 _619 = _603 * _618;
                        float _621 = max(length(_601), capsuleFrom[_573].w);
                        float _623 = max(length(_602), capsuleFrom[_573].w);
                        float _649 = capsuleTo[_573].w - ((0.5 * _605) * _618);
                        _571 = _570 + ((clamp((((dot(_354, _601) / _621) + (dot(_354, _602) / _623)) + ((2.0 * dot(_354, _611)) / _613)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _613) * _613) / max(_649 * _649, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_573].w * capsuleFrom[_573].w) / (_613 * _613)) + (((0.6366198062896728515625 * capsuleFrom[_573].w) / max(length(_601 + (_603 * _608)), capsuleFrom[_573].w)) * abs((dot(_602, _619) / _623) - (dot(_601, _619) / _621)))));
                    }
                    else
                    {
                        _571 = _570;
                    }
                    _570 = _571;
                    _573++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _538 = _570;
            int _541 = _540 + 1;
            _537 = _538;
            _540 = _541;
            continue;
        }
        else
        {
            break;
        }
    }
    float _663 = _302 * exp(-_537);
    vec3 _862;
    do
    {
        vec3 _809;
        bool _810;
        int _668 = 0;
        for (;;)
        {
            bool _679;
            if (_668 < 4)
            {
                _679 = _668 < roomCount;
            }
            else
            {
                _679 = false;
            }
            if (_679)
            {
                bool _695;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_668].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _695 = all(lessThan(pass_TEXCOORD0, roomHigh[_668].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _695 = false;
                }
                if (_695)
                {
                    float _702 = _513.x;
                    float _709;
                    if (_702 < 0.0)
                    {
                        _709 = min(_702, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _709 = max(_702, 9.9999997473787516355514526367188e-06);
                    }
                    float _710 = _513.y;
                    float _717;
                    if (_710 < 0.0)
                    {
                        _717 = min(_710, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _717 = max(_710, 9.9999997473787516355514526367188e-06);
                    }
                    float _718 = _513.z;
                    float _725;
                    if (_718 < 0.0)
                    {
                        _725 = min(_718, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _725 = max(_718, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _726 = vec3(_709, _717, _725);
                    vec3 _734 = max((roomLow[_668].xyz - pass_TEXCOORD0) / _726, (roomHigh[_668].xyz - pass_TEXCOORD0) / _726);
                    vec3 _747 = normalize((pass_TEXCOORD0 + (_726 * max(min(_734.x, min(_734.y, _734.z)), 0.0))) - roomPlace[_668].xyz);
                    float _751 = exp2(-floor((clamp((_417 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _757 = reflectionSize * _751;
                    vec3 _767 = _747 / vec3((abs(_747.x) + abs(_747.y)) + abs(_747.z));
                    vec2 _785;
                    if (_767.y >= 0.0)
                    {
                        _785 = _767.xz;
                    }
                    else
                    {
                        _785 = (vec2(1.0) - abs(_767.zx)) * vec2((_767.x < 0.0) ? (-1.0) : 1.0, (_767.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _809 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _751), float(_668)) + ((((((_785 * 0.5) + vec2(0.5)) * (_757 - 2.0)) + vec2(1.0)) / vec2(_757)) * _751)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _506, clamp(_417 * 2.0, 0.0, 1.0));
                    _810 = true;
                    break;
                }
                _668++;
                continue;
            }
            else
            {
                _809 = _230;
                _810 = false;
                break;
            }
        }
        if (_810)
        {
            _862 = _809;
            break;
        }
        vec3 _860;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _819 = _513 * _513;
                _860 = (((ambientCube[int(_513.x < 0.0)] * _819.x) + (ambientCube[(_513.y < 0.0) ? 3 : 2] * _819.y)) + (ambientCube[(_513.z < 0.0) ? 5 : 4] * _819.z)).xyz;
                break;
            }
            float _848 = _513.y;
            _860 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_848, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _432, 0.0199999995529651641845703125 + _432, _848)));
            break;
        } while(false);
        _862 = _860 * _506;
        break;
    } while(false);
    vec3 _865 = (((_507 * (1.0 + surfaceMoreSky)) * _419) + (_862 * ((_426 * _526.x) + vec3(_526.y * clamp(50.0 * _426.y, 0.0, 1.0))))) * _663;
    vec3 _897;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _871 = -_354;
        _897 = _865 + ((((((ambientCube[int(_871.x < 0.0)] * _440) + (ambientCube[(_871.y < 0.0) ? 3 : 2] * _447)) + (ambientCube[(_871.z < 0.0) ? 5 : 4] * _455)).xyz * surfaceGlow.w) * _419) * _663);
    }
    else
    {
        _897 = _865;
    }
    vec3 _1388;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _912;
        int _916;
        float _1143;
        do
        {
            _912 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _913 = dFdx(_912);
            vec3 _914 = dFdy(_912);
            _916 = shadowsEnabled;
            if (_916 == 0)
            {
                _1143 = 0.0;
                break;
            }
            float _920 = dot(_264, _431);
            if (_920 <= 0.0)
            {
                _1143 = 1.0;
                break;
            }
            if (_912.z > 1.0)
            {
                _1143 = 0.0;
                break;
            }
            float _931 = 1.0 - (32.0 * shadowTexel);
            vec2 _935 = _912.xy - vec2(0.5);
            vec2 _940 = abs((_935 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _944 = max(_940.x, _940.y) * 2.0;
            bool _951;
            if (_944 >= _931)
            {
                _951 = shadowCount > 1;
            }
            else
            {
                _951 = false;
            }
            int _952 = int(_951);
            bool _953 = false;
            bool _954 = true;
            float _970;
            if (!_951)
            {
                _970 = _944;
            }
            else
            {
                vec2 _965 = abs((_935 * shadowAreas[1].x) + shadowAreas[1].yz);
                _970 = max(_965.x, _965.y) * 2.0;
            }
            if (_970 >= _931)
            {
                _1143 = 0.0;
                break;
            }
            float _979 = _913.x;
            float _980 = _914.y;
            float _982 = _913.y;
            float _983 = _914.x;
            float _986 = _913.z;
            float _988 = _914.z;
            vec3 _1018 = vec3(_913.xy * shadowAreas[_952].x, _986);
            vec3 _1023 = vec3(_914.xy * shadowAreas[_952].x, _988);
            int _1026 = 0;
            int _1027 = 0;
            float _1033 = shadowTexel * 0.75;
            float _1034 = _912.z - ((shadowTexelDepth / shadowAreas[_952].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_920 * _920, 1.0)) / _920, ((length(vec2((_986 * _980) - (_982 * _988), (_979 * _988) - (_986 * _983))) / max(abs((_979 * _980) - (_982 * _983)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1040 = abs(_1018.xy) + abs(_1023.xy);
            float _1044 = max(max(_1040.x, _1040.y), 1.0000000116860974230803549289703e-07);
            float _1047 = min(1.0, (10.0 * shadowTexel) / _1044);
            float _1048 = 0.560000002384185791015625 * _1047;
            vec3 _1049 = _1018 * _1048;
            float _1050 = 0.189999997615814208984375 * _1047;
            vec3 _1051 = _1018 * _1050;
            vec3 _1052 = _1023 * _1048;
            vec3 _1053 = _1023 * _1050;
            float _1055 = shadowTexel * (-0.75);
            vec3 _1057 = (_1051 + _1052) + vec3(_1055, _1055, 0.0);
            vec2 _1061 = vec2(float(_952 - 2 * (_952 / 2)), 0.0) + vec3(((_935 * shadowAreas[_952].x) + vec2(0.5)) + shadowAreas[_952].yz, _1034).xy;
            vec3 _1074 = (_1049 - _1053) + vec3(_1033, _1055, 0.0);
            vec3 _1088 = (_1053 - _1049) + vec3(_1055, _1033, 0.0);
            vec3 _1102 = (vec3(_1033, _1033, 0.0) - _1051) - _1052;
            float _1115 = 2.5 * shadowTexel;
            float _1126 = clamp(((((((textureLod(shadowMap, vec3((_1061 + _1057.xy) * shadowSpace, _1034 + min(_1057.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1061 + _1074.xy) * shadowSpace, _1034 + min(_1074.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1061 + _1088.xy) * shadowSpace, _1034 + min(_1088.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1061 + _1102.xy) * shadowSpace, _1034 + min(_1102.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1115 / clamp(1.5 * _1044, shadowTexel * 0.3125, _1115), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1127 = 2;
            int _1128 = 1;
            float _1142;
            if ((_951 ? 2 : 1) < shadowCount)
            {
                _1142 = 1.0 - _1126;
            }
            else
            {
                _1142 = (1.0 - _1126) * clamp((_931 - _970) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1143 = _1142;
            break;
        } while(false);
        float _1144 = 1.0 - _1143;
        bool _1151;
        if (_916 != 0)
        {
            _1151 = shadowCount == 0;
        }
        else
        {
            _1151 = true;
        }
        bool _1157;
        if (!_1151)
        {
            _1157 = _912.z > 1.0;
        }
        else
        {
            _1157 = true;
        }
        bool _1182;
        if (!_1157)
        {
            int _1163 = shadowCount - 1;
            vec2 _1172 = abs(((_912.xy - vec2(0.5)) * shadowAreas[_1163].x) + shadowAreas[_1163].yz);
            _1182 = (max(_1172.x, _1172.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1182 = true;
        }
        float _1306;
        if (_1182)
        {
            float _1188 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1190;
            _1190 = 1.0;
            float _1191;
            int _1193 = 0;
            for (;;)
            {
                bool _1203;
                if (_1193 < 16)
                {
                    _1203 = _1193 < capsuleCount;
                }
                else
                {
                    _1203 = false;
                }
                if (_1203)
                {
                    vec3 _1208 = capsuleBodies[_1193].xyz - pass_TEXCOORD0;
                    vec3 _1212 = _1208 - (_431 * clamp(dot(_1208, _431), 0.0, 10000.0));
                    if (dot(_1212, _1212) > (capsuleParts[_1193].z * capsuleParts[_1193].z))
                    {
                        _1191 = _1190;
                        int _1194 = _1193 + 1;
                        _1190 = _1191;
                        _1193 = _1194;
                        continue;
                    }
                    int _1222 = int(capsuleParts[_1193].x);
                    int _1225 = int(capsuleParts[_1193].y);
                    float _1227;
                    _1227 = _1190;
                    float _1228;
                    int _1230 = _1222;
                    for (;;)
                    {
                        bool _1239;
                        if (_1230 < (_1222 + _1225))
                        {
                            _1239 = _1230 < 96;
                        }
                        else
                        {
                            _1239 = false;
                        }
                        if (_1239)
                        {
                            float _1304;
                            do
                            {
                                vec3 _1247 = capsuleFrom[_1230].xyz - pass_TEXCOORD0;
                                vec3 _1251 = capsuleTo[_1230].xyz - capsuleFrom[_1230].xyz;
                                float _1253 = max(dot(_1251, _1251), 9.9999999392252902907785028219223e-09);
                                float _1254 = dot(_431, _1251);
                                float _1256 = dot(_1251, _1247);
                                float _1258 = _1253 - (_1254 * _1254);
                                vec3 _1263 = _1247 + (_1251 * clamp((-_1256) / _1253, 0.0, 1.0));
                                if (dot(_1263, _1263) < ((2.25 * capsuleFrom[_1230].w) * capsuleFrom[_1230].w))
                                {
                                    _1304 = 1.0;
                                    break;
                                }
                                float _1279;
                                if (_1258 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1279 = clamp(((dot(_431, _1247) * _1253) - (_1254 * _1256)) / _1258, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1279 = 0.0;
                                }
                                vec3 _1285 = _1247 + (_1251 * clamp(((_1254 * _1279) - _1256) / _1253, 0.0, 1.0));
                                float _1287 = clamp(dot(_431, _1285), 0.0, 10000.0);
                                float _1288 = max(_1287, capsuleFrom[_1230].w);
                                float _1292 = length(_1285 - (_431 * _1287)) / _1288;
                                float _1293 = capsuleFrom[_1230].w / _1288;
                                _1304 = 1.0 - clamp((min(_1292 + _1293, _1188) - max(_1292 - _1293, -_1188)) / (2.0 * _1188), 0.0, 1.0);
                                break;
                            } while(false);
                            _1228 = _1227 * _1304;
                            _1227 = _1228;
                            _1230++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1191 = _1227;
                    int _1194 = _1193 + 1;
                    _1190 = _1191;
                    _1193 = _1194;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1306 = _1144 * _1190;
        }
        else
        {
            _1306 = _1144;
        }
        float _1307 = dot(_354, _431);
        vec3 _1310 = normalize(_431 + _268);
        vec3 _1311 = cross(_354, _1310);
        float _1313 = clamp(dot(_431, _1310), 0.0, 1.0);
        float _1316 = clamp(dot(_354, _1310), 0.0, 1.0) * _433;
        float _1320 = _433 / (dot(_1311, _1311) + (_1316 * _1316));
        float _1384;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1384 = 1.0;
                break;
            }
            vec2 _1361 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1363 = abs(_1361 - vec2(0.5));
            _1384 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1361, 0.0).x, clamp((0.5 - max(_1363.x, _1363.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1388 = _897 + ((((sunColor * clamp(_1307, 0.0, 1.0)) * (_419 + (_426 * min((_1320 * _1320) / (max(_1313 * _1313, 0.100000001490116119384765625) * ((_433 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _419) * (surfaceGlow.w * clamp(-_1307, 0.0, 1.0)))) * (_1306 * _1384));
    }
    else
    {
        _1388 = _897;
    }
    vec3 _1390;
    _1390 = _1388;
    vec3 _1391;
    int _1393 = 0;
    for (;;)
    {
        bool _1403;
        if (_1393 < 32)
        {
            _1403 = _1393 < lightCount;
        }
        else
        {
            _1403 = false;
        }
        if (_1403)
        {
            vec3 _1408 = lightPlace[_1393].xyz - pass_TEXCOORD0;
            float _1409 = dot(_1408, _1408);
            float _1412 = lightPlace[_1393].w * lightPlace[_1393].w;
            if (_1409 < _1412)
            {
                int _1424 = int(lightColor[_1393].w) & 3;
                vec3 _1437;
                if (_1424 >= 2)
                {
                    _1437 = _1408 + (lightSide[_1393].xyz * clamp((-dot(_1408, lightSide[_1393].xyz)) / max(dot(lightSide[_1393].xyz, lightSide[_1393].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1437 = _1408;
                }
                float _1438 = dot(_1437, _1437);
                vec3 _1441 = _1437 * inversesqrt(max(_1438, 9.9999999747524270787835121154785e-07));
                float _1442 = _1409 / _1412;
                float _1445 = clamp(1.0 - (_1442 * _1442), 0.0, 1.0);
                float _1451 = (_1445 * _1445) / max(_1438, max(lightAim[_1393].w * lightAim[_1393].w, 0.00999999977648258209228515625));
                float _1475;
                if (_1424 == 1)
                {
                    float _1463 = clamp((dot(-_1441, lightAim[_1393].xyz) - lightSide[_1393].x) * lightSide[_1393].y, 0.0, 1.0);
                    _1475 = _1451 * (_1463 * _1463);
                }
                else
                {
                    float _1474;
                    if (_1424 == 2)
                    {
                        _1474 = _1451 * clamp(-dot(_1441, lightAim[_1393].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1474 = _1451;
                    }
                    _1475 = _1474;
                }
                bvec3 _1484 = bvec3((int(lightColor[_1393].w) & 64) != 0);
                vec3 _1489 = normalize(_1441 + _268);
                vec3 _1490 = cross(_354, _1489);
                float _1492 = clamp(dot(_1441, _1489), 0.0, 1.0);
                float _1495 = clamp(dot(_354, _1489), 0.0, 1.0) * _433;
                float _1499 = _433 / (dot(_1490, _1490) + (_1495 * _1495));
                vec3 _1511 = (min(lightColor[_1393].xyz * _1475, vec3(1000.0)) * clamp(dot(_354, _1441), 0.0, 1.0)) * (vec3(_1484.x ? vec3(0.0).x : _419.x, _1484.y ? vec3(0.0).y : _419.y, _1484.z ? vec3(0.0).z : _419.z) + (_426 * min((_1499 * _1499) / (max(_1492 * _1492, 0.100000001490116119384765625) * ((_433 * 4.0) + 2.0)), 64.0)));
                bool _1517;
                if (lightColor[_1393].w >= 128.0)
                {
                    _1517 = any(greaterThan(_1511, vec3(0.0)));
                }
                else
                {
                    _1517 = false;
                }
                vec3 _1646;
                if (_1517)
                {
                    float _1521 = max(length(_1408), 0.001000000047497451305389404296875);
                    vec3 _1523 = _1408 / vec3(_1521);
                    float _1528 = max(max(lightAim[_1393].w, 0.0199999995529651641845703125) / _1521, 0.00200000009499490261077880859375);
                    float _1530;
                    _1530 = 1.0;
                    float _1531;
                    int _1533 = 0;
                    for (;;)
                    {
                        bool _1543;
                        if (_1533 < 16)
                        {
                            _1543 = _1533 < capsuleCount;
                        }
                        else
                        {
                            _1543 = false;
                        }
                        if (_1543)
                        {
                            vec3 _1548 = capsuleBodies[_1533].xyz - pass_TEXCOORD0;
                            vec3 _1552 = _1548 - (_1523 * clamp(dot(_1548, _1523), 0.0, _1521));
                            if (dot(_1552, _1552) > (capsuleParts[_1533].z * capsuleParts[_1533].z))
                            {
                                _1531 = _1530;
                                int _1534 = _1533 + 1;
                                _1530 = _1531;
                                _1533 = _1534;
                                continue;
                            }
                            int _1562 = int(capsuleParts[_1533].x);
                            int _1565 = int(capsuleParts[_1533].y);
                            float _1567;
                            _1567 = _1530;
                            float _1568;
                            int _1570 = _1562;
                            for (;;)
                            {
                                bool _1579;
                                if (_1570 < (_1562 + _1565))
                                {
                                    _1579 = _1570 < 96;
                                }
                                else
                                {
                                    _1579 = false;
                                }
                                if (_1579)
                                {
                                    float _1644;
                                    do
                                    {
                                        vec3 _1587 = capsuleFrom[_1570].xyz - pass_TEXCOORD0;
                                        vec3 _1591 = capsuleTo[_1570].xyz - capsuleFrom[_1570].xyz;
                                        float _1593 = max(dot(_1591, _1591), 9.9999999392252902907785028219223e-09);
                                        float _1594 = dot(_1523, _1591);
                                        float _1596 = dot(_1591, _1587);
                                        float _1598 = _1593 - (_1594 * _1594);
                                        vec3 _1603 = _1587 + (_1591 * clamp((-_1596) / _1593, 0.0, 1.0));
                                        if (dot(_1603, _1603) < ((2.25 * capsuleFrom[_1570].w) * capsuleFrom[_1570].w))
                                        {
                                            _1644 = 1.0;
                                            break;
                                        }
                                        float _1619;
                                        if (_1598 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1619 = clamp(((dot(_1523, _1587) * _1593) - (_1594 * _1596)) / _1598, 0.0, _1521);
                                        }
                                        else
                                        {
                                            _1619 = 0.0;
                                        }
                                        vec3 _1625 = _1587 + (_1591 * clamp(((_1594 * _1619) - _1596) / _1593, 0.0, 1.0));
                                        float _1627 = clamp(dot(_1523, _1625), 0.0, _1521);
                                        float _1628 = max(_1627, capsuleFrom[_1570].w);
                                        float _1632 = length(_1625 - (_1523 * _1627)) / _1628;
                                        float _1633 = capsuleFrom[_1570].w / _1628;
                                        _1644 = 1.0 - clamp((min(_1632 + _1633, _1528) - max(_1632 - _1633, -_1528)) / (2.0 * _1528), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1568 = _1567 * _1644;
                                    _1567 = _1568;
                                    _1570++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1531 = _1567;
                            int _1534 = _1533 + 1;
                            _1530 = _1531;
                            _1533 = _1534;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1646 = _1511 * _1530;
                }
                else
                {
                    _1646 = _1511;
                }
                _1391 = _1390 + _1646;
            }
            else
            {
                _1391 = _1390;
            }
            _1390 = _1391;
            _1393++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1666;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1659 = texture(texture5, pass_TEXCOORD1).xyz;
        _1666 = surfaceGlow.xyz * (_1659 * ((_1659 * ((_1659 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1666 = surfaceGlow.xyz;
    }
    vec3 _1670 = (_1390 + _1666) * exposure;
    vec3 _1743;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1743 = _1670;
            break;
        }
        vec3 _1678 = pass_TEXCOORD0 - viewPos;
        float _1680 = max(length(_1678), 0.001000000047497451305389404296875);
        float _1682 = dot(_1678, sunDirection) / _1680;
        float _1685 = airAhead * airAhead;
        float _1691 = inversesqrt(max((1.0 + _1685) - ((2.0 * airAhead) * _1682), 9.9999997473787516355514526367188e-05));
        float _1720 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1723 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1724 = _1723 - _1720;
        float _1738;
        if (abs(_1724) > 0.001000000047497451305389404296875)
        {
            _1738 = (exp(-_1720) - exp(-_1723)) / _1724;
        }
        else
        {
            _1738 = exp(-_1720);
        }
        _1743 = mix(((airEven * (1.0 + (_1682 * _1682))) + (airForward * ((((1.0 - _1685) * _1691) * _1691) * _1691))) + airAround, _1670, exp((-airHides) * (_1680 * _1738)));
        break;
    } while(false);
    vec3 _1781;
    if (isUnbounded != 0)
    {
        _1781 = _1743;
    }
    else
    {
        vec3 _1780;
        do
        {
            float _1756 = max(_1743.x, max(_1743.y, _1743.z));
            if (_1756 < 0.7599999904632568359375)
            {
                _1780 = _1743;
                break;
            }
            float _1762 = 1.0 - (0.0576000027358531951904296875 / (_1756 + (-0.519999980926513671875)));
            _1780 = mix(mix(vec3(_1762), (_1743 * _1762) / vec3(_1756), vec3(1.0 / ((0.1500000059604644775390625 * (_1756 - _1762)) + 1.0))), mix(_1743, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1743, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1743)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1781 = _1780;
    }
    vec3 _1853;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1853 = _1781;
            break;
        }
        vec3 _1789 = pass_TEXCOORD0 - viewPos;
        float _1794 = sqrt(dot(_1789, _1789) * dot(sunDirection.xz, sunDirection.xz));
        float _1803;
        if (_1794 > 9.9999997473787516355514526367188e-05)
        {
            _1803 = clamp(dot(_1789.xz, sunDirection.xz) / _1794, 0.0, 1.0);
        }
        else
        {
            _1803 = 0.0;
        }
        float _1830 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1833 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1834 = _1833 - _1830;
        float _1848;
        if (abs(_1834) > 0.001000000047497451305389404296875)
        {
            _1848 = (exp(-_1830) - exp(-_1833)) / _1834;
        }
        else
        {
            _1848 = exp(-_1830);
        }
        _1853 = mix(mix(fogColor, fogSunColor, vec3(_1803)) + (fogGlow * pow(clamp(dot(normalize(_1789), sunDirection), 0.0, 1.0), 12.0)), _1781, vec3(exp(((-fogThickness) * length(_1789)) * _1848)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1853, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _253.w);
}
