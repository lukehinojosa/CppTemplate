// Made from lit_plain_mist_rooms_capsules_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 5d4be72e33cfcc07
vec3 _225;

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
    vec4 _245 = texture(texture0, pass_TEXCOORD1);
    vec4 _250 = (_245 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _251 = _250.w;
    if (_251 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _257 = _250.xyz;
    vec3 _262 = _257 * ((_257 * ((_257 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _267 = normalize(pass_TEXCOORD3);
    vec3 _271 = normalize(viewPos - pass_TEXCOORD0);
    float _284;
    if ((surfaceMaps & 1) != 0)
    {
        _284 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _284 = surfaceNumbers.x;
    }
    float _295;
    if ((surfaceMaps & 4) != 0)
    {
        _295 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _295 = surfaceNumbers.y;
    }
    float _305;
    if ((surfaceMaps & 8) != 0)
    {
        _305 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _305 = 1.0;
    }
    vec3 _357;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _320 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _321 = dFdx(pass_TEXCOORD1);
        vec2 _322 = dFdy(pass_TEXCOORD1);
        vec3 _323 = dFdx(pass_TEXCOORD0);
        vec3 _325 = cross(dFdy(pass_TEXCOORD0), _267);
        vec3 _326 = cross(_267, _323);
        vec3 _331 = (_325 * _321.x) + (_326 * _322.x);
        vec3 _336 = (_325 * _321.y) + (_326 * _322.y);
        float _345 = inversesqrt(max(max(dot(_331, _331), dot(_336, _336)), 9.9999996826552253889678874634872e-21)) * ((dot(_323, _325) < 0.0) ? (-1.0) : 1.0);
        _357 = normalize((((_331 * _345) * _320.x) - ((_336 * _345) * _320.y)) + (_267 * _320.z));
    }
    else
    {
        _357 = _267;
    }
    float _358 = clamp(_295, 0.07999999821186065673828125, 1.0);
    vec3 _359 = dFdx(_357);
    vec3 _360 = dFdy(_357);
    float _365 = _358 * _358;
    float _371 = sqrt(sqrt(clamp((_365 * _365) + min(0.25 * (dot(_359, _359) + dot(_360, _360)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _373 = _262 * (1.0 - _284);
    vec3 _380 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _262, vec3(_284));
    vec3 _385 = normalize(sunDirection);
    float _386 = _371 * _371;
    float _387 = max(_386, 0.02999999932944774627685546875);
    vec3 _388 = _357 * _357;
    float _394 = _388.x;
    float _401 = _388.y;
    float _409 = _388.z;
    vec3 _412 = (((ambientCube[int(_357.x < 0.0)] * _394) + (ambientCube[(_357.y < 0.0) ? 3 : 2] * _401)) + (ambientCube[(_357.z < 0.0) ? 5 : 4] * _409)).xyz;
    float _460;
    vec3 _461;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _421 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _426 = _267 * _267;
        vec3 _454 = ((_421 * _421) * bakedRange) * clamp(_412 / max((((ambientCube[int(_267.x < 0.0)] * _426.x) + (ambientCube[(_267.y < 0.0) ? 3 : 2] * _426.y)) + (ambientCube[(_267.z < 0.0) ? 5 : 4] * _426.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _460 = clamp(dot(_454, vec3(0.333000004291534423828125)) / max(dot(_412, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _461 = _454;
    }
    else
    {
        _460 = 1.0;
        _461 = _412;
    }
    vec3 _467 = reflect(-_271, _357);
    vec4 _469 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _371) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _470 = _469.x;
    vec2 _480 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_470 * _470, exp2((-9.27999973297119140625) * max(dot(_357, _271), 0.001000000047497451305389404296875))) * _470) + _469.y)) + _469.zw;
    float _491;
    _491 = 0.0;
    float _492;
    int _494 = 0;
    for (;;)
    {
        bool _504;
        if (_494 < 16)
        {
            _504 = _494 < capsuleCount;
        }
        else
        {
            _504 = false;
        }
        if (_504)
        {
            vec3 _509 = capsuleBodies[_494].xyz - pass_TEXCOORD0;
            if (dot(_509, _509) > (capsuleBodies[_494].w * capsuleBodies[_494].w))
            {
                _492 = _491;
                int _495 = _494 + 1;
                _491 = _492;
                _494 = _495;
                continue;
            }
            int _519 = int(capsuleParts[_494].x);
            int _522 = int(capsuleParts[_494].y);
            float _524;
            _524 = _491;
            float _525;
            int _527 = _519;
            for (;;)
            {
                bool _536;
                if (_527 < (_519 + _522))
                {
                    _536 = _527 < 96;
                }
                else
                {
                    _536 = false;
                }
                if (_536)
                {
                    vec3 _546 = ((capsuleFrom[_527].xyz + capsuleTo[_527].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_546, _546) < (capsuleTo[_527].w * capsuleTo[_527].w))
                    {
                        vec3 _555 = capsuleFrom[_527].xyz - pass_TEXCOORD0;
                        vec3 _556 = capsuleTo[_527].xyz - pass_TEXCOORD0;
                        vec3 _557 = _556 - _555;
                        float _559 = max(dot(_557, _557), 9.9999999392252902907785028219223e-09);
                        float _562 = (-dot(_555, _557)) / _559;
                        vec3 _565 = _555 + (_557 * clamp(_562, 0.0, 1.0));
                        float _567 = max(length(_565), capsuleFrom[_527].w);
                        float _572 = inversesqrt(_559);
                        vec3 _573 = _557 * _572;
                        float _575 = max(length(_555), capsuleFrom[_527].w);
                        float _577 = max(length(_556), capsuleFrom[_527].w);
                        float _603 = capsuleTo[_527].w - ((0.5 * _559) * _572);
                        _525 = _524 + ((clamp((((dot(_357, _555) / _575) + (dot(_357, _556) / _577)) + ((2.0 * dot(_357, _565)) / _567)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _567) * _567) / max(_603 * _603, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_527].w * capsuleFrom[_527].w) / (_567 * _567)) + (((0.6366198062896728515625 * capsuleFrom[_527].w) / max(length(_555 + (_557 * _562)), capsuleFrom[_527].w)) * abs((dot(_556, _573) / _577) - (dot(_555, _573) / _575)))));
                    }
                    else
                    {
                        _525 = _524;
                    }
                    _524 = _525;
                    _527++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _492 = _524;
            int _495 = _494 + 1;
            _491 = _492;
            _494 = _495;
            continue;
        }
        else
        {
            break;
        }
    }
    float _617 = _305 * exp(-_491);
    vec3 _816;
    do
    {
        vec3 _763;
        bool _764;
        int _622 = 0;
        for (;;)
        {
            bool _633;
            if (_622 < 4)
            {
                _633 = _622 < roomCount;
            }
            else
            {
                _633 = false;
            }
            if (_633)
            {
                bool _649;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_622].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _649 = all(lessThan(pass_TEXCOORD0, roomHigh[_622].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _649 = false;
                }
                if (_649)
                {
                    float _656 = _467.x;
                    float _663;
                    if (_656 < 0.0)
                    {
                        _663 = min(_656, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _663 = max(_656, 9.9999997473787516355514526367188e-06);
                    }
                    float _664 = _467.y;
                    float _671;
                    if (_664 < 0.0)
                    {
                        _671 = min(_664, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _671 = max(_664, 9.9999997473787516355514526367188e-06);
                    }
                    float _672 = _467.z;
                    float _679;
                    if (_672 < 0.0)
                    {
                        _679 = min(_672, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _679 = max(_672, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _680 = vec3(_663, _671, _679);
                    vec3 _688 = max((roomLow[_622].xyz - pass_TEXCOORD0) / _680, (roomHigh[_622].xyz - pass_TEXCOORD0) / _680);
                    vec3 _701 = normalize((pass_TEXCOORD0 + (_680 * max(min(_688.x, min(_688.y, _688.z)), 0.0))) - roomPlace[_622].xyz);
                    float _705 = exp2(-floor((clamp((_371 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _711 = reflectionSize * _705;
                    vec3 _721 = _701 / vec3((abs(_701.x) + abs(_701.y)) + abs(_701.z));
                    vec2 _739;
                    if (_721.y >= 0.0)
                    {
                        _739 = _721.xz;
                    }
                    else
                    {
                        _739 = (vec2(1.0) - abs(_721.zx)) * vec2((_721.x < 0.0) ? (-1.0) : 1.0, (_721.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _763 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _705), float(_622)) + ((((((_739 * 0.5) + vec2(0.5)) * (_711 - 2.0)) + vec2(1.0)) / vec2(_711)) * _705)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _460, clamp(_371 * 2.0, 0.0, 1.0));
                    _764 = true;
                    break;
                }
                _622++;
                continue;
            }
            else
            {
                _763 = _225;
                _764 = false;
                break;
            }
        }
        if (_764)
        {
            _816 = _763;
            break;
        }
        vec3 _814;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _773 = _467 * _467;
                _814 = (((ambientCube[int(_467.x < 0.0)] * _773.x) + (ambientCube[(_467.y < 0.0) ? 3 : 2] * _773.y)) + (ambientCube[(_467.z < 0.0) ? 5 : 4] * _773.z)).xyz;
                break;
            }
            float _802 = _467.y;
            _814 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_802, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _386, 0.0199999995529651641845703125 + _386, _802)));
            break;
        } while(false);
        _816 = _814 * _460;
        break;
    } while(false);
    vec3 _819 = (((_461 * (1.0 + surfaceMoreSky)) * _373) + (_816 * ((_380 * _480.x) + vec3(_480.y * clamp(50.0 * _380.y, 0.0, 1.0))))) * _617;
    vec3 _851;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _825 = -_357;
        _851 = _819 + ((((((ambientCube[int(_825.x < 0.0)] * _394) + (ambientCube[(_825.y < 0.0) ? 3 : 2] * _401)) + (ambientCube[(_825.z < 0.0) ? 5 : 4] * _409)).xyz * surfaceGlow.w) * _373) * _617);
    }
    else
    {
        _851 = _819;
    }
    vec3 _1342;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _866;
        int _870;
        float _1097;
        do
        {
            _866 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _867 = dFdx(_866);
            vec3 _868 = dFdy(_866);
            _870 = shadowsEnabled;
            if (_870 == 0)
            {
                _1097 = 0.0;
                break;
            }
            float _874 = dot(_267, _385);
            if (_874 <= 0.0)
            {
                _1097 = 1.0;
                break;
            }
            if (_866.z > 1.0)
            {
                _1097 = 0.0;
                break;
            }
            float _885 = 1.0 - (32.0 * shadowTexel);
            vec2 _889 = _866.xy - vec2(0.5);
            vec2 _894 = abs((_889 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _898 = max(_894.x, _894.y) * 2.0;
            bool _905;
            if (_898 >= _885)
            {
                _905 = shadowCount > 1;
            }
            else
            {
                _905 = false;
            }
            int _906 = int(_905);
            bool _907 = false;
            bool _908 = true;
            float _924;
            if (!_905)
            {
                _924 = _898;
            }
            else
            {
                vec2 _919 = abs((_889 * shadowAreas[1].x) + shadowAreas[1].yz);
                _924 = max(_919.x, _919.y) * 2.0;
            }
            if (_924 >= _885)
            {
                _1097 = 0.0;
                break;
            }
            float _933 = _867.x;
            float _934 = _868.y;
            float _936 = _867.y;
            float _937 = _868.x;
            float _940 = _867.z;
            float _942 = _868.z;
            vec3 _972 = vec3(_867.xy * shadowAreas[_906].x, _940);
            vec3 _977 = vec3(_868.xy * shadowAreas[_906].x, _942);
            int _980 = 0;
            int _981 = 0;
            float _987 = shadowTexel * 0.75;
            float _988 = _866.z - ((shadowTexelDepth / shadowAreas[_906].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_874 * _874, 1.0)) / _874, ((length(vec2((_940 * _934) - (_936 * _942), (_933 * _942) - (_940 * _937))) / max(abs((_933 * _934) - (_936 * _937)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _994 = abs(_972.xy) + abs(_977.xy);
            float _998 = max(max(_994.x, _994.y), 1.0000000116860974230803549289703e-07);
            float _1001 = min(1.0, (10.0 * shadowTexel) / _998);
            float _1002 = 0.560000002384185791015625 * _1001;
            vec3 _1003 = _972 * _1002;
            float _1004 = 0.189999997615814208984375 * _1001;
            vec3 _1005 = _972 * _1004;
            vec3 _1006 = _977 * _1002;
            vec3 _1007 = _977 * _1004;
            float _1009 = shadowTexel * (-0.75);
            vec3 _1011 = (_1005 + _1006) + vec3(_1009, _1009, 0.0);
            vec2 _1015 = vec2(float(_906 - 2 * (_906 / 2)), 0.0) + vec3(((_889 * shadowAreas[_906].x) + vec2(0.5)) + shadowAreas[_906].yz, _988).xy;
            vec3 _1028 = (_1003 - _1007) + vec3(_987, _1009, 0.0);
            vec3 _1042 = (_1007 - _1003) + vec3(_1009, _987, 0.0);
            vec3 _1056 = (vec3(_987, _987, 0.0) - _1005) - _1006;
            float _1069 = 2.5 * shadowTexel;
            float _1080 = clamp(((((((textureLod(shadowMap, vec3((_1015 + _1011.xy) * shadowSpace, _988 + min(_1011.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1015 + _1028.xy) * shadowSpace, _988 + min(_1028.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1015 + _1042.xy) * shadowSpace, _988 + min(_1042.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1015 + _1056.xy) * shadowSpace, _988 + min(_1056.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1069 / clamp(1.5 * _998, shadowTexel * 0.3125, _1069), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1081 = 2;
            int _1082 = 1;
            float _1096;
            if ((_905 ? 2 : 1) < shadowCount)
            {
                _1096 = 1.0 - _1080;
            }
            else
            {
                _1096 = (1.0 - _1080) * clamp((_885 - _924) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1097 = _1096;
            break;
        } while(false);
        float _1098 = 1.0 - _1097;
        bool _1105;
        if (_870 != 0)
        {
            _1105 = shadowCount == 0;
        }
        else
        {
            _1105 = true;
        }
        bool _1111;
        if (!_1105)
        {
            _1111 = _866.z > 1.0;
        }
        else
        {
            _1111 = true;
        }
        bool _1136;
        if (!_1111)
        {
            int _1117 = shadowCount - 1;
            vec2 _1126 = abs(((_866.xy - vec2(0.5)) * shadowAreas[_1117].x) + shadowAreas[_1117].yz);
            _1136 = (max(_1126.x, _1126.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1136 = true;
        }
        float _1260;
        if (_1136)
        {
            float _1142 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1144;
            _1144 = 1.0;
            float _1145;
            int _1147 = 0;
            for (;;)
            {
                bool _1157;
                if (_1147 < 16)
                {
                    _1157 = _1147 < capsuleCount;
                }
                else
                {
                    _1157 = false;
                }
                if (_1157)
                {
                    vec3 _1162 = capsuleBodies[_1147].xyz - pass_TEXCOORD0;
                    vec3 _1166 = _1162 - (_385 * clamp(dot(_1162, _385), 0.0, 10000.0));
                    if (dot(_1166, _1166) > (capsuleParts[_1147].z * capsuleParts[_1147].z))
                    {
                        _1145 = _1144;
                        int _1148 = _1147 + 1;
                        _1144 = _1145;
                        _1147 = _1148;
                        continue;
                    }
                    int _1176 = int(capsuleParts[_1147].x);
                    int _1179 = int(capsuleParts[_1147].y);
                    float _1181;
                    _1181 = _1144;
                    float _1182;
                    int _1184 = _1176;
                    for (;;)
                    {
                        bool _1193;
                        if (_1184 < (_1176 + _1179))
                        {
                            _1193 = _1184 < 96;
                        }
                        else
                        {
                            _1193 = false;
                        }
                        if (_1193)
                        {
                            float _1258;
                            do
                            {
                                vec3 _1201 = capsuleFrom[_1184].xyz - pass_TEXCOORD0;
                                vec3 _1205 = capsuleTo[_1184].xyz - capsuleFrom[_1184].xyz;
                                float _1207 = max(dot(_1205, _1205), 9.9999999392252902907785028219223e-09);
                                float _1208 = dot(_385, _1205);
                                float _1210 = dot(_1205, _1201);
                                float _1212 = _1207 - (_1208 * _1208);
                                vec3 _1217 = _1201 + (_1205 * clamp((-_1210) / _1207, 0.0, 1.0));
                                if (dot(_1217, _1217) < ((2.25 * capsuleFrom[_1184].w) * capsuleFrom[_1184].w))
                                {
                                    _1258 = 1.0;
                                    break;
                                }
                                float _1233;
                                if (_1212 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1233 = clamp(((dot(_385, _1201) * _1207) - (_1208 * _1210)) / _1212, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1233 = 0.0;
                                }
                                vec3 _1239 = _1201 + (_1205 * clamp(((_1208 * _1233) - _1210) / _1207, 0.0, 1.0));
                                float _1241 = clamp(dot(_385, _1239), 0.0, 10000.0);
                                float _1242 = max(_1241, capsuleFrom[_1184].w);
                                float _1246 = length(_1239 - (_385 * _1241)) / _1242;
                                float _1247 = capsuleFrom[_1184].w / _1242;
                                _1258 = 1.0 - clamp((min(_1246 + _1247, _1142) - max(_1246 - _1247, -_1142)) / (2.0 * _1142), 0.0, 1.0);
                                break;
                            } while(false);
                            _1182 = _1181 * _1258;
                            _1181 = _1182;
                            _1184++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1145 = _1181;
                    int _1148 = _1147 + 1;
                    _1144 = _1145;
                    _1147 = _1148;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1260 = _1098 * _1144;
        }
        else
        {
            _1260 = _1098;
        }
        float _1261 = dot(_357, _385);
        vec3 _1264 = normalize(_385 + _271);
        vec3 _1265 = cross(_357, _1264);
        float _1267 = clamp(dot(_385, _1264), 0.0, 1.0);
        float _1270 = clamp(dot(_357, _1264), 0.0, 1.0) * _387;
        float _1274 = _387 / (dot(_1265, _1265) + (_1270 * _1270));
        float _1338;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1338 = 1.0;
                break;
            }
            vec2 _1315 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1317 = abs(_1315 - vec2(0.5));
            _1338 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1315, 0.0).x, clamp((0.5 - max(_1317.x, _1317.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1342 = _851 + ((((sunColor * clamp(_1261, 0.0, 1.0)) * (_373 + (_380 * min((_1274 * _1274) / (max(_1267 * _1267, 0.100000001490116119384765625) * ((_387 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _373) * (surfaceGlow.w * clamp(-_1261, 0.0, 1.0)))) * (_1260 * _1338));
    }
    else
    {
        _1342 = _851;
    }
    vec3 _1344;
    _1344 = _1342;
    vec3 _1345;
    int _1347 = 0;
    for (;;)
    {
        bool _1357;
        if (_1347 < 32)
        {
            _1357 = _1347 < lightCount;
        }
        else
        {
            _1357 = false;
        }
        if (_1357)
        {
            vec3 _1362 = lightPlace[_1347].xyz - pass_TEXCOORD0;
            float _1363 = dot(_1362, _1362);
            float _1366 = lightPlace[_1347].w * lightPlace[_1347].w;
            if (_1363 < _1366)
            {
                int _1378 = int(lightColor[_1347].w) & 3;
                vec3 _1391;
                if (_1378 >= 2)
                {
                    _1391 = _1362 + (lightSide[_1347].xyz * clamp((-dot(_1362, lightSide[_1347].xyz)) / max(dot(lightSide[_1347].xyz, lightSide[_1347].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1391 = _1362;
                }
                float _1392 = dot(_1391, _1391);
                vec3 _1395 = _1391 * inversesqrt(max(_1392, 9.9999999747524270787835121154785e-07));
                float _1396 = _1363 / _1366;
                float _1399 = clamp(1.0 - (_1396 * _1396), 0.0, 1.0);
                float _1405 = (_1399 * _1399) / max(_1392, max(lightAim[_1347].w * lightAim[_1347].w, 0.00999999977648258209228515625));
                float _1429;
                if (_1378 == 1)
                {
                    float _1417 = clamp((dot(-_1395, lightAim[_1347].xyz) - lightSide[_1347].x) * lightSide[_1347].y, 0.0, 1.0);
                    _1429 = _1405 * (_1417 * _1417);
                }
                else
                {
                    float _1428;
                    if (_1378 == 2)
                    {
                        _1428 = _1405 * clamp(-dot(_1395, lightAim[_1347].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1428 = _1405;
                    }
                    _1429 = _1428;
                }
                bvec3 _1438 = bvec3((int(lightColor[_1347].w) & 64) != 0);
                vec3 _1443 = normalize(_1395 + _271);
                vec3 _1444 = cross(_357, _1443);
                float _1446 = clamp(dot(_1395, _1443), 0.0, 1.0);
                float _1449 = clamp(dot(_357, _1443), 0.0, 1.0) * _387;
                float _1453 = _387 / (dot(_1444, _1444) + (_1449 * _1449));
                vec3 _1465 = (min(lightColor[_1347].xyz * _1429, vec3(1000.0)) * clamp(dot(_357, _1395), 0.0, 1.0)) * (vec3(_1438.x ? vec3(0.0).x : _373.x, _1438.y ? vec3(0.0).y : _373.y, _1438.z ? vec3(0.0).z : _373.z) + (_380 * min((_1453 * _1453) / (max(_1446 * _1446, 0.100000001490116119384765625) * ((_387 * 4.0) + 2.0)), 64.0)));
                bool _1471;
                if (lightColor[_1347].w >= 128.0)
                {
                    _1471 = any(greaterThan(_1465, vec3(0.0)));
                }
                else
                {
                    _1471 = false;
                }
                vec3 _1600;
                if (_1471)
                {
                    float _1475 = max(length(_1362), 0.001000000047497451305389404296875);
                    vec3 _1477 = _1362 / vec3(_1475);
                    float _1482 = max(max(lightAim[_1347].w, 0.0199999995529651641845703125) / _1475, 0.00200000009499490261077880859375);
                    float _1484;
                    _1484 = 1.0;
                    float _1485;
                    int _1487 = 0;
                    for (;;)
                    {
                        bool _1497;
                        if (_1487 < 16)
                        {
                            _1497 = _1487 < capsuleCount;
                        }
                        else
                        {
                            _1497 = false;
                        }
                        if (_1497)
                        {
                            vec3 _1502 = capsuleBodies[_1487].xyz - pass_TEXCOORD0;
                            vec3 _1506 = _1502 - (_1477 * clamp(dot(_1502, _1477), 0.0, _1475));
                            if (dot(_1506, _1506) > (capsuleParts[_1487].z * capsuleParts[_1487].z))
                            {
                                _1485 = _1484;
                                int _1488 = _1487 + 1;
                                _1484 = _1485;
                                _1487 = _1488;
                                continue;
                            }
                            int _1516 = int(capsuleParts[_1487].x);
                            int _1519 = int(capsuleParts[_1487].y);
                            float _1521;
                            _1521 = _1484;
                            float _1522;
                            int _1524 = _1516;
                            for (;;)
                            {
                                bool _1533;
                                if (_1524 < (_1516 + _1519))
                                {
                                    _1533 = _1524 < 96;
                                }
                                else
                                {
                                    _1533 = false;
                                }
                                if (_1533)
                                {
                                    float _1598;
                                    do
                                    {
                                        vec3 _1541 = capsuleFrom[_1524].xyz - pass_TEXCOORD0;
                                        vec3 _1545 = capsuleTo[_1524].xyz - capsuleFrom[_1524].xyz;
                                        float _1547 = max(dot(_1545, _1545), 9.9999999392252902907785028219223e-09);
                                        float _1548 = dot(_1477, _1545);
                                        float _1550 = dot(_1545, _1541);
                                        float _1552 = _1547 - (_1548 * _1548);
                                        vec3 _1557 = _1541 + (_1545 * clamp((-_1550) / _1547, 0.0, 1.0));
                                        if (dot(_1557, _1557) < ((2.25 * capsuleFrom[_1524].w) * capsuleFrom[_1524].w))
                                        {
                                            _1598 = 1.0;
                                            break;
                                        }
                                        float _1573;
                                        if (_1552 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1573 = clamp(((dot(_1477, _1541) * _1547) - (_1548 * _1550)) / _1552, 0.0, _1475);
                                        }
                                        else
                                        {
                                            _1573 = 0.0;
                                        }
                                        vec3 _1579 = _1541 + (_1545 * clamp(((_1548 * _1573) - _1550) / _1547, 0.0, 1.0));
                                        float _1581 = clamp(dot(_1477, _1579), 0.0, _1475);
                                        float _1582 = max(_1581, capsuleFrom[_1524].w);
                                        float _1586 = length(_1579 - (_1477 * _1581)) / _1582;
                                        float _1587 = capsuleFrom[_1524].w / _1582;
                                        _1598 = 1.0 - clamp((min(_1586 + _1587, _1482) - max(_1586 - _1587, -_1482)) / (2.0 * _1482), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1522 = _1521 * _1598;
                                    _1521 = _1522;
                                    _1524++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1485 = _1521;
                            int _1488 = _1487 + 1;
                            _1484 = _1485;
                            _1487 = _1488;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1600 = _1465 * _1484;
                }
                else
                {
                    _1600 = _1465;
                }
                _1345 = _1344 + _1600;
            }
            else
            {
                _1345 = _1344;
            }
            _1344 = _1345;
            _1347++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1620;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1613 = texture(texture5, pass_TEXCOORD1).xyz;
        _1620 = surfaceGlow.xyz * (_1613 * ((_1613 * ((_1613 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1620 = surfaceGlow.xyz;
    }
    vec3 _1624 = (_1344 + _1620) * exposure;
    vec3 _1697;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1697 = _1624;
            break;
        }
        vec3 _1632 = pass_TEXCOORD0 - viewPos;
        float _1634 = max(length(_1632), 0.001000000047497451305389404296875);
        float _1636 = dot(_1632, sunDirection) / _1634;
        float _1639 = airAhead * airAhead;
        float _1645 = inversesqrt(max((1.0 + _1639) - ((2.0 * airAhead) * _1636), 9.9999997473787516355514526367188e-05));
        float _1674 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1677 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1678 = _1677 - _1674;
        float _1692;
        if (abs(_1678) > 0.001000000047497451305389404296875)
        {
            _1692 = (exp(-_1674) - exp(-_1677)) / _1678;
        }
        else
        {
            _1692 = exp(-_1674);
        }
        _1697 = mix(((airEven * (1.0 + (_1636 * _1636))) + (airForward * ((((1.0 - _1639) * _1645) * _1645) * _1645))) + airAround, _1624, exp((-airHides) * (_1634 * _1692)));
        break;
    } while(false);
    vec3 _1735;
    if (isUnbounded != 0)
    {
        _1735 = _1697;
    }
    else
    {
        vec3 _1734;
        do
        {
            float _1710 = max(_1697.x, max(_1697.y, _1697.z));
            if (_1710 < 0.7599999904632568359375)
            {
                _1734 = _1697;
                break;
            }
            float _1716 = 1.0 - (0.0576000027358531951904296875 / (_1710 + (-0.519999980926513671875)));
            _1734 = mix(mix(vec3(_1716), (_1697 * _1716) / vec3(_1710), vec3(1.0 / ((0.1500000059604644775390625 * (_1710 - _1716)) + 1.0))), mix(_1697, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1697, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1697)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1735 = _1734;
    }
    bool _1740;
    vec3 _1758;
    do
    {
        _1740 = mistAhead.w <= 0.0;
        if (_1740)
        {
            _1758 = viewPos;
            break;
        }
        vec3 _1745 = pass_TEXCOORD0 - mistEye;
        _1758 = mistEye + (_1745 * min(1.0 / max(dot(_1745, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1830;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1830 = _1735;
            break;
        }
        vec3 _1766 = pass_TEXCOORD0 - _1758;
        float _1771 = sqrt(dot(_1766, _1766) * dot(sunDirection.xz, sunDirection.xz));
        float _1780;
        if (_1771 > 9.9999997473787516355514526367188e-05)
        {
            _1780 = clamp(dot(_1766.xz, sunDirection.xz) / _1771, 0.0, 1.0);
        }
        else
        {
            _1780 = 0.0;
        }
        float _1807 = max((_1758.y - fogFloor) * fogThinning, -4.0);
        float _1810 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1811 = _1810 - _1807;
        float _1825;
        if (abs(_1811) > 0.001000000047497451305389404296875)
        {
            _1825 = (exp(-_1807) - exp(-_1810)) / _1811;
        }
        else
        {
            _1825 = exp(-_1807);
        }
        _1830 = mix(mix(fogColor, fogSunColor, vec3(_1780)) + (fogGlow * pow(clamp(dot(normalize(_1766), sunDirection), 0.0, 1.0), 12.0)), _1735, vec3(exp(((-fogThickness) * length(_1766)) * _1825)));
        break;
    } while(false);
    vec3 _1964;
    do
    {
        if (_1740)
        {
            _1964 = _1830;
            break;
        }
        vec3 _1837 = pass_TEXCOORD0 - mistEye;
        float _1841 = dot(_1837, mistAhead.xyz);
        vec2 _1855 = vec2(0.5) + ((vec2(dot(_1837, mistAcross.xyz), dot(_1837, mistUpward.xyz)) * 0.5) / vec2(max(_1841, 9.9999997473787516355514526367188e-05)));
        float _1863 = sqrt(clamp(_1841 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1866 = floor(_1863 + (-0.5));
        float _1867 = (_1863 - 1.0) - _1866;
        float _1868 = _1866 - 1.0;
        vec4 _1893;
        do
        {
            if (_1868 < 0.0)
            {
                _1893 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1883 = mistTile.xy * 0.5;
            _1893 = textureLod(mistMap, (vec2(_1868 - mistTile.z * trunc(_1868 / mistTile.z), floor(_1868 / mistTile.z)) + clamp(_1855, _1883, vec2(1.0) - _1883)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1894 = 0.5 - _1867;
        float _1900 = min(_1866 + 1.0, mistUpward.w - 1.0);
        vec4 _1925;
        do
        {
            if (_1900 < 0.0)
            {
                _1925 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1915 = mistTile.xy * 0.5;
            _1925 = textureLod(mistMap, (vec2(_1900 - mistTile.z * trunc(_1900 / mistTile.z), floor(_1900 / mistTile.z)) + clamp(_1855, _1915, vec2(1.0) - _1915)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1926 = 0.5 + _1867;
        vec4 _1954;
        do
        {
            if (_1866 < 0.0)
            {
                _1954 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1944 = mistTile.xy * 0.5;
            _1954 = textureLod(mistMap, (vec2(_1866 - mistTile.z * trunc(_1866 / mistTile.z), floor(_1866 / mistTile.z)) + clamp(_1855, _1944, vec2(1.0) - _1944)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1959 = ((_1893 * ((0.5 * _1894) * _1894)) + (_1954 * (0.75 - (_1867 * _1867)))) + (_1925 * ((0.5 * _1926) * _1926));
        _1964 = (_1830 * _1959.w) + _1959.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1964, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _251);
}
