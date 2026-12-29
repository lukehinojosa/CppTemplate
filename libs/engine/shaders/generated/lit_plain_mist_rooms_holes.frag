// Made from lit_plain_mist_rooms_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. e4ddd99e37d13253
vec3 _226;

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
    vec3 _405;
    float _406;
    if (surfaceWetness > 0.0)
    {
        vec3 _363 = pass_TEXCOORD0 * 9.0;
        float _364 = _363.x;
        float _365 = _363.z;
        float _373 = _363.y;
        float _398 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_364 + (2.099999904632568359375 * sin(_365 * 0.699999988079071044921875))) + sin((_365 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_364 * 0.800000011920928955078125) + _373)))) + (0.5 * sin(((_364 + _365) * 2.900000095367431640625) + (_373 * 2.0)))) * 0.01200000010430812835693359375)));
        _405 = _262 * mix(1.0, 0.5, _398 * (1.0 - _284));
        _406 = mix(_295, min(_295, 0.180000007152557373046875), _398);
    }
    else
    {
        _405 = _262;
        _406 = _295;
    }
    float _407 = clamp(_406, 0.07999999821186065673828125, 1.0);
    vec3 _408 = dFdx(_357);
    vec3 _409 = dFdy(_357);
    float _414 = _407 * _407;
    float _420 = sqrt(sqrt(clamp((_414 * _414) + min(0.25 * (dot(_408, _408) + dot(_409, _409)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _422 = _405 * (1.0 - _284);
    vec3 _429 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _405, vec3(_284));
    vec3 _434 = normalize(sunDirection);
    float _435 = _420 * _420;
    float _436 = max(_435, 0.02999999932944774627685546875);
    vec3 _437 = _357 * _357;
    float _443 = _437.x;
    float _450 = _437.y;
    float _458 = _437.z;
    vec3 _461 = (((ambientCube[int(_357.x < 0.0)] * _443) + (ambientCube[(_357.y < 0.0) ? 3 : 2] * _450)) + (ambientCube[(_357.z < 0.0) ? 5 : 4] * _458)).xyz;
    float _509;
    vec3 _510;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _470 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _475 = _267 * _267;
        vec3 _503 = ((_470 * _470) * bakedRange) * clamp(_461 / max((((ambientCube[int(_267.x < 0.0)] * _475.x) + (ambientCube[(_267.y < 0.0) ? 3 : 2] * _475.y)) + (ambientCube[(_267.z < 0.0) ? 5 : 4] * _475.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _509 = clamp(dot(_503, vec3(0.333000004291534423828125)) / max(dot(_461, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _510 = _503;
    }
    else
    {
        _509 = 1.0;
        _510 = _461;
    }
    vec3 _516 = reflect(-_271, _357);
    vec4 _518 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _420) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _519 = _518.x;
    vec2 _529 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_519 * _519, exp2((-9.27999973297119140625) * max(dot(_357, _271), 0.001000000047497451305389404296875))) * _519) + _518.y)) + _518.zw;
    vec3 _737;
    do
    {
        vec3 _684;
        bool _685;
        int _543 = 0;
        for (;;)
        {
            bool _554;
            if (_543 < 4)
            {
                _554 = _543 < roomCount;
            }
            else
            {
                _554 = false;
            }
            if (_554)
            {
                bool _570;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_543].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _570 = all(lessThan(pass_TEXCOORD0, roomHigh[_543].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _570 = false;
                }
                if (_570)
                {
                    float _577 = _516.x;
                    float _584;
                    if (_577 < 0.0)
                    {
                        _584 = min(_577, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _584 = max(_577, 9.9999997473787516355514526367188e-06);
                    }
                    float _585 = _516.y;
                    float _592;
                    if (_585 < 0.0)
                    {
                        _592 = min(_585, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _592 = max(_585, 9.9999997473787516355514526367188e-06);
                    }
                    float _593 = _516.z;
                    float _600;
                    if (_593 < 0.0)
                    {
                        _600 = min(_593, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _600 = max(_593, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _601 = vec3(_584, _592, _600);
                    vec3 _609 = max((roomLow[_543].xyz - pass_TEXCOORD0) / _601, (roomHigh[_543].xyz - pass_TEXCOORD0) / _601);
                    vec3 _622 = normalize((pass_TEXCOORD0 + (_601 * max(min(_609.x, min(_609.y, _609.z)), 0.0))) - roomPlace[_543].xyz);
                    float _626 = exp2(-floor((clamp((_420 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _632 = reflectionSize * _626;
                    vec3 _642 = _622 / vec3((abs(_622.x) + abs(_622.y)) + abs(_622.z));
                    vec2 _660;
                    if (_642.y >= 0.0)
                    {
                        _660 = _642.xz;
                    }
                    else
                    {
                        _660 = (vec2(1.0) - abs(_642.zx)) * vec2((_642.x < 0.0) ? (-1.0) : 1.0, (_642.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _684 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _626), float(_543)) + ((((((_660 * 0.5) + vec2(0.5)) * (_632 - 2.0)) + vec2(1.0)) / vec2(_632)) * _626)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _509, clamp(_420 * 2.0, 0.0, 1.0));
                    _685 = true;
                    break;
                }
                _543++;
                continue;
            }
            else
            {
                _684 = _226;
                _685 = false;
                break;
            }
        }
        if (_685)
        {
            _737 = _684;
            break;
        }
        vec3 _735;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _694 = _516 * _516;
                _735 = (((ambientCube[int(_516.x < 0.0)] * _694.x) + (ambientCube[(_516.y < 0.0) ? 3 : 2] * _694.y)) + (ambientCube[(_516.z < 0.0) ? 5 : 4] * _694.z)).xyz;
                break;
            }
            float _723 = _516.y;
            _735 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_723, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _435, 0.0199999995529651641845703125 + _435, _723)));
            break;
        } while(false);
        _737 = _735 * _509;
        break;
    } while(false);
    vec3 _740 = (((_510 * (1.0 + surfaceMoreSky)) * _422) + (_737 * ((_429 * _529.x) + vec3(_529.y * clamp(50.0 * _429.y, 0.0, 1.0))))) * _305;
    vec3 _772;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _746 = -_357;
        _772 = _740 + ((((((ambientCube[int(_746.x < 0.0)] * _443) + (ambientCube[(_746.y < 0.0) ? 3 : 2] * _450)) + (ambientCube[(_746.z < 0.0) ? 5 : 4] * _458)).xyz * surfaceGlow.w) * _422) * _305);
    }
    else
    {
        _772 = _740;
    }
    vec3 _1101;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1018;
        do
        {
            vec3 _787 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _788 = dFdx(_787);
            vec3 _789 = dFdy(_787);
            if (shadowsEnabled == 0)
            {
                _1018 = 0.0;
                break;
            }
            float _795 = dot(_267, _434);
            if (_795 <= 0.0)
            {
                _1018 = 1.0;
                break;
            }
            float _799 = _787.z;
            if (_799 > 1.0)
            {
                _1018 = 0.0;
                break;
            }
            float _806 = 1.0 - (32.0 * shadowTexel);
            vec2 _810 = _787.xy - vec2(0.5);
            vec2 _815 = abs((_810 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _819 = max(_815.x, _815.y) * 2.0;
            bool _826;
            if (_819 >= _806)
            {
                _826 = shadowCount > 1;
            }
            else
            {
                _826 = false;
            }
            int _827 = int(_826);
            bool _828 = false;
            bool _829 = true;
            float _845;
            if (!_826)
            {
                _845 = _819;
            }
            else
            {
                vec2 _840 = abs((_810 * shadowAreas[1].x) + shadowAreas[1].yz);
                _845 = max(_840.x, _840.y) * 2.0;
            }
            if (_845 >= _806)
            {
                _1018 = 0.0;
                break;
            }
            float _854 = _788.x;
            float _855 = _789.y;
            float _857 = _788.y;
            float _858 = _789.x;
            float _861 = _788.z;
            float _863 = _789.z;
            vec3 _893 = vec3(_788.xy * shadowAreas[_827].x, _861);
            vec3 _898 = vec3(_789.xy * shadowAreas[_827].x, _863);
            int _901 = 0;
            int _902 = 0;
            float _908 = shadowTexel * 0.75;
            float _909 = _799 - ((shadowTexelDepth / shadowAreas[_827].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_795 * _795, 1.0)) / _795, ((length(vec2((_861 * _855) - (_857 * _863), (_854 * _863) - (_861 * _858))) / max(abs((_854 * _855) - (_857 * _858)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _915 = abs(_893.xy) + abs(_898.xy);
            float _919 = max(max(_915.x, _915.y), 1.0000000116860974230803549289703e-07);
            float _922 = min(1.0, (10.0 * shadowTexel) / _919);
            float _923 = 0.560000002384185791015625 * _922;
            vec3 _924 = _893 * _923;
            float _925 = 0.189999997615814208984375 * _922;
            vec3 _926 = _893 * _925;
            vec3 _927 = _898 * _923;
            vec3 _928 = _898 * _925;
            float _930 = shadowTexel * (-0.75);
            vec3 _932 = (_926 + _927) + vec3(_930, _930, 0.0);
            vec2 _936 = vec2(float(_827 - 2 * (_827 / 2)), 0.0) + vec3(((_810 * shadowAreas[_827].x) + vec2(0.5)) + shadowAreas[_827].yz, _909).xy;
            vec3 _949 = (_924 - _928) + vec3(_908, _930, 0.0);
            vec3 _963 = (_928 - _924) + vec3(_930, _908, 0.0);
            vec3 _977 = (vec3(_908, _908, 0.0) - _926) - _927;
            float _990 = 2.5 * shadowTexel;
            float _1001 = clamp(((((((textureLod(shadowMap, vec3((_936 + _932.xy) * shadowSpace, _909 + min(_932.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_936 + _949.xy) * shadowSpace, _909 + min(_949.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_936 + _963.xy) * shadowSpace, _909 + min(_963.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_936 + _977.xy) * shadowSpace, _909 + min(_977.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _990 / clamp(1.5 * _919, shadowTexel * 0.3125, _990), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1002 = 2;
            int _1003 = 1;
            float _1017;
            if ((_826 ? 2 : 1) < shadowCount)
            {
                _1017 = 1.0 - _1001;
            }
            else
            {
                _1017 = (1.0 - _1001) * clamp((_806 - _845) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1018 = _1017;
            break;
        } while(false);
        float _1020 = dot(_357, _434);
        vec3 _1023 = normalize(_434 + _271);
        vec3 _1024 = cross(_357, _1023);
        float _1026 = clamp(dot(_434, _1023), 0.0, 1.0);
        float _1029 = clamp(dot(_357, _1023), 0.0, 1.0) * _436;
        float _1033 = _436 / (dot(_1024, _1024) + (_1029 * _1029));
        float _1097;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1097 = 1.0;
                break;
            }
            vec2 _1074 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1076 = abs(_1074 - vec2(0.5));
            _1097 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1074, 0.0).x, clamp((0.5 - max(_1076.x, _1076.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1101 = _772 + ((((sunColor * clamp(_1020, 0.0, 1.0)) * (_422 + (_429 * min((_1033 * _1033) / (max(_1026 * _1026, 0.100000001490116119384765625) * ((_436 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _422) * (surfaceGlow.w * clamp(-_1020, 0.0, 1.0)))) * ((1.0 - _1018) * _1097));
    }
    else
    {
        _1101 = _772;
    }
    vec3 _1103;
    _1103 = _1101;
    vec3 _1104;
    int _1106 = 0;
    for (;;)
    {
        bool _1116;
        if (_1106 < 32)
        {
            _1116 = _1106 < lightCount;
        }
        else
        {
            _1116 = false;
        }
        if (_1116)
        {
            vec3 _1121 = lightPlace[_1106].xyz - pass_TEXCOORD0;
            float _1122 = dot(_1121, _1121);
            float _1125 = lightPlace[_1106].w * lightPlace[_1106].w;
            if (_1122 < _1125)
            {
                int _1137 = int(lightColor[_1106].w) & 3;
                vec3 _1150;
                if (_1137 >= 2)
                {
                    _1150 = _1121 + (lightSide[_1106].xyz * clamp((-dot(_1121, lightSide[_1106].xyz)) / max(dot(lightSide[_1106].xyz, lightSide[_1106].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1150 = _1121;
                }
                float _1151 = dot(_1150, _1150);
                vec3 _1154 = _1150 * inversesqrt(max(_1151, 9.9999999747524270787835121154785e-07));
                float _1155 = _1122 / _1125;
                float _1158 = clamp(1.0 - (_1155 * _1155), 0.0, 1.0);
                float _1164 = (_1158 * _1158) / max(_1151, max(lightAim[_1106].w * lightAim[_1106].w, 0.00999999977648258209228515625));
                float _1188;
                if (_1137 == 1)
                {
                    float _1176 = clamp((dot(-_1154, lightAim[_1106].xyz) - lightSide[_1106].x) * lightSide[_1106].y, 0.0, 1.0);
                    _1188 = _1164 * (_1176 * _1176);
                }
                else
                {
                    float _1187;
                    if (_1137 == 2)
                    {
                        _1187 = _1164 * clamp(-dot(_1154, lightAim[_1106].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1187 = _1164;
                    }
                    _1188 = _1187;
                }
                bvec3 _1197 = bvec3((int(lightColor[_1106].w) & 64) != 0);
                vec3 _1202 = normalize(_1154 + _271);
                vec3 _1203 = cross(_357, _1202);
                float _1205 = clamp(dot(_1154, _1202), 0.0, 1.0);
                float _1208 = clamp(dot(_357, _1202), 0.0, 1.0) * _436;
                float _1212 = _436 / (dot(_1203, _1203) + (_1208 * _1208));
                _1104 = _1103 + ((min(lightColor[_1106].xyz * _1188, vec3(1000.0)) * clamp(dot(_357, _1154), 0.0, 1.0)) * (vec3(_1197.x ? vec3(0.0).x : _422.x, _1197.y ? vec3(0.0).y : _422.y, _1197.z ? vec3(0.0).z : _422.z) + (_429 * min((_1212 * _1212) / (max(_1205 * _1205, 0.100000001490116119384765625) * ((_436 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1104 = _1103;
            }
            _1103 = _1104;
            _1106++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1244;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1237 = texture(texture5, pass_TEXCOORD1).xyz;
        _1244 = surfaceGlow.xyz * (_1237 * ((_1237 * ((_1237 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1244 = surfaceGlow.xyz;
    }
    vec3 _1248 = (_1103 + _1244) * exposure;
    vec3 _1321;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1321 = _1248;
            break;
        }
        vec3 _1256 = pass_TEXCOORD0 - viewPos;
        float _1258 = max(length(_1256), 0.001000000047497451305389404296875);
        float _1260 = dot(_1256, sunDirection) / _1258;
        float _1263 = airAhead * airAhead;
        float _1269 = inversesqrt(max((1.0 + _1263) - ((2.0 * airAhead) * _1260), 9.9999997473787516355514526367188e-05));
        float _1298 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1301 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1302 = _1301 - _1298;
        float _1316;
        if (abs(_1302) > 0.001000000047497451305389404296875)
        {
            _1316 = (exp(-_1298) - exp(-_1301)) / _1302;
        }
        else
        {
            _1316 = exp(-_1298);
        }
        _1321 = mix(((airEven * (1.0 + (_1260 * _1260))) + (airForward * ((((1.0 - _1263) * _1269) * _1269) * _1269))) + airAround, _1248, exp((-airHides) * (_1258 * _1316)));
        break;
    } while(false);
    vec3 _1359;
    if (isUnbounded != 0)
    {
        _1359 = _1321;
    }
    else
    {
        vec3 _1358;
        do
        {
            float _1334 = max(_1321.x, max(_1321.y, _1321.z));
            if (_1334 < 0.7599999904632568359375)
            {
                _1358 = _1321;
                break;
            }
            float _1340 = 1.0 - (0.0576000027358531951904296875 / (_1334 + (-0.519999980926513671875)));
            _1358 = mix(mix(vec3(_1340), (_1321 * _1340) / vec3(_1334), vec3(1.0 / ((0.1500000059604644775390625 * (_1334 - _1340)) + 1.0))), mix(_1321, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1321, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1321)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1359 = _1358;
    }
    bool _1364;
    vec3 _1382;
    do
    {
        _1364 = mistAhead.w <= 0.0;
        if (_1364)
        {
            _1382 = viewPos;
            break;
        }
        vec3 _1369 = pass_TEXCOORD0 - mistEye;
        _1382 = mistEye + (_1369 * min(1.0 / max(dot(_1369, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1454;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1454 = _1359;
            break;
        }
        vec3 _1390 = pass_TEXCOORD0 - _1382;
        float _1395 = sqrt(dot(_1390, _1390) * dot(sunDirection.xz, sunDirection.xz));
        float _1404;
        if (_1395 > 9.9999997473787516355514526367188e-05)
        {
            _1404 = clamp(dot(_1390.xz, sunDirection.xz) / _1395, 0.0, 1.0);
        }
        else
        {
            _1404 = 0.0;
        }
        float _1431 = max((_1382.y - fogFloor) * fogThinning, -4.0);
        float _1434 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1435 = _1434 - _1431;
        float _1449;
        if (abs(_1435) > 0.001000000047497451305389404296875)
        {
            _1449 = (exp(-_1431) - exp(-_1434)) / _1435;
        }
        else
        {
            _1449 = exp(-_1431);
        }
        _1454 = mix(mix(fogColor, fogSunColor, vec3(_1404)) + (fogGlow * pow(clamp(dot(normalize(_1390), sunDirection), 0.0, 1.0), 12.0)), _1359, vec3(exp(((-fogThickness) * length(_1390)) * _1449)));
        break;
    } while(false);
    vec3 _1588;
    do
    {
        if (_1364)
        {
            _1588 = _1454;
            break;
        }
        vec3 _1461 = pass_TEXCOORD0 - mistEye;
        float _1465 = dot(_1461, mistAhead.xyz);
        vec2 _1479 = vec2(0.5) + ((vec2(dot(_1461, mistAcross.xyz), dot(_1461, mistUpward.xyz)) * 0.5) / vec2(max(_1465, 9.9999997473787516355514526367188e-05)));
        float _1487 = sqrt(clamp(_1465 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1490 = floor(_1487 + (-0.5));
        float _1491 = (_1487 - 1.0) - _1490;
        float _1492 = _1490 - 1.0;
        vec4 _1517;
        do
        {
            if (_1492 < 0.0)
            {
                _1517 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1507 = mistTile.xy * 0.5;
            _1517 = textureLod(mistMap, (vec2(_1492 - mistTile.z * trunc(_1492 / mistTile.z), floor(_1492 / mistTile.z)) + clamp(_1479, _1507, vec2(1.0) - _1507)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1518 = 0.5 - _1491;
        float _1524 = min(_1490 + 1.0, mistUpward.w - 1.0);
        vec4 _1549;
        do
        {
            if (_1524 < 0.0)
            {
                _1549 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1539 = mistTile.xy * 0.5;
            _1549 = textureLod(mistMap, (vec2(_1524 - mistTile.z * trunc(_1524 / mistTile.z), floor(_1524 / mistTile.z)) + clamp(_1479, _1539, vec2(1.0) - _1539)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1550 = 0.5 + _1491;
        vec4 _1578;
        do
        {
            if (_1490 < 0.0)
            {
                _1578 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1568 = mistTile.xy * 0.5;
            _1578 = textureLod(mistMap, (vec2(_1490 - mistTile.z * trunc(_1490 / mistTile.z), floor(_1490 / mistTile.z)) + clamp(_1479, _1568, vec2(1.0) - _1568)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1583 = ((_1517 * ((0.5 * _1518) * _1518)) + (_1578 * (0.75 - (_1491 * _1491)))) + (_1549 * ((0.5 * _1550) * _1550));
        _1588 = (_1454 * _1583.w) + _1583.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1588, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _251);
}
