// Made from lit_plain_rooms_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. e43a130670ba0b5e
vec3 _218;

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
    vec3 _396;
    float _397;
    if (surfaceWetness > 0.0)
    {
        vec3 _354 = pass_TEXCOORD0 * 9.0;
        float _355 = _354.x;
        float _356 = _354.z;
        float _364 = _354.y;
        float _389 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_355 + (2.099999904632568359375 * sin(_356 * 0.699999988079071044921875))) + sin((_356 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_355 * 0.800000011920928955078125) + _364)))) + (0.5 * sin(((_355 + _356) * 2.900000095367431640625) + (_364 * 2.0)))) * 0.01200000010430812835693359375)));
        _396 = _253 * mix(1.0, 0.5, _389 * (1.0 - _275));
        _397 = mix(_286, min(_286, 0.180000007152557373046875), _389);
    }
    else
    {
        _396 = _253;
        _397 = _286;
    }
    float _398 = clamp(_397, 0.07999999821186065673828125, 1.0);
    vec3 _399 = dFdx(_348);
    vec3 _400 = dFdy(_348);
    float _405 = _398 * _398;
    float _411 = sqrt(sqrt(clamp((_405 * _405) + min(0.25 * (dot(_399, _399) + dot(_400, _400)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _413 = _396 * (1.0 - _275);
    vec3 _420 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _396, vec3(_275));
    vec3 _425 = normalize(sunDirection);
    float _426 = _411 * _411;
    float _427 = max(_426, 0.02999999932944774627685546875);
    vec3 _428 = _348 * _348;
    float _434 = _428.x;
    float _441 = _428.y;
    float _449 = _428.z;
    vec3 _452 = (((ambientCube[int(_348.x < 0.0)] * _434) + (ambientCube[(_348.y < 0.0) ? 3 : 2] * _441)) + (ambientCube[(_348.z < 0.0) ? 5 : 4] * _449)).xyz;
    float _500;
    vec3 _501;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _461 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _466 = _258 * _258;
        vec3 _494 = ((_461 * _461) * bakedRange) * clamp(_452 / max((((ambientCube[int(_258.x < 0.0)] * _466.x) + (ambientCube[(_258.y < 0.0) ? 3 : 2] * _466.y)) + (ambientCube[(_258.z < 0.0) ? 5 : 4] * _466.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _500 = clamp(dot(_494, vec3(0.333000004291534423828125)) / max(dot(_452, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _501 = _494;
    }
    else
    {
        _500 = 1.0;
        _501 = _452;
    }
    vec3 _507 = reflect(-_262, _348);
    vec4 _509 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _411) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _510 = _509.x;
    vec2 _520 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_510 * _510, exp2((-9.27999973297119140625) * max(dot(_348, _262), 0.001000000047497451305389404296875))) * _510) + _509.y)) + _509.zw;
    vec3 _728;
    do
    {
        vec3 _675;
        bool _676;
        int _534 = 0;
        for (;;)
        {
            bool _545;
            if (_534 < 4)
            {
                _545 = _534 < roomCount;
            }
            else
            {
                _545 = false;
            }
            if (_545)
            {
                bool _561;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_534].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _561 = all(lessThan(pass_TEXCOORD0, roomHigh[_534].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _561 = false;
                }
                if (_561)
                {
                    float _568 = _507.x;
                    float _575;
                    if (_568 < 0.0)
                    {
                        _575 = min(_568, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _575 = max(_568, 9.9999997473787516355514526367188e-06);
                    }
                    float _576 = _507.y;
                    float _583;
                    if (_576 < 0.0)
                    {
                        _583 = min(_576, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _583 = max(_576, 9.9999997473787516355514526367188e-06);
                    }
                    float _584 = _507.z;
                    float _591;
                    if (_584 < 0.0)
                    {
                        _591 = min(_584, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _591 = max(_584, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _592 = vec3(_575, _583, _591);
                    vec3 _600 = max((roomLow[_534].xyz - pass_TEXCOORD0) / _592, (roomHigh[_534].xyz - pass_TEXCOORD0) / _592);
                    vec3 _613 = normalize((pass_TEXCOORD0 + (_592 * max(min(_600.x, min(_600.y, _600.z)), 0.0))) - roomPlace[_534].xyz);
                    float _617 = exp2(-floor((clamp((_411 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _623 = reflectionSize * _617;
                    vec3 _633 = _613 / vec3((abs(_613.x) + abs(_613.y)) + abs(_613.z));
                    vec2 _651;
                    if (_633.y >= 0.0)
                    {
                        _651 = _633.xz;
                    }
                    else
                    {
                        _651 = (vec2(1.0) - abs(_633.zx)) * vec2((_633.x < 0.0) ? (-1.0) : 1.0, (_633.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _675 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _617), float(_534)) + ((((((_651 * 0.5) + vec2(0.5)) * (_623 - 2.0)) + vec2(1.0)) / vec2(_623)) * _617)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _500, clamp(_411 * 2.0, 0.0, 1.0));
                    _676 = true;
                    break;
                }
                _534++;
                continue;
            }
            else
            {
                _675 = _218;
                _676 = false;
                break;
            }
        }
        if (_676)
        {
            _728 = _675;
            break;
        }
        vec3 _726;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _685 = _507 * _507;
                _726 = (((ambientCube[int(_507.x < 0.0)] * _685.x) + (ambientCube[(_507.y < 0.0) ? 3 : 2] * _685.y)) + (ambientCube[(_507.z < 0.0) ? 5 : 4] * _685.z)).xyz;
                break;
            }
            float _714 = _507.y;
            _726 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_714, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _426, 0.0199999995529651641845703125 + _426, _714)));
            break;
        } while(false);
        _728 = _726 * _500;
        break;
    } while(false);
    vec3 _731 = (((_501 * (1.0 + surfaceMoreSky)) * _413) + (_728 * ((_420 * _520.x) + vec3(_520.y * clamp(50.0 * _420.y, 0.0, 1.0))))) * _296;
    vec3 _763;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _737 = -_348;
        _763 = _731 + ((((((ambientCube[int(_737.x < 0.0)] * _434) + (ambientCube[(_737.y < 0.0) ? 3 : 2] * _441)) + (ambientCube[(_737.z < 0.0) ? 5 : 4] * _449)).xyz * surfaceGlow.w) * _413) * _296);
    }
    else
    {
        _763 = _731;
    }
    vec3 _1092;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1009;
        do
        {
            vec3 _778 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _779 = dFdx(_778);
            vec3 _780 = dFdy(_778);
            if (shadowsEnabled == 0)
            {
                _1009 = 0.0;
                break;
            }
            float _786 = dot(_258, _425);
            if (_786 <= 0.0)
            {
                _1009 = 1.0;
                break;
            }
            float _790 = _778.z;
            if (_790 > 1.0)
            {
                _1009 = 0.0;
                break;
            }
            float _797 = 1.0 - (32.0 * shadowTexel);
            vec2 _801 = _778.xy - vec2(0.5);
            vec2 _806 = abs((_801 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _810 = max(_806.x, _806.y) * 2.0;
            bool _817;
            if (_810 >= _797)
            {
                _817 = shadowCount > 1;
            }
            else
            {
                _817 = false;
            }
            int _818 = int(_817);
            bool _819 = false;
            bool _820 = true;
            float _836;
            if (!_817)
            {
                _836 = _810;
            }
            else
            {
                vec2 _831 = abs((_801 * shadowAreas[1].x) + shadowAreas[1].yz);
                _836 = max(_831.x, _831.y) * 2.0;
            }
            if (_836 >= _797)
            {
                _1009 = 0.0;
                break;
            }
            float _845 = _779.x;
            float _846 = _780.y;
            float _848 = _779.y;
            float _849 = _780.x;
            float _852 = _779.z;
            float _854 = _780.z;
            vec3 _884 = vec3(_779.xy * shadowAreas[_818].x, _852);
            vec3 _889 = vec3(_780.xy * shadowAreas[_818].x, _854);
            int _892 = 0;
            int _893 = 0;
            float _899 = shadowTexel * 0.75;
            float _900 = _790 - ((shadowTexelDepth / shadowAreas[_818].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_786 * _786, 1.0)) / _786, ((length(vec2((_852 * _846) - (_848 * _854), (_845 * _854) - (_852 * _849))) / max(abs((_845 * _846) - (_848 * _849)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _906 = abs(_884.xy) + abs(_889.xy);
            float _910 = max(max(_906.x, _906.y), 1.0000000116860974230803549289703e-07);
            float _913 = min(1.0, (10.0 * shadowTexel) / _910);
            float _914 = 0.560000002384185791015625 * _913;
            vec3 _915 = _884 * _914;
            float _916 = 0.189999997615814208984375 * _913;
            vec3 _917 = _884 * _916;
            vec3 _918 = _889 * _914;
            vec3 _919 = _889 * _916;
            float _921 = shadowTexel * (-0.75);
            vec3 _923 = (_917 + _918) + vec3(_921, _921, 0.0);
            vec2 _927 = vec2(float(_818 - 2 * (_818 / 2)), 0.0) + vec3(((_801 * shadowAreas[_818].x) + vec2(0.5)) + shadowAreas[_818].yz, _900).xy;
            vec3 _940 = (_915 - _919) + vec3(_899, _921, 0.0);
            vec3 _954 = (_919 - _915) + vec3(_921, _899, 0.0);
            vec3 _968 = (vec3(_899, _899, 0.0) - _917) - _918;
            float _981 = 2.5 * shadowTexel;
            float _992 = clamp(((((((textureLod(shadowMap, vec3((_927 + _923.xy) * shadowSpace, _900 + min(_923.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_927 + _940.xy) * shadowSpace, _900 + min(_940.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_927 + _954.xy) * shadowSpace, _900 + min(_954.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_927 + _968.xy) * shadowSpace, _900 + min(_968.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _981 / clamp(1.5 * _910, shadowTexel * 0.3125, _981), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _993 = 2;
            int _994 = 1;
            float _1008;
            if ((_817 ? 2 : 1) < shadowCount)
            {
                _1008 = 1.0 - _992;
            }
            else
            {
                _1008 = (1.0 - _992) * clamp((_797 - _836) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1009 = _1008;
            break;
        } while(false);
        float _1011 = dot(_348, _425);
        vec3 _1014 = normalize(_425 + _262);
        vec3 _1015 = cross(_348, _1014);
        float _1017 = clamp(dot(_425, _1014), 0.0, 1.0);
        float _1020 = clamp(dot(_348, _1014), 0.0, 1.0) * _427;
        float _1024 = _427 / (dot(_1015, _1015) + (_1020 * _1020));
        float _1088;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1088 = 1.0;
                break;
            }
            vec2 _1065 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1067 = abs(_1065 - vec2(0.5));
            _1088 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1065, 0.0).x, clamp((0.5 - max(_1067.x, _1067.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1092 = _763 + ((((sunColor * clamp(_1011, 0.0, 1.0)) * (_413 + (_420 * min((_1024 * _1024) / (max(_1017 * _1017, 0.100000001490116119384765625) * ((_427 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _413) * (surfaceGlow.w * clamp(-_1011, 0.0, 1.0)))) * ((1.0 - _1009) * _1088));
    }
    else
    {
        _1092 = _763;
    }
    vec3 _1094;
    _1094 = _1092;
    vec3 _1095;
    int _1097 = 0;
    for (;;)
    {
        bool _1107;
        if (_1097 < 32)
        {
            _1107 = _1097 < lightCount;
        }
        else
        {
            _1107 = false;
        }
        if (_1107)
        {
            vec3 _1112 = lightPlace[_1097].xyz - pass_TEXCOORD0;
            float _1113 = dot(_1112, _1112);
            float _1116 = lightPlace[_1097].w * lightPlace[_1097].w;
            if (_1113 < _1116)
            {
                int _1128 = int(lightColor[_1097].w) & 3;
                vec3 _1141;
                if (_1128 >= 2)
                {
                    _1141 = _1112 + (lightSide[_1097].xyz * clamp((-dot(_1112, lightSide[_1097].xyz)) / max(dot(lightSide[_1097].xyz, lightSide[_1097].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1141 = _1112;
                }
                float _1142 = dot(_1141, _1141);
                vec3 _1145 = _1141 * inversesqrt(max(_1142, 9.9999999747524270787835121154785e-07));
                float _1146 = _1113 / _1116;
                float _1149 = clamp(1.0 - (_1146 * _1146), 0.0, 1.0);
                float _1155 = (_1149 * _1149) / max(_1142, max(lightAim[_1097].w * lightAim[_1097].w, 0.00999999977648258209228515625));
                float _1179;
                if (_1128 == 1)
                {
                    float _1167 = clamp((dot(-_1145, lightAim[_1097].xyz) - lightSide[_1097].x) * lightSide[_1097].y, 0.0, 1.0);
                    _1179 = _1155 * (_1167 * _1167);
                }
                else
                {
                    float _1178;
                    if (_1128 == 2)
                    {
                        _1178 = _1155 * clamp(-dot(_1145, lightAim[_1097].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1178 = _1155;
                    }
                    _1179 = _1178;
                }
                bvec3 _1188 = bvec3((int(lightColor[_1097].w) & 64) != 0);
                vec3 _1193 = normalize(_1145 + _262);
                vec3 _1194 = cross(_348, _1193);
                float _1196 = clamp(dot(_1145, _1193), 0.0, 1.0);
                float _1199 = clamp(dot(_348, _1193), 0.0, 1.0) * _427;
                float _1203 = _427 / (dot(_1194, _1194) + (_1199 * _1199));
                _1095 = _1094 + ((min(lightColor[_1097].xyz * _1179, vec3(1000.0)) * clamp(dot(_348, _1145), 0.0, 1.0)) * (vec3(_1188.x ? vec3(0.0).x : _413.x, _1188.y ? vec3(0.0).y : _413.y, _1188.z ? vec3(0.0).z : _413.z) + (_420 * min((_1203 * _1203) / (max(_1196 * _1196, 0.100000001490116119384765625) * ((_427 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1095 = _1094;
            }
            _1094 = _1095;
            _1097++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1235;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1228 = texture(texture5, pass_TEXCOORD1).xyz;
        _1235 = surfaceGlow.xyz * (_1228 * ((_1228 * ((_1228 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1235 = surfaceGlow.xyz;
    }
    vec3 _1239 = (_1094 + _1235) * exposure;
    vec3 _1312;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1312 = _1239;
            break;
        }
        vec3 _1247 = pass_TEXCOORD0 - viewPos;
        float _1249 = max(length(_1247), 0.001000000047497451305389404296875);
        float _1251 = dot(_1247, sunDirection) / _1249;
        float _1254 = airAhead * airAhead;
        float _1260 = inversesqrt(max((1.0 + _1254) - ((2.0 * airAhead) * _1251), 9.9999997473787516355514526367188e-05));
        float _1289 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1292 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1293 = _1292 - _1289;
        float _1307;
        if (abs(_1293) > 0.001000000047497451305389404296875)
        {
            _1307 = (exp(-_1289) - exp(-_1292)) / _1293;
        }
        else
        {
            _1307 = exp(-_1289);
        }
        _1312 = mix(((airEven * (1.0 + (_1251 * _1251))) + (airForward * ((((1.0 - _1254) * _1260) * _1260) * _1260))) + airAround, _1239, exp((-airHides) * (_1249 * _1307)));
        break;
    } while(false);
    vec3 _1350;
    if (isUnbounded != 0)
    {
        _1350 = _1312;
    }
    else
    {
        vec3 _1349;
        do
        {
            float _1325 = max(_1312.x, max(_1312.y, _1312.z));
            if (_1325 < 0.7599999904632568359375)
            {
                _1349 = _1312;
                break;
            }
            float _1331 = 1.0 - (0.0576000027358531951904296875 / (_1325 + (-0.519999980926513671875)));
            _1349 = mix(mix(vec3(_1331), (_1312 * _1331) / vec3(_1325), vec3(1.0 / ((0.1500000059604644775390625 * (_1325 - _1331)) + 1.0))), mix(_1312, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1312, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1312)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1350 = _1349;
    }
    vec3 _1422;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1422 = _1350;
            break;
        }
        vec3 _1358 = pass_TEXCOORD0 - viewPos;
        float _1363 = sqrt(dot(_1358, _1358) * dot(sunDirection.xz, sunDirection.xz));
        float _1372;
        if (_1363 > 9.9999997473787516355514526367188e-05)
        {
            _1372 = clamp(dot(_1358.xz, sunDirection.xz) / _1363, 0.0, 1.0);
        }
        else
        {
            _1372 = 0.0;
        }
        float _1399 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1402 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1403 = _1402 - _1399;
        float _1417;
        if (abs(_1403) > 0.001000000047497451305389404296875)
        {
            _1417 = (exp(-_1399) - exp(-_1402)) / _1403;
        }
        else
        {
            _1417 = exp(-_1399);
        }
        _1422 = mix(mix(fogColor, fogSunColor, vec3(_1372)) + (fogGlow * pow(clamp(dot(normalize(_1358), sunDirection), 0.0, 1.0), 12.0)), _1350, vec3(exp(((-fogThickness) * length(_1358)) * _1417)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1422, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _242);
}
