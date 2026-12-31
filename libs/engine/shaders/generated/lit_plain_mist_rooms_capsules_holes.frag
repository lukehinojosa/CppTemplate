// Made from lit_plain_mist_rooms_capsules_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. dcd050baaeed7949
vec3 _238;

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
    vec4 _257 = texture(texture0, pass_TEXCOORD1);
    vec4 _262 = (_257 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _263 = _262.w;
    if (_263 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _269 = _262.xyz;
    vec3 _274 = _269 * ((_269 * ((_269 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _279 = normalize(pass_TEXCOORD3);
    vec3 _283 = normalize(viewPos - pass_TEXCOORD0);
    float _296;
    if ((surfaceMaps & 1) != 0)
    {
        _296 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _296 = surfaceNumbers.x;
    }
    float _307;
    if ((surfaceMaps & 4) != 0)
    {
        _307 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _307 = surfaceNumbers.y;
    }
    float _317;
    if ((surfaceMaps & 8) != 0)
    {
        _317 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _317 = 1.0;
    }
    vec3 _369;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _332 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _333 = dFdx(pass_TEXCOORD1);
        vec2 _334 = dFdy(pass_TEXCOORD1);
        vec3 _335 = dFdx(pass_TEXCOORD0);
        vec3 _337 = cross(dFdy(pass_TEXCOORD0), _279);
        vec3 _338 = cross(_279, _335);
        vec3 _343 = (_337 * _333.x) + (_338 * _334.x);
        vec3 _348 = (_337 * _333.y) + (_338 * _334.y);
        float _357 = inversesqrt(max(max(dot(_343, _343), dot(_348, _348)), 9.9999996826552253889678874634872e-21)) * ((dot(_335, _337) < 0.0) ? (-1.0) : 1.0);
        _369 = normalize((((_343 * _357) * _332.x) - ((_348 * _357) * _332.y)) + (_279 * _332.z));
    }
    else
    {
        _369 = _279;
    }
    vec3 _417;
    float _418;
    if (surfaceWetness > 0.0)
    {
        vec3 _375 = pass_TEXCOORD0 * 9.0;
        float _376 = _375.x;
        float _377 = _375.z;
        float _385 = _375.y;
        float _410 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_376 + (2.099999904632568359375 * sin(_377 * 0.699999988079071044921875))) + sin((_377 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_376 * 0.800000011920928955078125) + _385)))) + (0.5 * sin(((_376 + _377) * 2.900000095367431640625) + (_385 * 2.0)))) * 0.01200000010430812835693359375)));
        _417 = _274 * mix(1.0, 0.5, _410 * (1.0 - _296));
        _418 = mix(_307, min(_307, 0.180000007152557373046875), _410);
    }
    else
    {
        _417 = _274;
        _418 = _307;
    }
    float _419 = clamp(_418, 0.07999999821186065673828125, 1.0);
    vec3 _420 = dFdx(_369);
    vec3 _421 = dFdy(_369);
    float _426 = _419 * _419;
    float _432 = sqrt(sqrt(clamp((_426 * _426) + min(0.25 * (dot(_420, _420) + dot(_421, _421)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _434 = _417 * (1.0 - _296);
    vec3 _441 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _417, vec3(_296));
    vec3 _446 = normalize(sunDirection);
    float _447 = _432 * _432;
    float _448 = max(_447, 0.02999999932944774627685546875);
    vec3 _449 = _369 * _369;
    float _455 = _449.x;
    float _462 = _449.y;
    float _470 = _449.z;
    vec3 _473 = (((ambientCube[int(_369.x < 0.0)] * _455) + (ambientCube[(_369.y < 0.0) ? 3 : 2] * _462)) + (ambientCube[(_369.z < 0.0) ? 5 : 4] * _470)).xyz;
    float _521;
    vec3 _522;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _482 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _487 = _279 * _279;
        vec3 _515 = ((_482 * _482) * bakedRange) * clamp(_473 / max((((ambientCube[int(_279.x < 0.0)] * _487.x) + (ambientCube[(_279.y < 0.0) ? 3 : 2] * _487.y)) + (ambientCube[(_279.z < 0.0) ? 5 : 4] * _487.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _521 = clamp(dot(_515, vec3(0.333000004291534423828125)) / max(dot(_473, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _522 = _515;
    }
    else
    {
        _521 = 1.0;
        _522 = _473;
    }
    vec3 _528 = reflect(-_283, _369);
    vec4 _530 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _432) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _531 = _530.x;
    vec2 _541 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_531 * _531, exp2((-9.27999973297119140625) * max(dot(_369, _283), 0.001000000047497451305389404296875))) * _531) + _530.y)) + _530.zw;
    float _552;
    _552 = 0.0;
    float _553;
    int _555 = 0;
    for (;;)
    {
        bool _565;
        if (_555 < 16)
        {
            _565 = _555 < capsuleCount;
        }
        else
        {
            _565 = false;
        }
        if (_565)
        {
            vec3 _570 = capsuleBodies[_555].xyz - pass_TEXCOORD0;
            if (dot(_570, _570) > (capsuleBodies[_555].w * capsuleBodies[_555].w))
            {
                _553 = _552;
                int _556 = _555 + 1;
                _552 = _553;
                _555 = _556;
                continue;
            }
            int _580 = int(capsuleParts[_555].x);
            int _583 = int(capsuleParts[_555].y);
            float _585;
            _585 = _552;
            float _586;
            int _588 = _580;
            for (;;)
            {
                bool _597;
                if (_588 < (_580 + _583))
                {
                    _597 = _588 < 96;
                }
                else
                {
                    _597 = false;
                }
                if (_597)
                {
                    vec3 _607 = ((capsuleFrom[_588].xyz + capsuleTo[_588].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_607, _607) < (capsuleTo[_588].w * capsuleTo[_588].w))
                    {
                        vec3 _616 = capsuleFrom[_588].xyz - pass_TEXCOORD0;
                        vec3 _617 = capsuleTo[_588].xyz - pass_TEXCOORD0;
                        vec3 _618 = _617 - _616;
                        float _620 = max(dot(_618, _618), 9.9999999392252902907785028219223e-09);
                        float _623 = (-dot(_616, _618)) / _620;
                        vec3 _626 = _616 + (_618 * clamp(_623, 0.0, 1.0));
                        float _628 = max(length(_626), capsuleFrom[_588].w);
                        float _633 = inversesqrt(_620);
                        vec3 _634 = _618 * _633;
                        float _636 = max(length(_616), capsuleFrom[_588].w);
                        float _638 = max(length(_617), capsuleFrom[_588].w);
                        float _664 = capsuleTo[_588].w - ((0.5 * _620) * _633);
                        _586 = _585 + ((clamp((((dot(_369, _616) / _636) + (dot(_369, _617) / _638)) + ((2.0 * dot(_369, _626)) / _628)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _628) * _628) / max(_664 * _664, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_588].w * capsuleFrom[_588].w) / (_628 * _628)) + (((0.6366198062896728515625 * capsuleFrom[_588].w) / max(length(_616 + (_618 * _623)), capsuleFrom[_588].w)) * abs((dot(_617, _634) / _638) - (dot(_616, _634) / _636)))));
                    }
                    else
                    {
                        _586 = _585;
                    }
                    _585 = _586;
                    _588++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _553 = _585;
            int _556 = _555 + 1;
            _552 = _553;
            _555 = _556;
            continue;
        }
        else
        {
            break;
        }
    }
    float _678 = _317 * exp(-_552);
    vec3 _877;
    do
    {
        vec3 _824;
        bool _825;
        int _683 = 0;
        for (;;)
        {
            bool _694;
            if (_683 < 4)
            {
                _694 = _683 < roomCount;
            }
            else
            {
                _694 = false;
            }
            if (_694)
            {
                bool _710;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_683].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _710 = all(lessThan(pass_TEXCOORD0, roomHigh[_683].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _710 = false;
                }
                if (_710)
                {
                    float _717 = _528.x;
                    float _724;
                    if (_717 < 0.0)
                    {
                        _724 = min(_717, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _724 = max(_717, 9.9999997473787516355514526367188e-06);
                    }
                    float _725 = _528.y;
                    float _732;
                    if (_725 < 0.0)
                    {
                        _732 = min(_725, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _732 = max(_725, 9.9999997473787516355514526367188e-06);
                    }
                    float _733 = _528.z;
                    float _740;
                    if (_733 < 0.0)
                    {
                        _740 = min(_733, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _740 = max(_733, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _741 = vec3(_724, _732, _740);
                    vec3 _749 = max((roomLow[_683].xyz - pass_TEXCOORD0) / _741, (roomHigh[_683].xyz - pass_TEXCOORD0) / _741);
                    vec3 _762 = normalize((pass_TEXCOORD0 + (_741 * max(min(_749.x, min(_749.y, _749.z)), 0.0))) - roomPlace[_683].xyz);
                    float _766 = exp2(-floor((clamp((_432 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _772 = reflectionSize * _766;
                    vec3 _782 = _762 / vec3((abs(_762.x) + abs(_762.y)) + abs(_762.z));
                    vec2 _800;
                    if (_782.y >= 0.0)
                    {
                        _800 = _782.xz;
                    }
                    else
                    {
                        _800 = (vec2(1.0) - abs(_782.zx)) * vec2((_782.x < 0.0) ? (-1.0) : 1.0, (_782.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _824 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _766), float(_683)) + ((((((_800 * 0.5) + vec2(0.5)) * (_772 - 2.0)) + vec2(1.0)) / vec2(_772)) * _766)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _521, clamp(_432 * 2.0, 0.0, 1.0));
                    _825 = true;
                    break;
                }
                _683++;
                continue;
            }
            else
            {
                _824 = _238;
                _825 = false;
                break;
            }
        }
        if (_825)
        {
            _877 = _824;
            break;
        }
        vec3 _875;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _834 = _528 * _528;
                _875 = (((ambientCube[int(_528.x < 0.0)] * _834.x) + (ambientCube[(_528.y < 0.0) ? 3 : 2] * _834.y)) + (ambientCube[(_528.z < 0.0) ? 5 : 4] * _834.z)).xyz;
                break;
            }
            float _863 = _528.y;
            _875 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_863, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _447, 0.0199999995529651641845703125 + _447, _863)));
            break;
        } while(false);
        _877 = _875 * _521;
        break;
    } while(false);
    vec3 _880 = (((_522 * (1.0 + surfaceMoreSky)) * _434) + (_877 * ((_441 * _541.x) + vec3(_541.y * clamp(50.0 * _441.y, 0.0, 1.0))))) * _678;
    vec3 _912;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _886 = -_369;
        _912 = _880 + ((((((ambientCube[int(_886.x < 0.0)] * _455) + (ambientCube[(_886.y < 0.0) ? 3 : 2] * _462)) + (ambientCube[(_886.z < 0.0) ? 5 : 4] * _470)).xyz * surfaceGlow.w) * _434) * _678);
    }
    else
    {
        _912 = _880;
    }
    vec3 _1403;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _927;
        int _931;
        float _1158;
        do
        {
            _927 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _928 = dFdx(_927);
            vec3 _929 = dFdy(_927);
            _931 = shadowsEnabled;
            if (_931 == 0)
            {
                _1158 = 0.0;
                break;
            }
            float _935 = dot(_279, _446);
            if (_935 <= 0.0)
            {
                _1158 = 1.0;
                break;
            }
            if (_927.z > 1.0)
            {
                _1158 = 0.0;
                break;
            }
            float _946 = 1.0 - (32.0 * shadowTexel);
            vec2 _950 = _927.xy - vec2(0.5);
            vec2 _955 = abs((_950 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _959 = max(_955.x, _955.y) * 2.0;
            bool _966;
            if (_959 >= _946)
            {
                _966 = shadowCount > 1;
            }
            else
            {
                _966 = false;
            }
            int _967 = int(_966);
            bool _968 = false;
            bool _969 = true;
            float _985;
            if (!_966)
            {
                _985 = _959;
            }
            else
            {
                vec2 _980 = abs((_950 * shadowAreas[1].x) + shadowAreas[1].yz);
                _985 = max(_980.x, _980.y) * 2.0;
            }
            if (_985 >= _946)
            {
                _1158 = 0.0;
                break;
            }
            float _994 = _928.x;
            float _995 = _929.y;
            float _997 = _928.y;
            float _998 = _929.x;
            float _1001 = _928.z;
            float _1003 = _929.z;
            vec3 _1033 = vec3(_928.xy * shadowAreas[_967].x, _1001);
            vec3 _1038 = vec3(_929.xy * shadowAreas[_967].x, _1003);
            int _1041 = 0;
            int _1042 = 0;
            float _1048 = shadowTexel * 0.75;
            float _1049 = _927.z - ((shadowTexelDepth / shadowAreas[_967].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_935 * _935, 1.0)) / _935, ((length(vec2((_1001 * _995) - (_997 * _1003), (_994 * _1003) - (_1001 * _998))) / max(abs((_994 * _995) - (_997 * _998)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1055 = abs(_1033.xy) + abs(_1038.xy);
            float _1059 = max(max(_1055.x, _1055.y), 1.0000000116860974230803549289703e-07);
            float _1062 = min(1.0, (10.0 * shadowTexel) / _1059);
            float _1063 = 0.560000002384185791015625 * _1062;
            vec3 _1064 = _1033 * _1063;
            float _1065 = 0.189999997615814208984375 * _1062;
            vec3 _1066 = _1033 * _1065;
            vec3 _1067 = _1038 * _1063;
            vec3 _1068 = _1038 * _1065;
            float _1070 = shadowTexel * (-0.75);
            vec3 _1072 = (_1066 + _1067) + vec3(_1070, _1070, 0.0);
            vec2 _1076 = vec2(float(_967 - 2 * (_967 / 2)), 0.0) + vec3(((_950 * shadowAreas[_967].x) + vec2(0.5)) + shadowAreas[_967].yz, _1049).xy;
            vec3 _1089 = (_1064 - _1068) + vec3(_1048, _1070, 0.0);
            vec3 _1103 = (_1068 - _1064) + vec3(_1070, _1048, 0.0);
            vec3 _1117 = (vec3(_1048, _1048, 0.0) - _1066) - _1067;
            float _1130 = 2.5 * shadowTexel;
            float _1141 = clamp(((((((textureLod(shadowMap, vec3((_1076 + _1072.xy) * shadowSpace, _1049 + min(_1072.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1076 + _1089.xy) * shadowSpace, _1049 + min(_1089.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1076 + _1103.xy) * shadowSpace, _1049 + min(_1103.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1076 + _1117.xy) * shadowSpace, _1049 + min(_1117.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1130 / clamp(1.5 * _1059, shadowTexel * 0.3125, _1130), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1142 = 2;
            int _1143 = 1;
            float _1157;
            if ((_966 ? 2 : 1) < shadowCount)
            {
                _1157 = 1.0 - _1141;
            }
            else
            {
                _1157 = (1.0 - _1141) * clamp((_946 - _985) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1158 = _1157;
            break;
        } while(false);
        float _1159 = 1.0 - _1158;
        bool _1166;
        if (_931 != 0)
        {
            _1166 = shadowCount == 0;
        }
        else
        {
            _1166 = true;
        }
        bool _1172;
        if (!_1166)
        {
            _1172 = _927.z > 1.0;
        }
        else
        {
            _1172 = true;
        }
        bool _1197;
        if (!_1172)
        {
            int _1178 = shadowCount - 1;
            vec2 _1187 = abs(((_927.xy - vec2(0.5)) * shadowAreas[_1178].x) + shadowAreas[_1178].yz);
            _1197 = (max(_1187.x, _1187.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1197 = true;
        }
        float _1321;
        if (_1197)
        {
            float _1203 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1205;
            _1205 = 1.0;
            float _1206;
            int _1208 = 0;
            for (;;)
            {
                bool _1218;
                if (_1208 < 16)
                {
                    _1218 = _1208 < capsuleCount;
                }
                else
                {
                    _1218 = false;
                }
                if (_1218)
                {
                    vec3 _1223 = capsuleBodies[_1208].xyz - pass_TEXCOORD0;
                    vec3 _1227 = _1223 - (_446 * clamp(dot(_1223, _446), 0.0, 10000.0));
                    if (dot(_1227, _1227) > (capsuleParts[_1208].z * capsuleParts[_1208].z))
                    {
                        _1206 = _1205;
                        int _1209 = _1208 + 1;
                        _1205 = _1206;
                        _1208 = _1209;
                        continue;
                    }
                    int _1237 = int(capsuleParts[_1208].x);
                    int _1240 = int(capsuleParts[_1208].y);
                    float _1242;
                    _1242 = _1205;
                    float _1243;
                    int _1245 = _1237;
                    for (;;)
                    {
                        bool _1254;
                        if (_1245 < (_1237 + _1240))
                        {
                            _1254 = _1245 < 96;
                        }
                        else
                        {
                            _1254 = false;
                        }
                        if (_1254)
                        {
                            float _1319;
                            do
                            {
                                vec3 _1262 = capsuleFrom[_1245].xyz - pass_TEXCOORD0;
                                vec3 _1266 = capsuleTo[_1245].xyz - capsuleFrom[_1245].xyz;
                                float _1268 = max(dot(_1266, _1266), 9.9999999392252902907785028219223e-09);
                                float _1269 = dot(_446, _1266);
                                float _1271 = dot(_1266, _1262);
                                float _1273 = _1268 - (_1269 * _1269);
                                vec3 _1278 = _1262 + (_1266 * clamp((-_1271) / _1268, 0.0, 1.0));
                                if (dot(_1278, _1278) < ((2.25 * capsuleFrom[_1245].w) * capsuleFrom[_1245].w))
                                {
                                    _1319 = 1.0;
                                    break;
                                }
                                float _1294;
                                if (_1273 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1294 = clamp(((dot(_446, _1262) * _1268) - (_1269 * _1271)) / _1273, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1294 = 0.0;
                                }
                                vec3 _1300 = _1262 + (_1266 * clamp(((_1269 * _1294) - _1271) / _1268, 0.0, 1.0));
                                float _1302 = clamp(dot(_446, _1300), 0.0, 10000.0);
                                float _1303 = max(_1302, capsuleFrom[_1245].w);
                                float _1307 = length(_1300 - (_446 * _1302)) / _1303;
                                float _1308 = capsuleFrom[_1245].w / _1303;
                                _1319 = 1.0 - clamp((min(_1307 + _1308, _1203) - max(_1307 - _1308, -_1203)) / (2.0 * _1203), 0.0, 1.0);
                                break;
                            } while(false);
                            _1243 = _1242 * _1319;
                            _1242 = _1243;
                            _1245++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1206 = _1242;
                    int _1209 = _1208 + 1;
                    _1205 = _1206;
                    _1208 = _1209;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1321 = _1159 * _1205;
        }
        else
        {
            _1321 = _1159;
        }
        float _1322 = dot(_369, _446);
        vec3 _1325 = normalize(_446 + _283);
        vec3 _1326 = cross(_369, _1325);
        float _1328 = clamp(dot(_446, _1325), 0.0, 1.0);
        float _1331 = clamp(dot(_369, _1325), 0.0, 1.0) * _448;
        float _1335 = _448 / (dot(_1326, _1326) + (_1331 * _1331));
        float _1399;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1399 = 1.0;
                break;
            }
            vec2 _1376 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1378 = abs(_1376 - vec2(0.5));
            _1399 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1376, 0.0).x, clamp((0.5 - max(_1378.x, _1378.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1403 = _912 + ((((sunColor * clamp(_1322, 0.0, 1.0)) * (_434 + (_441 * min((_1335 * _1335) / (max(_1328 * _1328, 0.100000001490116119384765625) * ((_448 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _434) * (surfaceGlow.w * clamp(-_1322, 0.0, 1.0)))) * (_1321 * _1399));
    }
    else
    {
        _1403 = _912;
    }
    vec3 _1405;
    _1405 = _1403;
    vec3 _1406;
    int _1408 = 0;
    for (;;)
    {
        bool _1418;
        if (_1408 < 32)
        {
            _1418 = _1408 < lightCount;
        }
        else
        {
            _1418 = false;
        }
        if (_1418)
        {
            vec3 _1423 = lightPlace[_1408].xyz - pass_TEXCOORD0;
            float _1424 = dot(_1423, _1423);
            float _1427 = lightPlace[_1408].w * lightPlace[_1408].w;
            if (_1424 < _1427)
            {
                int _1439 = int(lightColor[_1408].w) & 3;
                vec3 _1452;
                if (_1439 >= 2)
                {
                    _1452 = _1423 + (lightSide[_1408].xyz * clamp((-dot(_1423, lightSide[_1408].xyz)) / max(dot(lightSide[_1408].xyz, lightSide[_1408].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1452 = _1423;
                }
                float _1453 = dot(_1452, _1452);
                vec3 _1456 = _1452 * inversesqrt(max(_1453, 9.9999999747524270787835121154785e-07));
                float _1457 = _1424 / _1427;
                float _1460 = clamp(1.0 - (_1457 * _1457), 0.0, 1.0);
                float _1466 = (_1460 * _1460) / max(_1453, max(lightAim[_1408].w * lightAim[_1408].w, 0.00999999977648258209228515625));
                float _1490;
                if (_1439 == 1)
                {
                    float _1478 = clamp((dot(-_1456, lightAim[_1408].xyz) - lightSide[_1408].x) * lightSide[_1408].y, 0.0, 1.0);
                    _1490 = _1466 * (_1478 * _1478);
                }
                else
                {
                    float _1489;
                    if (_1439 == 2)
                    {
                        _1489 = _1466 * clamp(-dot(_1456, lightAim[_1408].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1489 = _1466;
                    }
                    _1490 = _1489;
                }
                bvec3 _1499 = bvec3((int(lightColor[_1408].w) & 64) != 0);
                vec3 _1504 = normalize(_1456 + _283);
                vec3 _1505 = cross(_369, _1504);
                float _1507 = clamp(dot(_1456, _1504), 0.0, 1.0);
                float _1510 = clamp(dot(_369, _1504), 0.0, 1.0) * _448;
                float _1514 = _448 / (dot(_1505, _1505) + (_1510 * _1510));
                vec3 _1526 = (min(lightColor[_1408].xyz * _1490, vec3(1000.0)) * clamp(dot(_369, _1456), 0.0, 1.0)) * (vec3(_1499.x ? vec3(0.0).x : _434.x, _1499.y ? vec3(0.0).y : _434.y, _1499.z ? vec3(0.0).z : _434.z) + (_441 * min((_1514 * _1514) / (max(_1507 * _1507, 0.100000001490116119384765625) * ((_448 * 4.0) + 2.0)), 64.0)));
                bool _1532;
                if (lightColor[_1408].w >= 128.0)
                {
                    _1532 = any(greaterThan(_1526, vec3(0.0)));
                }
                else
                {
                    _1532 = false;
                }
                vec3 _1661;
                if (_1532)
                {
                    float _1536 = max(length(_1423), 0.001000000047497451305389404296875);
                    vec3 _1538 = _1423 / vec3(_1536);
                    float _1543 = max(max(lightAim[_1408].w, 0.0199999995529651641845703125) / _1536, 0.00200000009499490261077880859375);
                    float _1545;
                    _1545 = 1.0;
                    float _1546;
                    int _1548 = 0;
                    for (;;)
                    {
                        bool _1558;
                        if (_1548 < 16)
                        {
                            _1558 = _1548 < capsuleCount;
                        }
                        else
                        {
                            _1558 = false;
                        }
                        if (_1558)
                        {
                            vec3 _1563 = capsuleBodies[_1548].xyz - pass_TEXCOORD0;
                            vec3 _1567 = _1563 - (_1538 * clamp(dot(_1563, _1538), 0.0, _1536));
                            if (dot(_1567, _1567) > (capsuleParts[_1548].z * capsuleParts[_1548].z))
                            {
                                _1546 = _1545;
                                int _1549 = _1548 + 1;
                                _1545 = _1546;
                                _1548 = _1549;
                                continue;
                            }
                            int _1577 = int(capsuleParts[_1548].x);
                            int _1580 = int(capsuleParts[_1548].y);
                            float _1582;
                            _1582 = _1545;
                            float _1583;
                            int _1585 = _1577;
                            for (;;)
                            {
                                bool _1594;
                                if (_1585 < (_1577 + _1580))
                                {
                                    _1594 = _1585 < 96;
                                }
                                else
                                {
                                    _1594 = false;
                                }
                                if (_1594)
                                {
                                    float _1659;
                                    do
                                    {
                                        vec3 _1602 = capsuleFrom[_1585].xyz - pass_TEXCOORD0;
                                        vec3 _1606 = capsuleTo[_1585].xyz - capsuleFrom[_1585].xyz;
                                        float _1608 = max(dot(_1606, _1606), 9.9999999392252902907785028219223e-09);
                                        float _1609 = dot(_1538, _1606);
                                        float _1611 = dot(_1606, _1602);
                                        float _1613 = _1608 - (_1609 * _1609);
                                        vec3 _1618 = _1602 + (_1606 * clamp((-_1611) / _1608, 0.0, 1.0));
                                        if (dot(_1618, _1618) < ((2.25 * capsuleFrom[_1585].w) * capsuleFrom[_1585].w))
                                        {
                                            _1659 = 1.0;
                                            break;
                                        }
                                        float _1634;
                                        if (_1613 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1634 = clamp(((dot(_1538, _1602) * _1608) - (_1609 * _1611)) / _1613, 0.0, _1536);
                                        }
                                        else
                                        {
                                            _1634 = 0.0;
                                        }
                                        vec3 _1640 = _1602 + (_1606 * clamp(((_1609 * _1634) - _1611) / _1608, 0.0, 1.0));
                                        float _1642 = clamp(dot(_1538, _1640), 0.0, _1536);
                                        float _1643 = max(_1642, capsuleFrom[_1585].w);
                                        float _1647 = length(_1640 - (_1538 * _1642)) / _1643;
                                        float _1648 = capsuleFrom[_1585].w / _1643;
                                        _1659 = 1.0 - clamp((min(_1647 + _1648, _1543) - max(_1647 - _1648, -_1543)) / (2.0 * _1543), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1583 = _1582 * _1659;
                                    _1582 = _1583;
                                    _1585++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1546 = _1582;
                            int _1549 = _1548 + 1;
                            _1545 = _1546;
                            _1548 = _1549;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1661 = _1526 * _1545;
                }
                else
                {
                    _1661 = _1526;
                }
                _1406 = _1405 + _1661;
            }
            else
            {
                _1406 = _1405;
            }
            _1405 = _1406;
            _1408++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1681;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1674 = texture(texture5, pass_TEXCOORD1).xyz;
        _1681 = surfaceGlow.xyz * (_1674 * ((_1674 * ((_1674 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1681 = surfaceGlow.xyz;
    }
    vec3 _1685 = (_1405 + _1681) * exposure;
    vec3 _1758;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1758 = _1685;
            break;
        }
        vec3 _1693 = pass_TEXCOORD0 - viewPos;
        float _1695 = max(length(_1693), 0.001000000047497451305389404296875);
        float _1697 = dot(_1693, sunDirection) / _1695;
        float _1700 = airAhead * airAhead;
        float _1706 = inversesqrt(max((1.0 + _1700) - ((2.0 * airAhead) * _1697), 9.9999997473787516355514526367188e-05));
        float _1735 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1738 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1739 = _1738 - _1735;
        float _1753;
        if (abs(_1739) > 0.001000000047497451305389404296875)
        {
            _1753 = (exp(-_1735) - exp(-_1738)) / _1739;
        }
        else
        {
            _1753 = exp(-_1735);
        }
        _1758 = mix(((airEven * (1.0 + (_1697 * _1697))) + (airForward * ((((1.0 - _1700) * _1706) * _1706) * _1706))) + airAround, _1685, exp((-airHides) * (_1695 * _1753)));
        break;
    } while(false);
    vec3 _1796;
    if (isUnbounded != 0)
    {
        _1796 = _1758;
    }
    else
    {
        vec3 _1795;
        do
        {
            float _1771 = max(_1758.x, max(_1758.y, _1758.z));
            if (_1771 < 0.7599999904632568359375)
            {
                _1795 = _1758;
                break;
            }
            float _1777 = 1.0 - (0.0576000027358531951904296875 / (_1771 + (-0.519999980926513671875)));
            _1795 = mix(mix(vec3(_1777), (_1758 * _1777) / vec3(_1771), vec3(1.0 / ((0.1500000059604644775390625 * (_1771 - _1777)) + 1.0))), mix(_1758, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1758, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1758)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1796 = _1795;
    }
    bool _1801;
    vec3 _1819;
    do
    {
        _1801 = mistAhead.w <= 0.0;
        if (_1801)
        {
            _1819 = viewPos;
            break;
        }
        vec3 _1806 = pass_TEXCOORD0 - mistEye;
        _1819 = mistEye + (_1806 * min(1.0 / max(dot(_1806, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1891;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1891 = _1796;
            break;
        }
        vec3 _1827 = pass_TEXCOORD0 - _1819;
        float _1832 = sqrt(dot(_1827, _1827) * dot(sunDirection.xz, sunDirection.xz));
        float _1841;
        if (_1832 > 9.9999997473787516355514526367188e-05)
        {
            _1841 = clamp(dot(_1827.xz, sunDirection.xz) / _1832, 0.0, 1.0);
        }
        else
        {
            _1841 = 0.0;
        }
        float _1868 = max((_1819.y - fogFloor) * fogThinning, -4.0);
        float _1871 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1872 = _1871 - _1868;
        float _1886;
        if (abs(_1872) > 0.001000000047497451305389404296875)
        {
            _1886 = (exp(-_1868) - exp(-_1871)) / _1872;
        }
        else
        {
            _1886 = exp(-_1868);
        }
        _1891 = mix(mix(fogColor, fogSunColor, vec3(_1841)) + (fogGlow * pow(clamp(dot(normalize(_1827), sunDirection), 0.0, 1.0), 12.0)), _1796, vec3(exp(((-fogThickness) * length(_1827)) * _1886)));
        break;
    } while(false);
    vec3 _2025;
    do
    {
        if (_1801)
        {
            _2025 = _1891;
            break;
        }
        vec3 _1898 = pass_TEXCOORD0 - mistEye;
        float _1902 = dot(_1898, mistAhead.xyz);
        vec2 _1916 = vec2(0.5) + ((vec2(dot(_1898, mistAcross.xyz), dot(_1898, mistUpward.xyz)) * 0.5) / vec2(max(_1902, 9.9999997473787516355514526367188e-05)));
        float _1924 = sqrt(clamp(_1902 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1927 = floor(_1924 + (-0.5));
        float _1928 = (_1924 - 1.0) - _1927;
        float _1929 = _1927 - 1.0;
        vec4 _1954;
        do
        {
            if (_1929 < 0.0)
            {
                _1954 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1944 = mistTile.xy * 0.5;
            _1954 = textureLod(mistMap, (vec2(_1929 - mistTile.z * trunc(_1929 / mistTile.z), floor(_1929 / mistTile.z)) + clamp(_1916, _1944, vec2(1.0) - _1944)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1955 = 0.5 - _1928;
        float _1961 = min(_1927 + 1.0, mistUpward.w - 1.0);
        vec4 _1986;
        do
        {
            if (_1961 < 0.0)
            {
                _1986 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1976 = mistTile.xy * 0.5;
            _1986 = textureLod(mistMap, (vec2(_1961 - mistTile.z * trunc(_1961 / mistTile.z), floor(_1961 / mistTile.z)) + clamp(_1916, _1976, vec2(1.0) - _1976)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1987 = 0.5 + _1928;
        vec4 _2015;
        do
        {
            if (_1927 < 0.0)
            {
                _2015 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2005 = mistTile.xy * 0.5;
            _2015 = textureLod(mistMap, (vec2(_1927 - mistTile.z * trunc(_1927 / mistTile.z), floor(_1927 / mistTile.z)) + clamp(_1916, _2005, vec2(1.0) - _2005)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2020 = ((_1954 * ((0.5 * _1955) * _1955)) + (_2015 * (0.75 - (_1928 * _1928)))) + (_1986 * ((0.5 * _1987) * _1987));
        _2025 = (_1891 * _2020.w) + _2020.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2025, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _263);
}
