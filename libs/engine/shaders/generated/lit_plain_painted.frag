// Made from lit_plain_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. b6d0e8817c1f96cb
uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec4 surfaceGlow;
uniform vec4 paintLayers[5];
uniform vec4 paintLook;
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
uniform sampler2D texture2;
uniform sampler2D texture3;
uniform sampler2D texture4;
uniform sampler2D bakedMap;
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
    vec3 _230 = normalize(pass_TEXCOORD3);
    vec3 _231 = dFdx(pass_TEXCOORD0);
    vec3 _232 = dFdy(pass_TEXCOORD0);
    vec2 _236 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _238 = _231.xz * paintLook.x;
    vec2 _240 = _232.xz * paintLook.x;
    float _241 = _230.x;
    float _243 = _230.z;
    bool _245 = abs(_241) > abs(_243);
    vec2 _251;
    if (_245)
    {
        _251 = pass_TEXCOORD0.zy;
    }
    else
    {
        _251 = pass_TEXCOORD0.xy;
    }
    vec2 _252 = _251 * paintLook.x;
    vec2 _258;
    if (_245)
    {
        _258 = _231.zy;
    }
    else
    {
        _258 = _231.xy;
    }
    vec2 _259 = _258 * paintLook.x;
    vec2 _265;
    if (_245)
    {
        _265 = _232.zy;
    }
    else
    {
        _265 = _232.xy;
    }
    vec2 _266 = _265 * paintLook.x;
    float _267 = _230.y;
    float _268 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _267);
    float _269 = 1.0 - _268;
    float _270 = _236.x;
    float _272 = _236.y;
    vec2 _279 = vec2((_270 * 0.800000011920928955078125) - (_272 * 0.60000002384185791015625), (_270 * 0.60000002384185791015625) + (_272 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _280 = _238.x;
    float _282 = _238.y;
    vec2 _289 = vec2((_280 * 0.800000011920928955078125) - (_282 * 0.60000002384185791015625), (_280 * 0.60000002384185791015625) + (_282 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _290 = _240.x;
    float _292 = _240.y;
    vec2 _299 = vec2((_290 * 0.800000011920928955078125) - (_292 * 0.60000002384185791015625), (_290 * 0.60000002384185791015625) + (_292 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _221[5];
    _221[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _221[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _221[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _221[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _221[0] = clamp((((1.0 - _221[1]) - _221[2]) - _221[3]) - _221[4], 0.0, 1.0);
    float _327;
    _327 = 0.0;
    vec4 _222[5];
    vec3 _223[5];
    float _328;
    for (int _330 = 0; _330 < 5; _327 = _328, _330++)
    {
        _222[_330] = vec4(0.0);
        _223[_330] = vec3(0.0);
        if (_221[_330] > 0.0040000001899898052215576171875)
        {
            vec4 _381;
            if (_269 < 1.0)
            {
                vec4 _380;
                do
                {
                    if (_330 == 0)
                    {
                        _380 = textureGrad(texture0, _236, _238, _240);
                        break;
                    }
                    if (_330 == 1)
                    {
                        _380 = textureGrad(texture1, _236, _238, _240);
                        break;
                    }
                    if (_330 == 2)
                    {
                        _380 = textureGrad(texture2, _236, _238, _240);
                        break;
                    }
                    if (_330 == 3)
                    {
                        _380 = textureGrad(texture3, _236, _238, _240);
                        break;
                    }
                    _380 = textureGrad(texture4, _236, _238, _240);
                    break;
                } while(false);
                _381 = _380;
            }
            else
            {
                _381 = vec4(0.0);
            }
            vec4 _421;
            if (_269 > 0.0)
            {
                vec4 _420;
                do
                {
                    if (_330 == 0)
                    {
                        _420 = textureGrad(texture0, _252, _259, _266);
                        break;
                    }
                    if (_330 == 1)
                    {
                        _420 = textureGrad(texture1, _252, _259, _266);
                        break;
                    }
                    if (_330 == 2)
                    {
                        _420 = textureGrad(texture2, _252, _259, _266);
                        break;
                    }
                    if (_330 == 3)
                    {
                        _420 = textureGrad(texture3, _252, _259, _266);
                        break;
                    }
                    _420 = textureGrad(texture4, _252, _259, _266);
                    break;
                } while(false);
                _421 = _420;
            }
            else
            {
                _421 = vec4(0.0);
            }
            _222[_330] = mix(_381, _421, vec4(_269));
            vec4 _458;
            do
            {
                if (_330 == 0)
                {
                    _458 = textureGrad(texture0, _279, _289, _299);
                    break;
                }
                if (_330 == 1)
                {
                    _458 = textureGrad(texture1, _279, _289, _299);
                    break;
                }
                if (_330 == 2)
                {
                    _458 = textureGrad(texture2, _279, _289, _299);
                    break;
                }
                if (_330 == 3)
                {
                    _458 = textureGrad(texture3, _279, _289, _299);
                    break;
                }
                _458 = textureGrad(texture4, _279, _289, _299);
                break;
            } while(false);
            _222[_330].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _458.z));
            vec2 _469 = ((_381.xy * 2.0) - vec2(1.0)) * (_268 * 2.0);
            vec2 _474 = ((_421.xy * 2.0) - vec2(1.0)) * (_269 * 2.0);
            vec3 _487;
            if (_245)
            {
                _487 = vec3(0.0, _474.yx);
            }
            else
            {
                _487 = vec3(_474, 0.0);
            }
            _223[_330] = vec3(_469.x, 0.0, _469.y) + _487;
            _328 = max(_327, _222[_330].w + (_221[_330] * 1.60000002384185791015625));
        }
        else
        {
            _328 = _327;
        }
    }
    vec2 _496;
    vec3 _499;
    vec3 _501;
    float _503;
    _496 = vec2(0.0);
    _499 = vec3(0.0);
    _501 = vec3(0.0);
    _503 = 0.0;
    vec2 _497;
    vec3 _500;
    vec3 _502;
    float _504;
    for (int _505 = 0; _505 < 5; _496 = _497, _499 = _500, _501 = _502, _503 = _504, _505++)
    {
        float _524;
        if (_221[_505] > 0.0040000001899898052215576171875)
        {
            _524 = max(((_222[_505].w + (_221[_505] * 1.60000002384185791015625)) - _327) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _524 = 0.0;
        }
        _500 = _499 + (paintLayers[_505].xyz * ((_222[_505].z * 2.0) * _524));
        _502 = _501 + (_223[_505] * _524);
        _497 = _496 + (vec2(paintLayers[_505].w, _222[_505].w) * _524);
        _504 = _503 + _524;
    }
    float _542 = max(_503, 9.9999997473787516355514526367188e-05);
    float _545 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _546 = vec3(_542);
    float _548 = 1.0 - _545;
    vec3 _551 = normalize(_230 - ((_501 / _546) * _548));
    float _560 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _496.y / _542)), 1.0, _545);
    float _569;
    if (_221[0] > 0.0040000001899898052215576171875)
    {
        _569 = 0.5 + _222[0].z;
    }
    else
    {
        _569 = 1.0;
    }
    vec3 _571;
    _571 = vec3(0.0);
    for (int _574 = 0; _574 < 5; )
    {
        _571 += (max((pow(max(paintLayers[_574].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _221[_574]);
        _574++;
        continue;
    }
    vec3 _599 = clamp((pass_TEXCOORD2.xyz - (_571 * _548)) / vec3(max(_545, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _607 = mix(_499 / _546, (_599 * ((_599 * ((_599 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _569, vec3(_545));
    vec3 _613 = normalize(viewPos - pass_TEXCOORD0);
    float _626;
    if ((surfaceMaps & 1) != 0)
    {
        _626 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _626 = surfaceNumbers.x;
    }
    float _627 = clamp(mix(_496.x / _542, 1.0, _545), 0.07999999821186065673828125, 1.0);
    vec3 _628 = dFdx(_551);
    vec3 _629 = dFdy(_551);
    float _634 = _627 * _627;
    float _640 = sqrt(sqrt(clamp((_634 * _634) + min(0.25 * (dot(_628, _628) + dot(_629, _629)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _642 = _607 * (1.0 - _626);
    vec3 _650 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _607, vec3(_626)) * _548;
    vec3 _655 = normalize(sunDirection);
    float _656 = _640 * _640;
    float _657 = max(_656, 0.02999999932944774627685546875);
    vec3 _658 = _551 * _551;
    float _664 = _658.x;
    float _671 = _658.y;
    float _679 = _658.z;
    vec3 _682 = (((ambientCube[int(_551.x < 0.0)] * _664) + (ambientCube[(_551.y < 0.0) ? 3 : 2] * _671)) + (ambientCube[(_551.z < 0.0) ? 5 : 4] * _679)).xyz;
    float _727;
    vec3 _728;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _691 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _696 = _230 * _230;
        vec3 _721 = ((_691 * _691) * bakedRange) * clamp(_682 / max((((ambientCube[int(_241 < 0.0)] * _696.x) + (ambientCube[(_267 < 0.0) ? 3 : 2] * _696.y)) + (ambientCube[(_243 < 0.0) ? 5 : 4] * _696.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _727 = clamp(dot(_721, vec3(0.333000004291534423828125)) / max(dot(_682, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _728 = _721;
    }
    else
    {
        _727 = 1.0;
        _728 = _682;
    }
    vec3 _737 = -_551;
    vec3 _758 = (((ambientCube[int(_737.x < 0.0)] * _664) + (ambientCube[(_737.y < 0.0) ? 3 : 2] * _671)) + (ambientCube[(_737.z < 0.0) ? 5 : 4] * _679)).xyz;
    vec3 _765 = reflect(-_613, _551);
    vec4 _767 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _640) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _768 = _767.x;
    vec2 _778 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_768 * _768, exp2((-9.27999973297119140625) * max(dot(_551, _613), 0.001000000047497451305389404296875))) * _768) + _767.y)) + _767.zw;
    vec3 _837;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _796 = _765 * _765;
            _837 = (((ambientCube[int(_765.x < 0.0)] * _796.x) + (ambientCube[(_765.y < 0.0) ? 3 : 2] * _796.y)) + (ambientCube[(_765.z < 0.0) ? 5 : 4] * _796.z)).xyz;
            break;
        }
        float _825 = _765.y;
        _837 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_825, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _656, 0.0199999995529651641845703125 + _656, _825)));
        break;
    } while(false);
    vec3 _841 = ((((_728 * (1.0 + (surfaceMoreSky + (_545 * paintLook.z)))) + (_758 * (_545 * paintLook.w))) * _642) + ((_837 * _727) * ((_650 * _778.x) + vec3(_778.y * clamp(50.0 * _650.y, 0.0, 1.0))))) * _560;
    vec3 _851;
    if (surfaceGlow.w > 0.0)
    {
        _851 = _841 + (((_758 * surfaceGlow.w) * _642) * _560);
    }
    else
    {
        _851 = _841;
    }
    vec3 _1179;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1097;
        do
        {
            vec3 _866 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _867 = dFdx(_866);
            vec3 _868 = dFdy(_866);
            if (shadowsEnabled == 0)
            {
                _1097 = 0.0;
                break;
            }
            float _874 = dot(_230, _655);
            if (_874 <= 0.0)
            {
                _1097 = 1.0;
                break;
            }
            float _878 = _866.z;
            if (_878 > 1.0)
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
            float _988 = _878 - ((shadowTexelDepth / shadowAreas[_906].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_874 * _874, 1.0)) / _874, ((length(vec2((_940 * _934) - (_936 * _942), (_933 * _942) - (_940 * _937))) / max(abs((_933 * _934) - (_936 * _937)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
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
        float _1099 = dot(_551, _655);
        vec3 _1102 = normalize(_655 + _613);
        vec3 _1103 = cross(_551, _1102);
        float _1105 = clamp(dot(_655, _1102), 0.0, 1.0);
        float _1108 = clamp(dot(_551, _1102), 0.0, 1.0) * _657;
        float _1112 = _657 / (dot(_1103, _1103) + (_1108 * _1108));
        float _1175;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1175 = 1.0;
                break;
            }
            vec2 _1152 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1154 = abs(_1152 - vec2(0.5));
            _1175 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1152, 0.0).x, clamp((0.5 - max(_1154.x, _1154.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1179 = _851 + ((((sunColor * clamp(_1099, 0.0, 1.0)) * (_642 + (_650 * min((_1112 * _1112) / (max(_1105 * _1105, 0.100000001490116119384765625) * ((_657 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _642) * (surfaceGlow.w * clamp(-_1099, 0.0, 1.0)))) * ((1.0 - _1097) * _1175));
    }
    else
    {
        _1179 = _851;
    }
    vec3 _1181;
    _1181 = _1179;
    vec3 _1182;
    int _1184 = 0;
    for (;;)
    {
        bool _1194;
        if (_1184 < 32)
        {
            _1194 = _1184 < lightCount;
        }
        else
        {
            _1194 = false;
        }
        if (_1194)
        {
            vec3 _1199 = lightPlace[_1184].xyz - pass_TEXCOORD0;
            float _1200 = dot(_1199, _1199);
            float _1203 = lightPlace[_1184].w * lightPlace[_1184].w;
            if (_1200 < _1203)
            {
                int _1215 = int(lightColor[_1184].w) & 3;
                vec3 _1228;
                if (_1215 >= 2)
                {
                    _1228 = _1199 + (lightSide[_1184].xyz * clamp((-dot(_1199, lightSide[_1184].xyz)) / max(dot(lightSide[_1184].xyz, lightSide[_1184].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1228 = _1199;
                }
                float _1229 = dot(_1228, _1228);
                vec3 _1232 = _1228 * inversesqrt(max(_1229, 9.9999999747524270787835121154785e-07));
                float _1233 = _1200 / _1203;
                float _1236 = clamp(1.0 - (_1233 * _1233), 0.0, 1.0);
                float _1242 = (_1236 * _1236) / max(_1229, max(lightAim[_1184].w * lightAim[_1184].w, 0.00999999977648258209228515625));
                float _1266;
                if (_1215 == 1)
                {
                    float _1254 = clamp((dot(-_1232, lightAim[_1184].xyz) - lightSide[_1184].x) * lightSide[_1184].y, 0.0, 1.0);
                    _1266 = _1242 * (_1254 * _1254);
                }
                else
                {
                    float _1265;
                    if (_1215 == 2)
                    {
                        _1265 = _1242 * clamp(-dot(_1232, lightAim[_1184].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1265 = _1242;
                    }
                    _1266 = _1265;
                }
                bvec3 _1275 = bvec3((int(lightColor[_1184].w) & 64) != 0);
                vec3 _1280 = normalize(_1232 + _613);
                vec3 _1281 = cross(_551, _1280);
                float _1283 = clamp(dot(_1232, _1280), 0.0, 1.0);
                float _1286 = clamp(dot(_551, _1280), 0.0, 1.0) * _657;
                float _1290 = _657 / (dot(_1281, _1281) + (_1286 * _1286));
                _1182 = _1181 + ((min(lightColor[_1184].xyz * _1266, vec3(1000.0)) * clamp(dot(_551, _1232), 0.0, 1.0)) * (vec3(_1275.x ? vec3(0.0).x : _642.x, _1275.y ? vec3(0.0).y : _642.y, _1275.z ? vec3(0.0).z : _642.z) + (_650 * min((_1290 * _1290) / (max(_1283 * _1283, 0.100000001490116119384765625) * ((_657 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1182 = _1181;
            }
            _1181 = _1182;
            _1184++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1322;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1315 = texture(texture5, pass_TEXCOORD1).xyz;
        _1322 = surfaceGlow.xyz * (_1315 * ((_1315 * ((_1315 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1322 = surfaceGlow.xyz;
    }
    vec3 _1326 = (_1181 + _1322) * exposure;
    vec3 _1399;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1399 = _1326;
            break;
        }
        vec3 _1334 = pass_TEXCOORD0 - viewPos;
        float _1336 = max(length(_1334), 0.001000000047497451305389404296875);
        float _1338 = dot(_1334, sunDirection) / _1336;
        float _1341 = airAhead * airAhead;
        float _1347 = inversesqrt(max((1.0 + _1341) - ((2.0 * airAhead) * _1338), 9.9999997473787516355514526367188e-05));
        float _1376 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1379 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1380 = _1379 - _1376;
        float _1394;
        if (abs(_1380) > 0.001000000047497451305389404296875)
        {
            _1394 = (exp(-_1376) - exp(-_1379)) / _1380;
        }
        else
        {
            _1394 = exp(-_1376);
        }
        _1399 = mix(((airEven * (1.0 + (_1338 * _1338))) + (airForward * ((((1.0 - _1341) * _1347) * _1347) * _1347))) + airAround, _1326, exp((-airHides) * (_1336 * _1394)));
        break;
    } while(false);
    vec3 _1437;
    if (isUnbounded != 0)
    {
        _1437 = _1399;
    }
    else
    {
        vec3 _1436;
        do
        {
            float _1412 = max(_1399.x, max(_1399.y, _1399.z));
            if (_1412 < 0.7599999904632568359375)
            {
                _1436 = _1399;
                break;
            }
            float _1418 = 1.0 - (0.0576000027358531951904296875 / (_1412 + (-0.519999980926513671875)));
            _1436 = mix(mix(vec3(_1418), (_1399 * _1418) / vec3(_1412), vec3(1.0 / ((0.1500000059604644775390625 * (_1412 - _1418)) + 1.0))), mix(_1399, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1399, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1399)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1437 = _1436;
    }
    vec3 _1509;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1509 = _1437;
            break;
        }
        vec3 _1445 = pass_TEXCOORD0 - viewPos;
        float _1450 = sqrt(dot(_1445, _1445) * dot(sunDirection.xz, sunDirection.xz));
        float _1459;
        if (_1450 > 9.9999997473787516355514526367188e-05)
        {
            _1459 = clamp(dot(_1445.xz, sunDirection.xz) / _1450, 0.0, 1.0);
        }
        else
        {
            _1459 = 0.0;
        }
        float _1486 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1489 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1490 = _1489 - _1486;
        float _1504;
        if (abs(_1490) > 0.001000000047497451305389404296875)
        {
            _1504 = (exp(-_1486) - exp(-_1489)) / _1490;
        }
        else
        {
            _1504 = exp(-_1486);
        }
        _1509 = mix(mix(fogColor, fogSunColor, vec3(_1459)) + (fogGlow * pow(clamp(dot(normalize(_1445), sunDirection), 0.0, 1.0), 12.0)), _1437, vec3(exp(((-fogThickness) * length(_1445)) * _1504)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1509, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
