// Made from lit_plain_mist_rooms.frag.hlsl by tools/build_shaders.py; edit that file instead. b590d6753b04b9c1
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
    vec3 _251 = _250.xyz;
    vec3 _256 = _251 * ((_251 * ((_251 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _261 = normalize(pass_TEXCOORD3);
    vec3 _265 = normalize(viewPos - pass_TEXCOORD0);
    float _278;
    if ((surfaceMaps & 1) != 0)
    {
        _278 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _278 = surfaceNumbers.x;
    }
    float _289;
    if ((surfaceMaps & 4) != 0)
    {
        _289 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _289 = surfaceNumbers.y;
    }
    float _299;
    if ((surfaceMaps & 8) != 0)
    {
        _299 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _299 = 1.0;
    }
    vec3 _351;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _314 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _315 = dFdx(pass_TEXCOORD1);
        vec2 _316 = dFdy(pass_TEXCOORD1);
        vec3 _317 = dFdx(pass_TEXCOORD0);
        vec3 _319 = cross(dFdy(pass_TEXCOORD0), _261);
        vec3 _320 = cross(_261, _317);
        vec3 _325 = (_319 * _315.x) + (_320 * _316.x);
        vec3 _330 = (_319 * _315.y) + (_320 * _316.y);
        float _339 = inversesqrt(max(max(dot(_325, _325), dot(_330, _330)), 9.9999996826552253889678874634872e-21)) * ((dot(_317, _319) < 0.0) ? (-1.0) : 1.0);
        _351 = normalize((((_325 * _339) * _314.x) - ((_330 * _339) * _314.y)) + (_261 * _314.z));
    }
    else
    {
        _351 = _261;
    }
    vec3 _399;
    float _400;
    if (surfaceWetness > 0.0)
    {
        vec3 _357 = pass_TEXCOORD0 * 9.0;
        float _358 = _357.x;
        float _359 = _357.z;
        float _367 = _357.y;
        float _392 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_358 + (2.099999904632568359375 * sin(_359 * 0.699999988079071044921875))) + sin((_359 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_358 * 0.800000011920928955078125) + _367)))) + (0.5 * sin(((_358 + _359) * 2.900000095367431640625) + (_367 * 2.0)))) * 0.01200000010430812835693359375)));
        _399 = _256 * mix(1.0, 0.5, _392 * (1.0 - _278));
        _400 = mix(_289, min(_289, 0.180000007152557373046875), _392);
    }
    else
    {
        _399 = _256;
        _400 = _289;
    }
    float _401 = clamp(_400, 0.07999999821186065673828125, 1.0);
    vec3 _402 = dFdx(_351);
    vec3 _403 = dFdy(_351);
    float _408 = _401 * _401;
    float _414 = sqrt(sqrt(clamp((_408 * _408) + min(0.25 * (dot(_402, _402) + dot(_403, _403)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _416 = _399 * (1.0 - _278);
    vec3 _423 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _399, vec3(_278));
    vec3 _428 = normalize(sunDirection);
    float _429 = _414 * _414;
    float _430 = max(_429, 0.02999999932944774627685546875);
    vec3 _431 = _351 * _351;
    float _437 = _431.x;
    float _444 = _431.y;
    float _452 = _431.z;
    vec3 _455 = (((ambientCube[int(_351.x < 0.0)] * _437) + (ambientCube[(_351.y < 0.0) ? 3 : 2] * _444)) + (ambientCube[(_351.z < 0.0) ? 5 : 4] * _452)).xyz;
    float _503;
    vec3 _504;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _464 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _469 = _261 * _261;
        vec3 _497 = ((_464 * _464) * bakedRange) * clamp(_455 / max((((ambientCube[int(_261.x < 0.0)] * _469.x) + (ambientCube[(_261.y < 0.0) ? 3 : 2] * _469.y)) + (ambientCube[(_261.z < 0.0) ? 5 : 4] * _469.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _503 = clamp(dot(_497, vec3(0.333000004291534423828125)) / max(dot(_455, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _504 = _497;
    }
    else
    {
        _503 = 1.0;
        _504 = _455;
    }
    vec3 _510 = reflect(-_265, _351);
    vec4 _512 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _414) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _513 = _512.x;
    vec2 _523 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_513 * _513, exp2((-9.27999973297119140625) * max(dot(_351, _265), 0.001000000047497451305389404296875))) * _513) + _512.y)) + _512.zw;
    vec3 _731;
    do
    {
        vec3 _678;
        bool _679;
        int _537 = 0;
        for (;;)
        {
            bool _548;
            if (_537 < 4)
            {
                _548 = _537 < roomCount;
            }
            else
            {
                _548 = false;
            }
            if (_548)
            {
                bool _564;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_537].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _564 = all(lessThan(pass_TEXCOORD0, roomHigh[_537].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _564 = false;
                }
                if (_564)
                {
                    float _571 = _510.x;
                    float _578;
                    if (_571 < 0.0)
                    {
                        _578 = min(_571, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _578 = max(_571, 9.9999997473787516355514526367188e-06);
                    }
                    float _579 = _510.y;
                    float _586;
                    if (_579 < 0.0)
                    {
                        _586 = min(_579, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _586 = max(_579, 9.9999997473787516355514526367188e-06);
                    }
                    float _587 = _510.z;
                    float _594;
                    if (_587 < 0.0)
                    {
                        _594 = min(_587, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _594 = max(_587, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _595 = vec3(_578, _586, _594);
                    vec3 _603 = max((roomLow[_537].xyz - pass_TEXCOORD0) / _595, (roomHigh[_537].xyz - pass_TEXCOORD0) / _595);
                    vec3 _616 = normalize((pass_TEXCOORD0 + (_595 * max(min(_603.x, min(_603.y, _603.z)), 0.0))) - roomPlace[_537].xyz);
                    float _620 = exp2(-floor((clamp((_414 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _626 = reflectionSize * _620;
                    vec3 _636 = _616 / vec3((abs(_616.x) + abs(_616.y)) + abs(_616.z));
                    vec2 _654;
                    if (_636.y >= 0.0)
                    {
                        _654 = _636.xz;
                    }
                    else
                    {
                        _654 = (vec2(1.0) - abs(_636.zx)) * vec2((_636.x < 0.0) ? (-1.0) : 1.0, (_636.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _678 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _620), float(_537)) + ((((((_654 * 0.5) + vec2(0.5)) * (_626 - 2.0)) + vec2(1.0)) / vec2(_626)) * _620)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _503, clamp(_414 * 2.0, 0.0, 1.0));
                    _679 = true;
                    break;
                }
                _537++;
                continue;
            }
            else
            {
                _678 = _226;
                _679 = false;
                break;
            }
        }
        if (_679)
        {
            _731 = _678;
            break;
        }
        vec3 _729;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _688 = _510 * _510;
                _729 = (((ambientCube[int(_510.x < 0.0)] * _688.x) + (ambientCube[(_510.y < 0.0) ? 3 : 2] * _688.y)) + (ambientCube[(_510.z < 0.0) ? 5 : 4] * _688.z)).xyz;
                break;
            }
            float _717 = _510.y;
            _729 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_717, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _429, 0.0199999995529651641845703125 + _429, _717)));
            break;
        } while(false);
        _731 = _729 * _503;
        break;
    } while(false);
    vec3 _734 = (((_504 * (1.0 + surfaceMoreSky)) * _416) + (_731 * ((_423 * _523.x) + vec3(_523.y * clamp(50.0 * _423.y, 0.0, 1.0))))) * _299;
    vec3 _766;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _740 = -_351;
        _766 = _734 + ((((((ambientCube[int(_740.x < 0.0)] * _437) + (ambientCube[(_740.y < 0.0) ? 3 : 2] * _444)) + (ambientCube[(_740.z < 0.0) ? 5 : 4] * _452)).xyz * surfaceGlow.w) * _416) * _299);
    }
    else
    {
        _766 = _734;
    }
    vec3 _1095;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1012;
        do
        {
            vec3 _781 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _782 = dFdx(_781);
            vec3 _783 = dFdy(_781);
            if (shadowsEnabled == 0)
            {
                _1012 = 0.0;
                break;
            }
            float _789 = dot(_261, _428);
            if (_789 <= 0.0)
            {
                _1012 = 1.0;
                break;
            }
            float _793 = _781.z;
            if (_793 > 1.0)
            {
                _1012 = 0.0;
                break;
            }
            float _800 = 1.0 - (32.0 * shadowTexel);
            vec2 _804 = _781.xy - vec2(0.5);
            vec2 _809 = abs((_804 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _813 = max(_809.x, _809.y) * 2.0;
            bool _820;
            if (_813 >= _800)
            {
                _820 = shadowCount > 1;
            }
            else
            {
                _820 = false;
            }
            int _821 = int(_820);
            bool _822 = false;
            bool _823 = true;
            float _839;
            if (!_820)
            {
                _839 = _813;
            }
            else
            {
                vec2 _834 = abs((_804 * shadowAreas[1].x) + shadowAreas[1].yz);
                _839 = max(_834.x, _834.y) * 2.0;
            }
            if (_839 >= _800)
            {
                _1012 = 0.0;
                break;
            }
            float _848 = _782.x;
            float _849 = _783.y;
            float _851 = _782.y;
            float _852 = _783.x;
            float _855 = _782.z;
            float _857 = _783.z;
            vec3 _887 = vec3(_782.xy * shadowAreas[_821].x, _855);
            vec3 _892 = vec3(_783.xy * shadowAreas[_821].x, _857);
            int _895 = 0;
            int _896 = 0;
            float _902 = shadowTexel * 0.75;
            float _903 = _793 - ((shadowTexelDepth / shadowAreas[_821].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_789 * _789, 1.0)) / _789, ((length(vec2((_855 * _849) - (_851 * _857), (_848 * _857) - (_855 * _852))) / max(abs((_848 * _849) - (_851 * _852)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _909 = abs(_887.xy) + abs(_892.xy);
            float _913 = max(max(_909.x, _909.y), 1.0000000116860974230803549289703e-07);
            float _916 = min(1.0, (10.0 * shadowTexel) / _913);
            float _917 = 0.560000002384185791015625 * _916;
            vec3 _918 = _887 * _917;
            float _919 = 0.189999997615814208984375 * _916;
            vec3 _920 = _887 * _919;
            vec3 _921 = _892 * _917;
            vec3 _922 = _892 * _919;
            float _924 = shadowTexel * (-0.75);
            vec3 _926 = (_920 + _921) + vec3(_924, _924, 0.0);
            vec2 _930 = vec2(float(_821 - 2 * (_821 / 2)), 0.0) + vec3(((_804 * shadowAreas[_821].x) + vec2(0.5)) + shadowAreas[_821].yz, _903).xy;
            vec3 _943 = (_918 - _922) + vec3(_902, _924, 0.0);
            vec3 _957 = (_922 - _918) + vec3(_924, _902, 0.0);
            vec3 _971 = (vec3(_902, _902, 0.0) - _920) - _921;
            float _984 = 2.5 * shadowTexel;
            float _995 = clamp(((((((textureLod(shadowMap, vec3((_930 + _926.xy) * shadowSpace, _903 + min(_926.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_930 + _943.xy) * shadowSpace, _903 + min(_943.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_930 + _957.xy) * shadowSpace, _903 + min(_957.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_930 + _971.xy) * shadowSpace, _903 + min(_971.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _984 / clamp(1.5 * _913, shadowTexel * 0.3125, _984), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _996 = 2;
            int _997 = 1;
            float _1011;
            if ((_820 ? 2 : 1) < shadowCount)
            {
                _1011 = 1.0 - _995;
            }
            else
            {
                _1011 = (1.0 - _995) * clamp((_800 - _839) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1012 = _1011;
            break;
        } while(false);
        float _1014 = dot(_351, _428);
        vec3 _1017 = normalize(_428 + _265);
        vec3 _1018 = cross(_351, _1017);
        float _1020 = clamp(dot(_428, _1017), 0.0, 1.0);
        float _1023 = clamp(dot(_351, _1017), 0.0, 1.0) * _430;
        float _1027 = _430 / (dot(_1018, _1018) + (_1023 * _1023));
        float _1091;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1091 = 1.0;
                break;
            }
            vec2 _1068 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1070 = abs(_1068 - vec2(0.5));
            _1091 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1068, 0.0).x, clamp((0.5 - max(_1070.x, _1070.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1095 = _766 + ((((sunColor * clamp(_1014, 0.0, 1.0)) * (_416 + (_423 * min((_1027 * _1027) / (max(_1020 * _1020, 0.100000001490116119384765625) * ((_430 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _416) * (surfaceGlow.w * clamp(-_1014, 0.0, 1.0)))) * ((1.0 - _1012) * _1091));
    }
    else
    {
        _1095 = _766;
    }
    vec3 _1097;
    _1097 = _1095;
    vec3 _1098;
    int _1100 = 0;
    for (;;)
    {
        bool _1110;
        if (_1100 < 32)
        {
            _1110 = _1100 < lightCount;
        }
        else
        {
            _1110 = false;
        }
        if (_1110)
        {
            vec3 _1115 = lightPlace[_1100].xyz - pass_TEXCOORD0;
            float _1116 = dot(_1115, _1115);
            float _1119 = lightPlace[_1100].w * lightPlace[_1100].w;
            if (_1116 < _1119)
            {
                int _1131 = int(lightColor[_1100].w) & 3;
                vec3 _1144;
                if (_1131 >= 2)
                {
                    _1144 = _1115 + (lightSide[_1100].xyz * clamp((-dot(_1115, lightSide[_1100].xyz)) / max(dot(lightSide[_1100].xyz, lightSide[_1100].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1144 = _1115;
                }
                float _1145 = dot(_1144, _1144);
                vec3 _1148 = _1144 * inversesqrt(max(_1145, 9.9999999747524270787835121154785e-07));
                float _1149 = _1116 / _1119;
                float _1152 = clamp(1.0 - (_1149 * _1149), 0.0, 1.0);
                float _1158 = (_1152 * _1152) / max(_1145, max(lightAim[_1100].w * lightAim[_1100].w, 0.00999999977648258209228515625));
                float _1182;
                if (_1131 == 1)
                {
                    float _1170 = clamp((dot(-_1148, lightAim[_1100].xyz) - lightSide[_1100].x) * lightSide[_1100].y, 0.0, 1.0);
                    _1182 = _1158 * (_1170 * _1170);
                }
                else
                {
                    float _1181;
                    if (_1131 == 2)
                    {
                        _1181 = _1158 * clamp(-dot(_1148, lightAim[_1100].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1181 = _1158;
                    }
                    _1182 = _1181;
                }
                bvec3 _1191 = bvec3((int(lightColor[_1100].w) & 64) != 0);
                vec3 _1196 = normalize(_1148 + _265);
                vec3 _1197 = cross(_351, _1196);
                float _1199 = clamp(dot(_1148, _1196), 0.0, 1.0);
                float _1202 = clamp(dot(_351, _1196), 0.0, 1.0) * _430;
                float _1206 = _430 / (dot(_1197, _1197) + (_1202 * _1202));
                _1098 = _1097 + ((min(lightColor[_1100].xyz * _1182, vec3(1000.0)) * clamp(dot(_351, _1148), 0.0, 1.0)) * (vec3(_1191.x ? vec3(0.0).x : _416.x, _1191.y ? vec3(0.0).y : _416.y, _1191.z ? vec3(0.0).z : _416.z) + (_423 * min((_1206 * _1206) / (max(_1199 * _1199, 0.100000001490116119384765625) * ((_430 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1098 = _1097;
            }
            _1097 = _1098;
            _1100++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1238;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1231 = texture(texture5, pass_TEXCOORD1).xyz;
        _1238 = surfaceGlow.xyz * (_1231 * ((_1231 * ((_1231 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1238 = surfaceGlow.xyz;
    }
    vec3 _1242 = (_1097 + _1238) * exposure;
    vec3 _1315;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1315 = _1242;
            break;
        }
        vec3 _1250 = pass_TEXCOORD0 - viewPos;
        float _1252 = max(length(_1250), 0.001000000047497451305389404296875);
        float _1254 = dot(_1250, sunDirection) / _1252;
        float _1257 = airAhead * airAhead;
        float _1263 = inversesqrt(max((1.0 + _1257) - ((2.0 * airAhead) * _1254), 9.9999997473787516355514526367188e-05));
        float _1292 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1295 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1296 = _1295 - _1292;
        float _1310;
        if (abs(_1296) > 0.001000000047497451305389404296875)
        {
            _1310 = (exp(-_1292) - exp(-_1295)) / _1296;
        }
        else
        {
            _1310 = exp(-_1292);
        }
        _1315 = mix(((airEven * (1.0 + (_1254 * _1254))) + (airForward * ((((1.0 - _1257) * _1263) * _1263) * _1263))) + airAround, _1242, exp((-airHides) * (_1252 * _1310)));
        break;
    } while(false);
    vec3 _1353;
    if (isUnbounded != 0)
    {
        _1353 = _1315;
    }
    else
    {
        vec3 _1352;
        do
        {
            float _1328 = max(_1315.x, max(_1315.y, _1315.z));
            if (_1328 < 0.7599999904632568359375)
            {
                _1352 = _1315;
                break;
            }
            float _1334 = 1.0 - (0.0576000027358531951904296875 / (_1328 + (-0.519999980926513671875)));
            _1352 = mix(mix(vec3(_1334), (_1315 * _1334) / vec3(_1328), vec3(1.0 / ((0.1500000059604644775390625 * (_1328 - _1334)) + 1.0))), mix(_1315, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1315, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1315)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1353 = _1352;
    }
    bool _1358;
    vec3 _1376;
    do
    {
        _1358 = mistAhead.w <= 0.0;
        if (_1358)
        {
            _1376 = viewPos;
            break;
        }
        vec3 _1363 = pass_TEXCOORD0 - mistEye;
        _1376 = mistEye + (_1363 * min(1.0 / max(dot(_1363, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1448;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1448 = _1353;
            break;
        }
        vec3 _1384 = pass_TEXCOORD0 - _1376;
        float _1389 = sqrt(dot(_1384, _1384) * dot(sunDirection.xz, sunDirection.xz));
        float _1398;
        if (_1389 > 9.9999997473787516355514526367188e-05)
        {
            _1398 = clamp(dot(_1384.xz, sunDirection.xz) / _1389, 0.0, 1.0);
        }
        else
        {
            _1398 = 0.0;
        }
        float _1425 = max((_1376.y - fogFloor) * fogThinning, -4.0);
        float _1428 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1429 = _1428 - _1425;
        float _1443;
        if (abs(_1429) > 0.001000000047497451305389404296875)
        {
            _1443 = (exp(-_1425) - exp(-_1428)) / _1429;
        }
        else
        {
            _1443 = exp(-_1425);
        }
        _1448 = mix(mix(fogColor, fogSunColor, vec3(_1398)) + (fogGlow * pow(clamp(dot(normalize(_1384), sunDirection), 0.0, 1.0), 12.0)), _1353, vec3(exp(((-fogThickness) * length(_1384)) * _1443)));
        break;
    } while(false);
    vec3 _1582;
    do
    {
        if (_1358)
        {
            _1582 = _1448;
            break;
        }
        vec3 _1455 = pass_TEXCOORD0 - mistEye;
        float _1459 = dot(_1455, mistAhead.xyz);
        vec2 _1473 = vec2(0.5) + ((vec2(dot(_1455, mistAcross.xyz), dot(_1455, mistUpward.xyz)) * 0.5) / vec2(max(_1459, 9.9999997473787516355514526367188e-05)));
        float _1481 = sqrt(clamp(_1459 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1484 = floor(_1481 + (-0.5));
        float _1485 = (_1481 - 1.0) - _1484;
        float _1486 = _1484 - 1.0;
        vec4 _1511;
        do
        {
            if (_1486 < 0.0)
            {
                _1511 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1501 = mistTile.xy * 0.5;
            _1511 = textureLod(mistMap, (vec2(_1486 - mistTile.z * trunc(_1486 / mistTile.z), floor(_1486 / mistTile.z)) + clamp(_1473, _1501, vec2(1.0) - _1501)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1512 = 0.5 - _1485;
        float _1518 = min(_1484 + 1.0, mistUpward.w - 1.0);
        vec4 _1543;
        do
        {
            if (_1518 < 0.0)
            {
                _1543 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1533 = mistTile.xy * 0.5;
            _1543 = textureLod(mistMap, (vec2(_1518 - mistTile.z * trunc(_1518 / mistTile.z), floor(_1518 / mistTile.z)) + clamp(_1473, _1533, vec2(1.0) - _1533)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1544 = 0.5 + _1485;
        vec4 _1572;
        do
        {
            if (_1484 < 0.0)
            {
                _1572 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1562 = mistTile.xy * 0.5;
            _1572 = textureLod(mistMap, (vec2(_1484 - mistTile.z * trunc(_1484 / mistTile.z), floor(_1484 / mistTile.z)) + clamp(_1473, _1562, vec2(1.0) - _1562)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1577 = ((_1511 * ((0.5 * _1512) * _1512)) + (_1572 * (0.75 - (_1485 * _1485)))) + (_1543 * ((0.5 * _1544) * _1544));
        _1582 = (_1448 * _1577.w) + _1577.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1582, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _250.w);
}
