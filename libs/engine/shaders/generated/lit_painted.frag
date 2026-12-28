// Made from lit_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. b813aee0f7d0ceb7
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
uniform sampler2D nookMap;
uniform sampler2D bakedMap;
uniform sampler2D reflectionMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2DShadow lightShadowMap;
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
    vec3 _308 = normalize(pass_TEXCOORD3);
    vec3 _309 = dFdx(pass_TEXCOORD0);
    vec3 _310 = dFdy(pass_TEXCOORD0);
    vec2 _314 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _316 = _309.xz * paintLook.x;
    vec2 _318 = _310.xz * paintLook.x;
    float _319 = _308.x;
    float _321 = _308.z;
    bool _323 = abs(_319) > abs(_321);
    vec2 _329;
    if (_323)
    {
        _329 = pass_TEXCOORD0.zy;
    }
    else
    {
        _329 = pass_TEXCOORD0.xy;
    }
    vec2 _330 = _329 * paintLook.x;
    vec2 _336;
    if (_323)
    {
        _336 = _309.zy;
    }
    else
    {
        _336 = _309.xy;
    }
    vec2 _337 = _336 * paintLook.x;
    vec2 _343;
    if (_323)
    {
        _343 = _310.zy;
    }
    else
    {
        _343 = _310.xy;
    }
    vec2 _344 = _343 * paintLook.x;
    float _345 = _308.y;
    float _346 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _345);
    float _347 = 1.0 - _346;
    float _348 = _314.x;
    float _350 = _314.y;
    vec2 _357 = vec2((_348 * 0.800000011920928955078125) - (_350 * 0.60000002384185791015625), (_348 * 0.60000002384185791015625) + (_350 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _358 = _316.x;
    float _360 = _316.y;
    vec2 _367 = vec2((_358 * 0.800000011920928955078125) - (_360 * 0.60000002384185791015625), (_358 * 0.60000002384185791015625) + (_360 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _368 = _318.x;
    float _370 = _318.y;
    vec2 _377 = vec2((_368 * 0.800000011920928955078125) - (_370 * 0.60000002384185791015625), (_368 * 0.60000002384185791015625) + (_370 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _298[5];
    _298[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _298[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _298[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _298[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _298[0] = clamp((((1.0 - _298[1]) - _298[2]) - _298[3]) - _298[4], 0.0, 1.0);
    float _405;
    _405 = 0.0;
    vec4 _299[5];
    vec3 _300[5];
    float _406;
    for (int _408 = 0; _408 < 5; _405 = _406, _408++)
    {
        _299[_408] = vec4(0.0);
        _300[_408] = vec3(0.0);
        if (_298[_408] > 0.0040000001899898052215576171875)
        {
            vec4 _459;
            if (_347 < 1.0)
            {
                vec4 _458;
                do
                {
                    if (_408 == 0)
                    {
                        _458 = textureGrad(texture0, _314, _316, _318);
                        break;
                    }
                    if (_408 == 1)
                    {
                        _458 = textureGrad(texture1, _314, _316, _318);
                        break;
                    }
                    if (_408 == 2)
                    {
                        _458 = textureGrad(texture2, _314, _316, _318);
                        break;
                    }
                    if (_408 == 3)
                    {
                        _458 = textureGrad(texture3, _314, _316, _318);
                        break;
                    }
                    _458 = textureGrad(texture4, _314, _316, _318);
                    break;
                } while(false);
                _459 = _458;
            }
            else
            {
                _459 = vec4(0.0);
            }
            vec4 _499;
            if (_347 > 0.0)
            {
                vec4 _498;
                do
                {
                    if (_408 == 0)
                    {
                        _498 = textureGrad(texture0, _330, _337, _344);
                        break;
                    }
                    if (_408 == 1)
                    {
                        _498 = textureGrad(texture1, _330, _337, _344);
                        break;
                    }
                    if (_408 == 2)
                    {
                        _498 = textureGrad(texture2, _330, _337, _344);
                        break;
                    }
                    if (_408 == 3)
                    {
                        _498 = textureGrad(texture3, _330, _337, _344);
                        break;
                    }
                    _498 = textureGrad(texture4, _330, _337, _344);
                    break;
                } while(false);
                _499 = _498;
            }
            else
            {
                _499 = vec4(0.0);
            }
            _299[_408] = mix(_459, _499, vec4(_347));
            vec4 _536;
            do
            {
                if (_408 == 0)
                {
                    _536 = textureGrad(texture0, _357, _367, _377);
                    break;
                }
                if (_408 == 1)
                {
                    _536 = textureGrad(texture1, _357, _367, _377);
                    break;
                }
                if (_408 == 2)
                {
                    _536 = textureGrad(texture2, _357, _367, _377);
                    break;
                }
                if (_408 == 3)
                {
                    _536 = textureGrad(texture3, _357, _367, _377);
                    break;
                }
                _536 = textureGrad(texture4, _357, _367, _377);
                break;
            } while(false);
            _299[_408].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _536.z));
            vec2 _547 = ((_459.xy * 2.0) - vec2(1.0)) * (_346 * 2.0);
            vec2 _552 = ((_499.xy * 2.0) - vec2(1.0)) * (_347 * 2.0);
            vec3 _565;
            if (_323)
            {
                _565 = vec3(0.0, _552.yx);
            }
            else
            {
                _565 = vec3(_552, 0.0);
            }
            _300[_408] = vec3(_547.x, 0.0, _547.y) + _565;
            _406 = max(_405, _299[_408].w + (_298[_408] * 1.60000002384185791015625));
        }
        else
        {
            _406 = _405;
        }
    }
    vec2 _574;
    vec3 _577;
    vec3 _579;
    float _581;
    _574 = vec2(0.0);
    _577 = vec3(0.0);
    _579 = vec3(0.0);
    _581 = 0.0;
    vec2 _575;
    vec3 _578;
    vec3 _580;
    float _582;
    for (int _583 = 0; _583 < 5; _574 = _575, _577 = _578, _579 = _580, _581 = _582, _583++)
    {
        float _602;
        if (_298[_583] > 0.0040000001899898052215576171875)
        {
            _602 = max(((_299[_583].w + (_298[_583] * 1.60000002384185791015625)) - _405) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _602 = 0.0;
        }
        _578 = _577 + (paintLayers[_583].xyz * ((_299[_583].z * 2.0) * _602));
        _580 = _579 + (_300[_583] * _602);
        _575 = _574 + (vec2(paintLayers[_583].w, _299[_583].w) * _602);
        _582 = _581 + _602;
    }
    float _620 = max(_581, 9.9999997473787516355514526367188e-05);
    float _623 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _624 = vec3(_620);
    float _626 = 1.0 - _623;
    vec3 _629 = normalize(_308 - ((_579 / _624) * _626));
    float _647;
    if (_298[0] > 0.0040000001899898052215576171875)
    {
        _647 = 0.5 + _299[0].z;
    }
    else
    {
        _647 = 1.0;
    }
    vec3 _649;
    _649 = vec3(0.0);
    for (int _652 = 0; _652 < 5; )
    {
        _649 += (max((pow(max(paintLayers[_652].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _298[_652]);
        _652++;
        continue;
    }
    vec3 _677 = clamp((pass_TEXCOORD2.xyz - (_649 * _626)) / vec3(max(_623, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _685 = mix(_577 / _624, (_677 * ((_677 * ((_677 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _647, vec3(_623));
    vec3 _691 = normalize(viewPos - pass_TEXCOORD0);
    float _704;
    if ((surfaceMaps & 1) != 0)
    {
        _704 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _704 = surfaceNumbers.x;
    }
    float _705 = clamp(mix(_574.x / _620, 1.0, _623), 0.07999999821186065673828125, 1.0);
    vec3 _706 = dFdx(_629);
    vec3 _707 = dFdy(_629);
    float _712 = _705 * _705;
    float _718 = sqrt(sqrt(clamp((_712 * _712) + min(0.25 * (dot(_706, _706) + dot(_707, _707)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _720 = _685 * (1.0 - _704);
    vec3 _728 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _685, vec3(_704)) * _626;
    float _730 = max(dot(_629, _691), 0.001000000047497451305389404296875);
    vec3 _731 = pass_TEXCOORD0 - viewPos;
    float _734 = dot(_731, viewForward);
    float _792;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _792 = 1.0;
            break;
        }
        vec2 _749 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _750 = floor(_749);
        vec2 _751 = _749 - _750;
        float _753;
        float _756;
        _753 = 0.0;
        _756 = 0.0;
        for (int _758 = 0; _758 < 4; )
        {
            vec2 _766 = vec2(float(_758 - 2 * (_758 / 2)), float(_758 / 2));
            vec4 _775 = textureLod(nookMap, ((_750 + _766) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _777 = mix(vec2(1.0) - _751, _751, _766);
            float _788 = ((_777.x * _777.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_775.y - _734) / max(_734, 0.100000001490116119384765625)));
            _753 += _788;
            _756 += (_775.x * _788);
            _758++;
            continue;
        }
        _792 = _756 / _753;
        break;
    } while(false);
    bool _794 = (surfaceMaps & 32) != 0;
    float _799;
    if (_794)
    {
        _799 = mix(1.0, _792, 0.5);
    }
    else
    {
        _799 = _792;
    }
    float _800 = min(mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _574.y / _620)), 1.0, _623), _799);
    vec3 _801 = _629 * _629;
    float _802 = _629.x;
    bool _803 = _802 < 0.0;
    float _807 = _801.x;
    float _809 = _629.y;
    bool _810 = _809 < 0.0;
    float _814 = _801.y;
    float _817 = _629.z;
    bool _818 = _817 < 0.0;
    float _822 = _801.z;
    vec3 _825 = (((ambientCube[int(_803)] * _807) + (ambientCube[_810 ? 3 : 2] * _814)) + (ambientCube[_818 ? 5 : 4] * _822)).xyz;
    vec3 _863;
    if (_794)
    {
        vec3 _832 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _833 = _308 * _308;
        _863 = ((_832 * _832) * bakedRange) * clamp(_825 / max((((ambientCube[int(_319 < 0.0)] * _833.x) + (ambientCube[(_345 < 0.0) ? 3 : 2] * _833.y)) + (ambientCube[(_321 < 0.0) ? 5 : 4] * _833.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _863 = _825;
    }
    vec3 _872 = -_629;
    vec3 _893 = (((ambientCube[int(_872.x < 0.0)] * _807) + (ambientCube[(_872.y < 0.0) ? 3 : 2] * _814)) + (ambientCube[(_872.z < 0.0) ? 5 : 4] * _822)).xyz;
    vec3 _898 = (_863 * (1.0 + (surfaceMoreSky + (_623 * paintLook.z)))) + (_893 * (_623 * paintLook.w));
    bool _901 = capsuleCount > 0;
    float _1030;
    if (_901)
    {
        float _905;
        _905 = 0.0;
        float _906;
        int _908 = 0;
        for (;;)
        {
            bool _916;
            if (_908 < 16)
            {
                _916 = _908 < capsuleCount;
            }
            else
            {
                _916 = false;
            }
            if (_916)
            {
                vec3 _921 = capsuleBodies[_908].xyz - pass_TEXCOORD0;
                if (dot(_921, _921) > (capsuleBodies[_908].w * capsuleBodies[_908].w))
                {
                    _906 = _905;
                    int _909 = _908 + 1;
                    _905 = _906;
                    _908 = _909;
                    continue;
                }
                int _931 = int(capsuleParts[_908].x);
                int _934 = int(capsuleParts[_908].y);
                float _936;
                _936 = _905;
                float _937;
                int _939 = _931;
                for (;;)
                {
                    bool _948;
                    if (_939 < (_931 + _934))
                    {
                        _948 = _939 < 96;
                    }
                    else
                    {
                        _948 = false;
                    }
                    if (_948)
                    {
                        vec3 _958 = ((capsuleFrom[_939].xyz + capsuleTo[_939].xyz) * 0.5) - pass_TEXCOORD0;
                        if (dot(_958, _958) < (capsuleTo[_939].w * capsuleTo[_939].w))
                        {
                            vec3 _967 = capsuleFrom[_939].xyz - pass_TEXCOORD0;
                            vec3 _968 = capsuleTo[_939].xyz - pass_TEXCOORD0;
                            vec3 _969 = _968 - _967;
                            float _971 = max(dot(_969, _969), 9.9999999392252902907785028219223e-09);
                            float _974 = (-dot(_967, _969)) / _971;
                            vec3 _977 = _967 + (_969 * clamp(_974, 0.0, 1.0));
                            float _979 = max(length(_977), capsuleFrom[_939].w);
                            float _984 = inversesqrt(_971);
                            vec3 _985 = _969 * _984;
                            float _987 = max(length(_967), capsuleFrom[_939].w);
                            float _989 = max(length(_968), capsuleFrom[_939].w);
                            float _1015 = capsuleTo[_939].w - ((0.5 * _971) * _984);
                            _937 = _936 + ((clamp((((dot(_629, _967) / _987) + (dot(_629, _968) / _989)) + ((2.0 * dot(_629, _977)) / _979)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _979) * _979) / max(_1015 * _1015, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_939].w * capsuleFrom[_939].w) / (_979 * _979)) + (((0.6366198062896728515625 * capsuleFrom[_939].w) / max(length(_967 + (_969 * _974)), capsuleFrom[_939].w)) * abs((dot(_968, _985) / _989) - (dot(_967, _985) / _987)))));
                        }
                        else
                        {
                            _937 = _936;
                        }
                        _936 = _937;
                        _939++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                _906 = _936;
                int _909 = _908 + 1;
                _905 = _906;
                _908 = _909;
                continue;
            }
            else
            {
                break;
            }
        }
        _1030 = _800 * exp(-_905);
    }
    else
    {
        _1030 = _800;
    }
    vec3 _1032 = reflect(-_691, _629);
    float _1036 = clamp((_718 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _1038 = min(floor(_1036), 4.0);
    vec4 _1040;
    _1040 = vec4(0.0);
    vec4 _1041;
    int _1043 = 0;
    for (;;)
    {
        bool _1053;
        if (_1043 < 4)
        {
            _1053 = _1043 < roomCount;
        }
        else
        {
            _1053 = false;
        }
        if (_1053)
        {
            vec3 _1062 = roomHigh[_1043].xyz - pass_TEXCOORD0;
            vec3 _1063 = min(pass_TEXCOORD0 - roomLow[_1043].xyz, _1062);
            float _1069 = min(_1063.x, min(_1063.y, _1063.z)) + 0.0500000007450580596923828125;
            float _1074 = clamp(_1069 * 2.857142925262451171875, 0.0, 1.0) + ((_1069 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_1074 <= 0.0)
            {
                _1041 = _1040;
                int _1044 = _1043 + 1;
                _1040 = _1041;
                _1043 = _1044;
                continue;
            }
            float _1078 = _1032.x;
            float _1085;
            if (_1078 < 0.0)
            {
                _1085 = min(_1078, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1085 = max(_1078, 9.9999997473787516355514526367188e-06);
            }
            float _1086 = _1032.y;
            float _1093;
            if (_1086 < 0.0)
            {
                _1093 = min(_1086, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1093 = max(_1086, 9.9999997473787516355514526367188e-06);
            }
            float _1094 = _1032.z;
            float _1101;
            if (_1094 < 0.0)
            {
                _1101 = min(_1094, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1101 = max(_1094, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1102 = vec3(_1085, _1093, _1101);
            vec3 _1106 = max((roomLow[_1043].xyz - pass_TEXCOORD0) / _1102, _1062 / _1102);
            vec3 _1119 = normalize((pass_TEXCOORD0 + (_1102 * max(min(_1106.x, min(_1106.y, _1106.z)), 0.0))) - roomPlace[_1043].xyz);
            float _1121 = exp2(-_1038);
            vec2 _1124 = vec2(2.0, reflectionRows);
            float _1127 = reflectionSize * _1121;
            vec3 _1137 = _1119 / vec3((abs(_1119.x) + abs(_1119.y)) + abs(_1119.z));
            vec2 _1144 = vec2((_1137.x < 0.0) ? (-1.0) : 1.0, (_1137.z < 0.0) ? (-1.0) : 1.0);
            bool _1146 = _1137.y >= 0.0;
            vec2 _1155;
            if (_1146)
            {
                _1155 = _1137.xz;
            }
            else
            {
                _1155 = (vec2(1.0) - abs(_1137.zx)) * _1144;
            }
            float _1165 = float(_1043);
            float _1176 = exp2((-1.0) - _1038);
            float _1177 = reflectionSize * _1176;
            vec2 _1186;
            if (_1146)
            {
                _1186 = _1137.xz;
            }
            else
            {
                _1186 = (vec2(1.0) - abs(_1137.zx)) * _1144;
            }
            vec3 _1207 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1121), _1165) + ((((((_1155 * 0.5) + vec2(0.5)) * (_1127 - 2.0)) + vec2(1.0)) / vec2(_1127)) * _1121)) / _1124, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1176), _1165) + ((((((_1186 * 0.5) + vec2(0.5)) * (_1177 - 2.0)) + vec2(1.0)) / vec2(_1177)) * _1176)) / _1124, 0.0).xyz, vec3(_1036 - _1038));
            _1041 = _1040 + (vec4(_1207, 1.0) * _1074);
            int _1044 = _1043 + 1;
            _1040 = _1041;
            _1043 = _1044;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1228;
    if (_1040.w > 0.0)
    {
        _1228 = vec4(_1040.xyz / vec3(_1040.w), clamp(_1040.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1228 = vec4(0.0);
    }
    vec4 _1230;
    _1230 = vec4(0.0);
    vec4 _1231;
    int _1233 = 0;
    for (;;)
    {
        bool _1243;
        if (_1233 < 4)
        {
            _1243 = _1233 < roomCount;
        }
        else
        {
            _1243 = false;
        }
        if (_1243)
        {
            vec3 _1252 = roomHigh[_1233].xyz - pass_TEXCOORD0;
            vec3 _1253 = min(pass_TEXCOORD0 - roomLow[_1233].xyz, _1252);
            float _1259 = min(_1253.x, min(_1253.y, _1253.z)) + 0.0500000007450580596923828125;
            float _1264 = clamp(_1259 * 2.857142925262451171875, 0.0, 1.0) + ((_1259 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_1264 <= 0.0)
            {
                _1231 = _1230;
                int _1234 = _1233 + 1;
                _1230 = _1231;
                _1233 = _1234;
                continue;
            }
            float _1273;
            if (_803)
            {
                _1273 = min(_802, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1273 = max(_802, 9.9999997473787516355514526367188e-06);
            }
            float _1279;
            if (_810)
            {
                _1279 = min(_809, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1279 = max(_809, 9.9999997473787516355514526367188e-06);
            }
            float _1285;
            if (_818)
            {
                _1285 = min(_817, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1285 = max(_817, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1286 = vec3(_1273, _1279, _1285);
            vec3 _1290 = max((roomLow[_1233].xyz - pass_TEXCOORD0) / _1286, _1252 / _1286);
            vec3 _1303 = normalize((pass_TEXCOORD0 + (_1286 * max(min(_1290.x, min(_1290.y, _1290.z)), 0.0))) - roomPlace[_1233].xyz);
            float _1309 = reflectionSize * 0.03125;
            vec3 _1319 = _1303 / vec3((abs(_1303.x) + abs(_1303.y)) + abs(_1303.z));
            vec2 _1337;
            if (_1319.y >= 0.0)
            {
                _1337 = _1319.xz;
            }
            else
            {
                _1337 = (vec2(1.0) - abs(_1319.zx)) * vec2((_1319.x < 0.0) ? (-1.0) : 1.0, (_1319.z < 0.0) ? (-1.0) : 1.0);
            }
            _1231 = _1230 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_1233)) + ((((((_1337 * 0.5) + vec2(0.5)) * (_1309 - 2.0)) + vec2(1.0)) / vec2(_1309)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _1264);
            int _1234 = _1233 + 1;
            _1230 = _1231;
            _1233 = _1234;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1374;
    if (_1230.w > 0.0)
    {
        _1374 = vec4(_1230.xyz / vec3(_1230.w), clamp(_1230.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1374 = vec4(0.0);
    }
    bool _1377 = skyRow >= 0;
    bool _1383;
    if (_1377)
    {
        _1383 = bakedRange <= 0.0;
    }
    else
    {
        _1383 = false;
    }
    vec3 _1456;
    if (_1383)
    {
        float _1413 = reflectionSize * 0.03125;
        vec3 _1420 = _629 / vec3((abs(_802) + abs(_809)) + abs(_817));
        vec2 _1438;
        if (_1420.y >= 0.0)
        {
            _1438 = _1420.xz;
        }
        else
        {
            _1438 = (vec2(1.0) - abs(_1420.zx)) * vec2((_1420.x < 0.0) ? (-1.0) : 1.0, (_1420.z < 0.0) ? (-1.0) : 1.0);
        }
        _1456 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_1438 * 0.5) + vec2(0.5)) * (_1413 - 2.0)) + vec2(1.0)) / vec2(_1413)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _1407;
        do
        {
            if (bakedRange > 0.0)
            {
                _1407 = _825;
                break;
            }
            _1407 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_809, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _809)));
            break;
        } while(false);
        _1456 = _1407;
    }
    float _1465 = clamp(dot(_898, vec3(0.333000004291534423828125)) / max(dot(mix(_1456, _1374.xyz, vec3(_1374.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _1467 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _718) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1468 = _1467.x;
    vec2 _1478 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1468 * _1468, exp2((-9.27999973297119140625) * _730)) * _1468) + _1467.y)) + _1467.zw;
    float _1484 = clamp(50.0 * _728.y, 0.0, 1.0);
    bool _1493;
    if (_1377)
    {
        _1493 = bakedRange <= 0.0;
    }
    else
    {
        _1493 = false;
    }
    vec3 _1635;
    if (_1493)
    {
        float _1548 = exp2(-_1038);
        vec2 _1551 = vec2(2.0, reflectionRows);
        float _1554 = reflectionSize * _1548;
        vec3 _1564 = _1032 / vec3((abs(_1032.x) + abs(_1032.y)) + abs(_1032.z));
        vec2 _1571 = vec2((_1564.x < 0.0) ? (-1.0) : 1.0, (_1564.z < 0.0) ? (-1.0) : 1.0);
        bool _1573 = _1564.y >= 0.0;
        vec2 _1582;
        if (_1573)
        {
            _1582 = _1564.xz;
        }
        else
        {
            _1582 = (vec2(1.0) - abs(_1564.zx)) * _1571;
        }
        float _1592 = float(skyRow);
        float _1603 = exp2((-1.0) - _1038);
        float _1604 = reflectionSize * _1603;
        vec2 _1613;
        if (_1573)
        {
            _1613 = _1564.xz;
        }
        else
        {
            _1613 = (vec2(1.0) - abs(_1564.zx)) * _1571;
        }
        _1635 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1548), _1592) + ((((((_1582 * 0.5) + vec2(0.5)) * (_1554 - 2.0)) + vec2(1.0)) / vec2(_1554)) * _1548)) / _1551, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1603), _1592) + ((((((_1613 * 0.5) + vec2(0.5)) * (_1604 - 2.0)) + vec2(1.0)) / vec2(_1604)) * _1603)) / _1551, 0.0).xyz, vec3(_1036 - _1038));
    }
    else
    {
        vec3 _1546;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1504 = _1032 * _1032;
                _1546 = (((ambientCube[int(_1032.x < 0.0)] * _1504.x) + (ambientCube[(_1032.y < 0.0) ? 3 : 2] * _1504.y)) + (ambientCube[(_1032.z < 0.0) ? 5 : 4] * _1504.z)).xyz;
                break;
            }
            float _1533 = _1032.y;
            float _1538 = _718 * _718;
            _1546 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1533, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1538, 0.0199999995529651641845703125 + _1538, _1533)));
            break;
        } while(false);
        _1635 = _1546;
    }
    vec3 _1657 = ((_898 * _720) * _1030) + ((mix(_1635 * _1465, _1228.xyz * mix(1.0, _1465, clamp(_718 * 2.0, 0.0, 1.0)), vec3(_1228.w)) * ((_728 * _1478.x) + vec3(_1478.y * _1484))) * clamp((pow(_730 + _1030, exp2(((-16.0) * _718) - 1.0)) - 1.0) + _1030, 0.0, 1.0));
    vec3 _1667;
    if (surfaceGlow.w > 0.0)
    {
        _1667 = _1657 + (((_893 * surfaceGlow.w) * _720) * _1030);
    }
    else
    {
        _1667 = _1657;
    }
    vec3 _1670 = normalize(sunDirection);
    vec3 _2642;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1685;
        int _1689;
        float _2336;
        do
        {
            _1685 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1686 = dFdx(_1685);
            vec3 _1687 = dFdy(_1685);
            _1689 = shadowsEnabled;
            if (_1689 == 0)
            {
                _2336 = 0.0;
                break;
            }
            float _1693 = dot(_308, _1670);
            if (_1693 <= 0.0)
            {
                _2336 = 1.0;
                break;
            }
            if (_1685.z > 1.0)
            {
                _2336 = 0.0;
                break;
            }
            float _1704 = 1.0 - (32.0 * shadowTexel);
            vec2 _1708 = _1685.xy - vec2(0.5);
            vec2 _1713 = abs((_1708 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1717 = max(_1713.x, _1713.y) * 2.0;
            bool _1724;
            if (_1717 >= _1704)
            {
                _1724 = shadowCount > 1;
            }
            else
            {
                _1724 = false;
            }
            float _1738;
            if (_1724)
            {
                vec2 _1733 = abs((_1708 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1738 = max(_1733.x, _1733.y) * 2.0;
            }
            else
            {
                _1738 = _1717;
            }
            bool _1746;
            if (_1738 >= _1704)
            {
                _1746 = shadowCount > 2;
            }
            else
            {
                _1746 = false;
            }
            float _1760;
            if (_1746)
            {
                vec2 _1755 = abs((_1708 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1760 = max(_1755.x, _1755.y) * 2.0;
            }
            else
            {
                _1760 = _1738;
            }
            bool _1768;
            if (_1760 >= _1704)
            {
                _1768 = shadowCount > 3;
            }
            else
            {
                _1768 = false;
            }
            float _1782;
            if (_1768)
            {
                vec2 _1777 = abs((_1708 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1782 = max(_1777.x, _1777.y) * 2.0;
            }
            else
            {
                _1782 = _1760;
            }
            int _1783 = _1768 ? 3 : (_1746 ? 2 : int(_1724));
            if (_1782 >= _1704)
            {
                _2336 = 0.0;
                break;
            }
            float _1792 = _1686.x;
            float _1793 = _1687.y;
            float _1795 = _1686.y;
            float _1796 = _1687.x;
            float _1799 = _1686.z;
            float _1801 = _1687.z;
            float _1817 = min(max(sqrt(1.0 - min(_1693 * _1693, 1.0)) / _1693, ((length(vec2((_1799 * _1793) - (_1795 * _1801), (_1792 * _1801) - (_1799 * _1796))) / max(abs((_1792 * _1793) - (_1795 * _1796)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1821 = bvec3(abs(_1670.y) > 0.9900000095367431640625);
            vec3 _1824 = normalize(cross(vec3(_1821.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1821.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1821.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _1670));
            vec2 _1832 = (vec2(dot(_308, _1824), dot(_308, cross(_1670, _1824))) * 1.5) * clamp(_1817 * 0.25, 0.0, 1.0);
            float _2189;
            if (softShadows != 0)
            {
                float _2188;
                do
                {
                    vec2 _1983 = vec2(float(_1783 - 2 * (_1783 / 2)), float(_1783 / 2));
                    vec2 _1990 = vec3(((_1708 * shadowAreas[_1783].x) + vec2(0.5)) + shadowAreas[_1783].yz, _1685.z).xy + (_1832 * shadowTexel);
                    float _1991 = _1685.z - ((shadowTexelDepth / shadowAreas[_1783].x) * (1.0 + (2.5 * _1817)));
                    vec3 _1994 = vec3(_1990, _1991);
                    float _1997 = tan(sunSize);
                    float _2004 = max(min(9.5 / max(_1997 * shadowAreas[_1783].x, 9.9999999747524270787835121154785e-07), _1991 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _2007 = ((_2004 * _1997) * shadowAreas[_1783].x) * shadowTexel;
                    float _2011 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _2015 = (((_1817 * _2007) / shadowTexel) * shadowTexelDepth) / shadowAreas[_1783].x;
                    vec2 _2019 = _1983 + _1994.xy;
                    float _2027;
                    _2027 = 1.0 - textureLod(shadowMap, vec3(_2019 * shadowSpace, _1991), 0.0);
                    for (int _2030 = 0; _2030 < 8; )
                    {
                        float _2034 = float(_2030);
                        float _2037 = (_2034 * 2.3999631404876708984375) + (_2011 * 6.283185482025146484375);
                        vec2 _2044 = vec2(cos(_2037), sin(_2037)) * sqrt((_2034 + 0.5) * 0.125);
                        float _2048 = (-_2015) * length(_2044);
                        _2027 += (1.0 - textureLod(shadowMap, vec3((_2019 + vec3(_2044 * _2007, _2048).xy) * shadowSpace, _1991 + min(_2048, 0.0)), 0.0));
                        _2030++;
                        continue;
                    }
                    bool _2066;
                    if (_2027 >= 0.00999999977648258209228515625)
                    {
                        _2066 = _2027 > 8.9899997711181640625;
                    }
                    else
                    {
                        _2066 = true;
                    }
                    if (_2066)
                    {
                        _2188 = float(_2027 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _2071 = _1686.xy;
                    vec2 _2074 = _1687.xy;
                    vec2 _2077 = abs(_2071 * shadowAreas[_1783].x) + abs(_2074 * shadowAreas[_1783].x);
                    float _2084 = min(1.0, (10.0 * shadowTexel) / max(max(_2077.x, _2077.y), 1.0000000116860974230803549289703e-07));
                    float _2086;
                    _2086 = 0.0;
                    float _2087;
                    for (int _2089 = 0; _2089 < 8; _2086 = _2087, _2089++)
                    {
                        float _2095 = float(_2089);
                        float _2096 = _2095 * 2.3999631404876708984375;
                        float _2098 = _2096 + ((1.0 - _2011) * 6.283185482025146484375);
                        float _2104 = sqrt((_2095 + 0.5) * 0.125);
                        vec2 _2107 = ((vec2(cos(_2098), sin(_2098)) * _2104) * 0.5) * _2084;
                        float _2108 = _2107.x;
                        float _2111 = _2107.y;
                        vec3 _2122 = _1994 + vec3(((_2071 * _2108) * shadowAreas[_1783].x) + ((_2074 * _2111) * shadowAreas[_1783].x), min((_2108 * _1799) + (_2111 * _1801), 0.0));
                        float _2124 = _2096 + (_2011 * 6.283185482025146484375);
                        vec2 _2131 = (((vec2(cos(_2124), sin(_2124)) * _2104) * _1997) * shadowAreas[_1783].x) * shadowTexel;
                        float _2136;
                        float _2138;
                        _2136 = 1.0;
                        _2138 = 1.0;
                        float _2133 = 0.0;
                        int _2140 = 0;
                        for (; _2140 < (4 + min(softShadows, 0)); )
                        {
                            float _2150 = ((float(_2140) + 0.5) + (0.5 * _2011)) * 0.25;
                            float _2153 = ((_2004 - 1.0) * _2150) * _2150;
                            float _2134 = 1.0 + _2153;
                            vec2 _2154 = _2131 * _2134;
                            float _2156 = ((-1.0) - _2153) * shadowTexelDepth;
                            float _2157 = _2154.x;
                            vec2 _2163 = _1983 + _2122.xy;
                            float _2137 = textureLod(shadowMap, vec3((_2163 + vec3(_2157, _2154.y, _2156).xy) * shadowSpace, _2122.z + min(_2156, 0.0)), 0.0);
                            float _2172 = (-_2133) * shadowTexelDepth;
                            _2133 = _2134;
                            _2136 = _2137;
                            _2138 *= (1.0 - clamp(_2137 - textureLod(shadowMap, vec3((_2163 + vec3(_2157, _2154.y, _2172).xy) * shadowSpace, _2122.z + min(_2172, 0.0)), 0.0), 0.0, 1.0));
                            _2140++;
                            continue;
                        }
                        _2087 = _2086 + (_2138 * _2136);
                    }
                    _2188 = _2086 * 0.125;
                    break;
                } while(false);
                _2189 = _2188;
            }
            else
            {
                vec3 _1853 = vec3(_1686.xy * shadowAreas[_1783].x, _1799);
                vec3 _1858 = vec3(_1687.xy * shadowAreas[_1783].x, _1801);
                float _1868 = shadowTexel * 0.75;
                vec2 _1871 = vec3(((_1708 * shadowAreas[_1783].x) + vec2(0.5)) + shadowAreas[_1783].yz, _1685.z).xy + (_1832 * shadowTexel);
                float _1872 = _1685.z - ((shadowTexelDepth / shadowAreas[_1783].x) * (1.0 + (2.5 * _1817)));
                vec2 _1880 = abs(_1853.xy) + abs(_1858.xy);
                float _1884 = max(max(_1880.x, _1880.y), 1.0000000116860974230803549289703e-07);
                float _1887 = min(1.0, (10.0 * shadowTexel) / _1884);
                float _1888 = 0.560000002384185791015625 * _1887;
                vec3 _1889 = _1853 * _1888;
                float _1890 = 0.189999997615814208984375 * _1887;
                vec3 _1891 = _1853 * _1890;
                vec3 _1892 = _1858 * _1888;
                vec3 _1893 = _1858 * _1890;
                float _1895 = shadowTexel * (-0.75);
                vec3 _1897 = (_1891 + _1892) + vec3(_1895, _1895, 0.0);
                vec2 _1901 = vec2(float(_1783 - 2 * (_1783 / 2)), float(_1783 / 2)) + vec3(_1871, _1872).xy;
                vec3 _1914 = (_1889 - _1893) + vec3(_1868, _1895, 0.0);
                vec3 _1928 = (_1893 - _1889) + vec3(_1895, _1868, 0.0);
                vec3 _1942 = (vec3(_1868, _1868, 0.0) - _1891) - _1892;
                float _1955 = 2.5 * shadowTexel;
                _2189 = clamp(((((((textureLod(shadowMap, vec3((_1901 + _1897.xy) * shadowSpace, _1872 + min(_1897.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1901 + _1914.xy) * shadowSpace, _1872 + min(_1914.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1901 + _1928.xy) * shadowSpace, _1872 + min(_1928.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1901 + _1942.xy) * shadowSpace, _1872 + min(_1942.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1955 / clamp(1.5 * _1884, shadowTexel * 0.3125, _1955), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _2193 = clamp(((_1782 - _1704) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _2334;
            if (_2193 > 0.0)
            {
                int _2197 = _1783 + 1;
                float _2332;
                if (_2197 < shadowCount)
                {
                    vec3 _2218 = vec3(_1686.xy * shadowAreas[_2197].x, _1799);
                    vec3 _2223 = vec3(_1687.xy * shadowAreas[_2197].x, _1801);
                    float _2233 = shadowTexel * 0.75;
                    vec2 _2236 = vec3(((_1708 * shadowAreas[_2197].x) + vec2(0.5)) + shadowAreas[_2197].yz, _1685.z).xy + (_1832 * shadowTexel);
                    float _2237 = _1685.z - ((shadowTexelDepth / shadowAreas[_2197].x) * (1.0 + (2.5 * _1817)));
                    vec2 _2245 = abs(_2218.xy) + abs(_2223.xy);
                    float _2249 = max(max(_2245.x, _2245.y), 1.0000000116860974230803549289703e-07);
                    float _2252 = min(1.0, (10.0 * shadowTexel) / _2249);
                    float _2253 = 0.560000002384185791015625 * _2252;
                    vec3 _2254 = _2218 * _2253;
                    float _2255 = 0.189999997615814208984375 * _2252;
                    vec3 _2256 = _2218 * _2255;
                    vec3 _2257 = _2223 * _2253;
                    vec3 _2258 = _2223 * _2255;
                    float _2260 = shadowTexel * (-0.75);
                    vec3 _2262 = (_2256 + _2257) + vec3(_2260, _2260, 0.0);
                    vec2 _2266 = vec2(float(_2197 - 2 * (_2197 / 2)), float(_2197 / 2)) + vec3(_2236, _2237).xy;
                    vec3 _2279 = (_2254 - _2258) + vec3(_2233, _2260, 0.0);
                    vec3 _2293 = (_2258 - _2254) + vec3(_2260, _2233, 0.0);
                    vec3 _2307 = (vec3(_2233, _2233, 0.0) - _2256) - _2257;
                    float _2320 = 2.5 * shadowTexel;
                    _2332 = clamp(((((((textureLod(shadowMap, vec3((_2266 + _2262.xy) * shadowSpace, _2237 + min(_2262.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2266 + _2279.xy) * shadowSpace, _2237 + min(_2279.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2266 + _2293.xy) * shadowSpace, _2237 + min(_2293.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2266 + _2307.xy) * shadowSpace, _2237 + min(_2307.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2320 / clamp(1.5 * _2249, shadowTexel * 0.3125, _2320), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _2332 = 1.0;
                }
                _2334 = mix(_2189, _2332, _2193);
            }
            else
            {
                _2334 = _2189;
            }
            _2336 = 1.0 - _2334;
            break;
        } while(false);
        float _2337 = 1.0 - _2336;
        float _2378;
        if (softShadows != 0)
        {
            float _2354 = (0.02999999932944774627685546875 * _734) + 0.0199999995529651641845703125;
            bool _2357 = abs(dFdx(_734)) < _2354;
            float _2362 = float(abs(dFdy(_734)) < _2354);
            float _2373 = 2.0;
            float _2374 = 1.0;
            _2378 = ((_2337 + (float(_2357) * (_2337 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_2337))))) + (_2362 * (_2337 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_2337))))) / ((_2357 ? 2.0 : 1.0) + _2362);
        }
        else
        {
            _2378 = _2337;
        }
        bool _2419;
        if (_901)
        {
            bool _2387;
            if (_1689 != 0)
            {
                _2387 = shadowCount == 0;
            }
            else
            {
                _2387 = true;
            }
            bool _2393;
            if (!_2387)
            {
                _2393 = _1685.z > 1.0;
            }
            else
            {
                _2393 = true;
            }
            bool _2418;
            if (!_2393)
            {
                int _2399 = shadowCount - 1;
                vec2 _2408 = abs(((_1685.xy - vec2(0.5)) * shadowAreas[_2399].x) + shadowAreas[_2399].yz);
                _2418 = (max(_2408.x, _2408.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
            }
            else
            {
                _2418 = true;
            }
            _2419 = _2418;
        }
        else
        {
            _2419 = false;
        }
        float _2541;
        if (_2419)
        {
            float _2425 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2427;
            _2427 = 1.0;
            float _2428;
            int _2430 = 0;
            for (;;)
            {
                bool _2438;
                if (_2430 < 16)
                {
                    _2438 = _2430 < capsuleCount;
                }
                else
                {
                    _2438 = false;
                }
                if (_2438)
                {
                    vec3 _2443 = capsuleBodies[_2430].xyz - pass_TEXCOORD0;
                    vec3 _2447 = _2443 - (_1670 * clamp(dot(_2443, _1670), 0.0, 10000.0));
                    if (dot(_2447, _2447) > (capsuleParts[_2430].z * capsuleParts[_2430].z))
                    {
                        _2428 = _2427;
                        int _2431 = _2430 + 1;
                        _2427 = _2428;
                        _2430 = _2431;
                        continue;
                    }
                    int _2457 = int(capsuleParts[_2430].x);
                    int _2460 = int(capsuleParts[_2430].y);
                    float _2462;
                    _2462 = _2427;
                    float _2463;
                    int _2465 = _2457;
                    for (;;)
                    {
                        bool _2474;
                        if (_2465 < (_2457 + _2460))
                        {
                            _2474 = _2465 < 96;
                        }
                        else
                        {
                            _2474 = false;
                        }
                        if (_2474)
                        {
                            float _2539;
                            do
                            {
                                vec3 _2482 = capsuleFrom[_2465].xyz - pass_TEXCOORD0;
                                vec3 _2486 = capsuleTo[_2465].xyz - capsuleFrom[_2465].xyz;
                                float _2488 = max(dot(_2486, _2486), 9.9999999392252902907785028219223e-09);
                                float _2489 = dot(_1670, _2486);
                                float _2491 = dot(_2486, _2482);
                                float _2493 = _2488 - (_2489 * _2489);
                                vec3 _2498 = _2482 + (_2486 * clamp((-_2491) / _2488, 0.0, 1.0));
                                if (dot(_2498, _2498) < ((2.25 * capsuleFrom[_2465].w) * capsuleFrom[_2465].w))
                                {
                                    _2539 = 1.0;
                                    break;
                                }
                                float _2514;
                                if (_2493 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2514 = clamp(((dot(_1670, _2482) * _2488) - (_2489 * _2491)) / _2493, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2514 = 0.0;
                                }
                                vec3 _2520 = _2482 + (_2486 * clamp(((_2489 * _2514) - _2491) / _2488, 0.0, 1.0));
                                float _2522 = clamp(dot(_1670, _2520), 0.0, 10000.0);
                                float _2523 = max(_2522, capsuleFrom[_2465].w);
                                float _2527 = length(_2520 - (_1670 * _2522)) / _2523;
                                float _2528 = capsuleFrom[_2465].w / _2523;
                                _2539 = 1.0 - clamp((min(_2527 + _2528, _2425) - max(_2527 - _2528, -_2425)) / (2.0 * _2425), 0.0, 1.0);
                                break;
                            } while(false);
                            _2463 = _2462 * _2539;
                            _2462 = _2463;
                            _2465++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2428 = _2462;
                    int _2431 = _2430 + 1;
                    _2427 = _2428;
                    _2430 = _2431;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2541 = _2378 * _2427;
        }
        else
        {
            _2541 = _2378;
        }
        float _2586;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2586 = 1.0;
                break;
            }
            vec2 _2563 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2565 = abs(_2563 - vec2(0.5));
            _2586 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2563, 0.0).x, clamp((0.5 - max(_2565.x, _2565.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _2588 = dot(_629, _1670);
        float _2589 = clamp(_2588, 0.0, 1.0);
        vec3 _2591 = normalize(_1670 + _691);
        float _2593 = clamp(dot(_629, _2591), 0.0, 1.0);
        float _2596 = _718 * _718;
        float _2597 = _2596 * _2596;
        float _2601 = (((_2593 * _2597) - _2593) * _2593) + 1.0;
        float _2603 = _2596 / clamp(_2596, 0.0, 1.0);
        float _2609 = 1.0 - _2597;
        _2642 = _1667 + ((((sunColor * _2589) * (_720 + ((_728 + ((vec3(_1484) - _728) * pow(1.0 - clamp(dot(_691, _2591), 0.0, 1.0), 5.0))) * min((((_2597 / (_2601 * _2601)) * _2603) * _2603) * (0.5 / max((_2589 * sqrt(((_730 * _730) * _2609) + _2597)) + (_730 * sqrt(((_2589 * _2589) * _2609) + _2597)), 9.9999997473787516355514526367188e-05)), 64.0)))) + ((sunColor * _720) * (surfaceGlow.w * clamp(-_2588, 0.0, 1.0)))) * (_2541 * _2586));
    }
    else
    {
        _2642 = _1667;
    }
    vec3 _2644;
    _2644 = _2642;
    vec3 _2645;
    int _2647 = 0;
    for (;;)
    {
        bool _2657;
        if (_2647 < 32)
        {
            _2657 = _2647 < lightCount;
        }
        else
        {
            _2657 = false;
        }
        if (_2657)
        {
            int _2669 = int(lightColor[_2647].w);
            int _2670 = _2669 & 3;
            int _2673 = ((_2669 >> 2) & 15) - 1;
            bvec3 _2684 = bvec3((_2669 & 64) != 0);
            vec3 _2685 = vec3(_2684.x ? vec3(0.0).x : _720.x, _2684.y ? vec3(0.0).y : _720.y, _2684.z ? vec3(0.0).z : _720.z);
            vec3 _3156;
            do
            {
                if (_2670 == 2)
                {
                    vec3 _2939;
                    do
                    {
                        vec3 _2693 = lightPlace[_2647].xyz - pass_TEXCOORD0;
                        float _2694 = dot(_2693, lightAim[_2647].xyz);
                        float _2696 = dot(_2693, _2693);
                        bool _2702;
                        if ((-_2694) > 0.0)
                        {
                            _2702 = _2696 > (lightPlace[_2647].w * lightPlace[_2647].w);
                        }
                        else
                        {
                            _2702 = true;
                        }
                        if (_2702)
                        {
                            _2939 = vec3(0.0);
                            break;
                        }
                        vec3 _2709 = normalize(cross(lightAim[_2647].xyz, lightSide[_2647].xyz)) * lightSide[_2647].w;
                        vec3 _2710 = lightPlace[_2647].xyz - lightSide[_2647].xyz;
                        vec3 _2713 = normalize((_2710 - _2709) - pass_TEXCOORD0);
                        vec3 _2714 = lightPlace[_2647].xyz + lightSide[_2647].xyz;
                        vec3 _2717 = normalize((_2714 - _2709) - pass_TEXCOORD0);
                        vec3 _2720 = normalize((_2714 + _2709) - pass_TEXCOORD0);
                        vec3 _2723 = normalize((_2710 + _2709) - pass_TEXCOORD0);
                        float _2725 = dot(_2713, _2717);
                        float _2726 = abs(_2725);
                        float _2734 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2726)) * _2726)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2726) * _2726));
                        float _2745;
                        if (_2725 > 0.0)
                        {
                            _2745 = _2734;
                        }
                        else
                        {
                            _2745 = (0.5 * inversesqrt(max(1.0 - (_2725 * _2725), 1.0000000116860974230803549289703e-07))) - _2734;
                        }
                        float _2748 = dot(_2717, _2720);
                        float _2749 = abs(_2748);
                        float _2757 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2749)) * _2749)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2749) * _2749));
                        float _2768;
                        if (_2748 > 0.0)
                        {
                            _2768 = _2757;
                        }
                        else
                        {
                            _2768 = (0.5 * inversesqrt(max(1.0 - (_2748 * _2748), 1.0000000116860974230803549289703e-07))) - _2757;
                        }
                        float _2772 = dot(_2720, _2723);
                        float _2773 = abs(_2772);
                        float _2781 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2773)) * _2773)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2773) * _2773));
                        float _2792;
                        if (_2772 > 0.0)
                        {
                            _2792 = _2781;
                        }
                        else
                        {
                            _2792 = (0.5 * inversesqrt(max(1.0 - (_2772 * _2772), 1.0000000116860974230803549289703e-07))) - _2781;
                        }
                        float _2796 = dot(_2723, _2713);
                        float _2797 = abs(_2796);
                        float _2805 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2797)) * _2797)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2797) * _2797));
                        float _2816;
                        if (_2796 > 0.0)
                        {
                            _2816 = _2805;
                        }
                        else
                        {
                            _2816 = (0.5 * inversesqrt(max(1.0 - (_2796 * _2796), 1.0000000116860974230803549289703e-07))) - _2805;
                        }
                        vec3 _2818 = (((cross(_2713, _2717) * _2745) + (cross(_2717, _2720) * _2768)) + (cross(_2720, _2723) * _2792)) + (cross(_2723, _2713) * _2816);
                        vec3 _2825;
                        if (dot(_2818, _2693) < 0.0)
                        {
                            _2825 = -_2818;
                        }
                        else
                        {
                            _2825 = _2818;
                        }
                        float _2826 = length(_2825);
                        float _2834 = _2696 / (lightPlace[_2647].w * lightPlace[_2647].w);
                        float _2837 = clamp(1.0 - (_2834 * _2834), 0.0, 1.0);
                        float _2840 = (4.0 * length(lightSide[_2647].xyz)) * lightSide[_2647].w;
                        float _2847 = dot(_1032, lightAim[_2647].xyz);
                        float _2854;
                        if (_2847 < (-0.001000000047497451305389404296875))
                        {
                            _2854 = _2694 / _2847;
                        }
                        else
                        {
                            _2854 = sqrt(_2696);
                        }
                        vec3 _2857 = (pass_TEXCOORD0 + (_1032 * _2854)) - lightPlace[_2647].xyz;
                        vec3 _2872 = ((lightPlace[_2647].xyz + (lightSide[_2647].xyz * clamp(dot(_2857, lightSide[_2647].xyz) / max(dot(lightSide[_2647].xyz, lightSide[_2647].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_2709 * clamp(dot(_2857, _2709) / max(dot(_2709, _2709), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _2874 = max(length(_2872), 0.001000000047497451305389404296875);
                        vec3 _2876 = vec3(_2874);
                        vec3 _2884 = _2872 / _2876;
                        float _2891 = clamp(dot(_629, _2884), 0.0, 1.0);
                        vec3 _2893 = normalize(_2884 + _691);
                        float _2895 = clamp(dot(_629, _2893), 0.0, 1.0);
                        float _2898 = _718 * _718;
                        float _2899 = _2898 * _2898;
                        float _2903 = (((_2895 * _2899) - _2895) * _2895) + 1.0;
                        float _2906 = _2898 / clamp(_2898 + clamp((sqrt(_2840) * 0.25) / _2874, 0.0, 1.0), 0.0, 1.0);
                        float _2912 = 1.0 - _2899;
                        vec3 _2937 = (((((_2685 * lightColor[_2647].xyz) * max(((_2826 * _2826) + dot(_629, _2825)) / (_2826 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_2840, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_2647].xyz * clamp(dot((-_2872) / _2876, lightAim[_2647].xyz), 0.0, 1.0)) / vec3(max(_2874 * _2874, 0.00999999977648258209228515625))) * _2891) * ((_728 + ((vec3(_1484) - _728) * pow(1.0 - clamp(dot(_691, _2893), 0.0, 1.0), 5.0))) * min((((_2899 / (_2903 * _2903)) * _2906) * _2906) * (0.5 / max((_2891 * sqrt(((_730 * _730) * _2912) + _2899)) + (_730 * sqrt(((_2891 * _2891) * _2912) + _2899)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _2837;
                        _2939 = _2937 * _2837;
                        break;
                    } while(false);
                    _3156 = _2939;
                    break;
                }
                vec3 _2940 = lightPlace[_2647].xyz - pass_TEXCOORD0;
                float _2941 = dot(_2940, _2940);
                bool _2942 = _2670 == 3;
                float _2949;
                if (_2942)
                {
                    _2949 = max(length(lightSide[_2647].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _2949 = 0.0;
                }
                float _2950 = lightPlace[_2647].w + _2949;
                if (_2941 > (_2950 * _2950))
                {
                    _3156 = vec3(0.0);
                    break;
                }
                vec3 _3001;
                float _3002;
                vec3 _3003;
                if (_2942)
                {
                    vec3 _2959 = lightSide[_2647].xyz / vec3(_2949);
                    float _2960 = dot(_2940, _2959);
                    float _2967 = max(sqrt(max(_2941 - (_2960 * _2960), 0.0)), max(lightAim[_2647].w, 0.0500000007450580596923828125));
                    vec3 _2971 = lightPlace[_2647].xyz + (_2959 * clamp(-_2960, -_2949, _2949));
                    vec3 _2972 = _2971 - pass_TEXCOORD0;
                    float _2988 = dot(lightSide[_2647].xyz, _1032);
                    _3001 = lightPlace[_2647].xyz + (lightSide[_2647].xyz * clamp(((dot(_1032, _2940) * _2988) - dot(_2940, lightSide[_2647].xyz)) / max(dot(lightSide[_2647].xyz, lightSide[_2647].xyz) - (_2988 * _2988), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _3002 = ((atan((_2949 + _2960) / _2967) + atan((_2949 - _2960) / _2967)) / ((2.0 * _2949) * _2967)) * max(dot(_2972, _2972), max(lightAim[_2647].w * lightAim[_2647].w, 0.00999999977648258209228515625));
                    _3003 = _2971;
                }
                else
                {
                    _3001 = lightPlace[_2647].xyz;
                    _3002 = 1.0;
                    _3003 = lightPlace[_2647].xyz;
                }
                vec3 _3004 = _3003 - pass_TEXCOORD0;
                float _3005 = dot(_3004, _3004);
                float _3007 = _3005 / (lightPlace[_2647].w * lightPlace[_2647].w);
                float _3010 = clamp(1.0 - (_3007 * _3007), 0.0, 1.0);
                vec3 _3017 = (lightColor[_2647].xyz * ((_3010 * _3010) / max(_3005, max(lightAim[_2647].w * lightAim[_2647].w, 0.00999999977648258209228515625)))) * _3002;
                vec3 _3020 = _3004 * inversesqrt(max(_3005, 9.9999999747524270787835121154785e-07));
                vec3 _3033;
                if (_2670 == 1)
                {
                    float _3030 = clamp((dot(-_3020, lightAim[_2647].xyz) - lightSide[_2647].x) * lightSide[_2647].y, 0.0, 1.0);
                    _3033 = _3017 * (_3030 * _3030);
                }
                else
                {
                    _3033 = _3017;
                }
                bool _3038;
                if (lightAim[_2647].w <= 0.0)
                {
                    _3038 = _2670 != 3;
                }
                else
                {
                    _3038 = false;
                }
                if (_3038)
                {
                    float _3042 = clamp(dot(_629, _3020), 0.0, 1.0);
                    vec3 _3044 = normalize(_3020 + _691);
                    float _3046 = clamp(dot(_629, _3044), 0.0, 1.0);
                    float _3049 = _718 * _718;
                    float _3050 = _3049 * _3049;
                    float _3054 = (((_3046 * _3050) - _3046) * _3046) + 1.0;
                    float _3056 = _3049 / clamp(_3049, 0.0, 1.0);
                    float _3062 = 1.0 - _3050;
                    _3156 = (_3033 * _3042) * (_2685 + ((_728 + ((vec3(_1484) - _728) * pow(1.0 - clamp(dot(_691, _3044), 0.0, 1.0), 5.0))) * min((((_3050 / (_3054 * _3054)) * _3056) * _3056) * (0.5 / max((_3042 * sqrt(((_730 * _730) * _3062) + _3050)) + (_730 * sqrt(((_3042 * _3042) * _3062) + _3050)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _3087 = _3001 - pass_TEXCOORD0;
                vec3 _3090 = (_1032 * dot(_3087, _1032)) - _3087;
                vec3 _3097 = _3087 + (_3090 * clamp(lightAim[_2647].w * inversesqrt(max(dot(_3090, _3090), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _3099 = max(length(_3097), 0.001000000047497451305389404296875);
                vec3 _3105 = _3097 / vec3(_3099);
                float _3110 = clamp(dot(_629, _3105), 0.0, 1.0);
                vec3 _3112 = normalize(_3105 + _691);
                float _3114 = clamp(dot(_629, _3112), 0.0, 1.0);
                float _3117 = _718 * _718;
                float _3118 = _3117 * _3117;
                float _3122 = (((_3114 * _3118) - _3114) * _3114) + 1.0;
                float _3125 = _3117 / clamp(_3117 + clamp((lightAim[_2647].w * 0.5) / _3099, 0.0, 1.0), 0.0, 1.0);
                float _3131 = 1.0 - _3118;
                _3156 = ((_3033 * clamp(dot(_629, _3020), 0.0, 1.0)) * _2685) + ((_3033 * _3110) * ((_728 + ((vec3(_1484) - _728) * pow(1.0 - clamp(dot(_691, _3112), 0.0, 1.0), 5.0))) * min((((_3118 / (_3122 * _3122)) * _3125) * _3125) * (0.5 / max((_3110 * sqrt(((_730 * _730) * _3131) + _3118)) + (_730 * sqrt(((_3110 * _3110) * _3131) + _3118)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _3163;
            if (_2673 >= 0)
            {
                _3163 = any(greaterThan(_3156, _2644 * 0.00999999977648258209228515625));
            }
            else
            {
                _3163 = false;
            }
            vec3 _3478;
            if (_3163)
            {
                float _3476;
                do
                {
                    vec3 _3303 = pass_TEXCOORD0 - lightPlace[_2647].xyz;
                    float _3312 = ((2.0 * lightShadowPlace[_2673].w) * length(_3303)) / (lightShadowPlace[_2673].z / lightShadowTexel);
                    vec3 _3322 = _3303 + ((_629 * _3312) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_629, -normalize(_3303)), 0.0, 1.0)))));
                    bool _3328;
                    if (_2670 != 0)
                    {
                        _3328 = _2670 == 3;
                    }
                    else
                    {
                        _3328 = true;
                    }
                    vec3 _3406;
                    vec2 _3407;
                    if (_3328)
                    {
                        int _3397;
                        vec3 _3398;
                        do
                        {
                            vec3 _3346 = abs(_3322);
                            float _3347 = _3346.x;
                            float _3348 = _3346.y;
                            bool _3354;
                            if (_3347 >= _3348)
                            {
                                _3354 = _3347 >= _3346.z;
                            }
                            else
                            {
                                _3354 = false;
                            }
                            if (_3354)
                            {
                                bool _3358 = _3322.x > 0.0;
                                float _3366;
                                if (_3358)
                                {
                                    _3366 = _3322.z;
                                }
                                else
                                {
                                    _3366 = -_3322.z;
                                }
                                _3397 = _3358 ? 0 : 1;
                                _3398 = vec3(_3366, _3322.y, _3347);
                                break;
                            }
                            float _3369 = _3346.z;
                            if (_3348 >= _3369)
                            {
                                bool _3374 = _3322.y > 0.0;
                                float _3382;
                                if (_3374)
                                {
                                    _3382 = _3322.x;
                                }
                                else
                                {
                                    _3382 = -_3322.x;
                                }
                                _3397 = _3374 ? 2 : 3;
                                _3398 = vec3(_3382, _3322.z, _3348);
                                break;
                            }
                            bool _3386 = _3322.z > 0.0;
                            float _3394;
                            if (_3386)
                            {
                                _3394 = -_3322.x;
                            }
                            else
                            {
                                _3394 = _3322.x;
                            }
                            _3397 = _3386 ? 4 : 5;
                            _3398 = vec3(_3394, _3322.y, _3369);
                            break;
                        } while(false);
                        _3406 = _3398;
                        _3407 = lightShadowPlace[_2673].xy + (vec2(float(_3397 - 3 * (_3397 / 3)), float(_3397 / 3)) * lightShadowPlace[_2673].z);
                    }
                    else
                    {
                        bvec3 _3335 = bvec3(abs(lightAim[_2647].y) > 0.9900000095367431640625);
                        vec3 _3338 = normalize(cross(lightAim[_2647].xyz, vec3(_3335.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _3335.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _3335.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _3406 = vec3(dot(_3322, _3338), dot(_3322, cross(_3338, lightAim[_2647].xyz)), dot(_3322, lightAim[_2647].xyz));
                        _3407 = lightShadowPlace[_2673].xy;
                    }
                    if (_3406.z <= 0.0500000007450580596923828125)
                    {
                        _3476 = 1.0;
                        break;
                    }
                    vec2 _3417 = ((_3406.xy / vec2(_3406.z * lightShadowPlace[_2673].w)) * 0.5) + vec2(0.5);
                    bool _3425;
                    if (!any(lessThan(_3417, vec2(0.0))))
                    {
                        _3425 = any(greaterThan(_3417, vec2(1.0)));
                    }
                    else
                    {
                        _3425 = true;
                    }
                    if (_3425)
                    {
                        _3476 = 1.0;
                        break;
                    }
                    float _3435 = (lightPlace[_2647].w / (lightPlace[_2647].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_3406.z - (_3312 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _3436 = vec2(lightShadowTexel);
                    vec2 _3437 = _3407 + _3436;
                    vec2 _3440 = (_3407 + vec2(lightShadowPlace[_2673].z)) - _3436;
                    vec2 _3442 = _3407 + (_3417 * lightShadowPlace[_2673].z);
                    float _3443 = lightShadowTexel * 1.7000000476837158203125;
                    float _3451;
                    _3451 = textureLod(lightShadowMap, vec3(clamp(_3442, _3437, _3440), _3435), 0.0) * 1.5;
                    for (int _3454 = 0; _3454 < 8; )
                    {
                        float _3460 = (float(_3454) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _3451 += textureLod(lightShadowMap, vec3(clamp(_3442 + ((vec2(cos(_3460), sin(_3460)) * (((_3454 - 2 * (_3454 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _3443), _3437, _3440), _3435), 0.0);
                        _3454++;
                        continue;
                    }
                    _3476 = _3451 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _3478 = _3156 * _3476;
            }
            else
            {
                bool _3172;
                if ((_2669 >= 128) ? _901 : false)
                {
                    _3172 = any(greaterThan(_3156, vec3(0.0)));
                }
                else
                {
                    _3172 = false;
                }
                vec3 _3298;
                if (_3172)
                {
                    vec3 _3175 = lightPlace[_2647].xyz - pass_TEXCOORD0;
                    float _3177 = max(length(_3175), 0.001000000047497451305389404296875);
                    vec3 _3179 = _3175 / vec3(_3177);
                    float _3182 = max(max(lightAim[_2647].w, 0.0199999995529651641845703125) / _3177, 0.00200000009499490261077880859375);
                    float _3184;
                    _3184 = 1.0;
                    float _3185;
                    int _3187 = 0;
                    for (;;)
                    {
                        bool _3195;
                        if (_3187 < 16)
                        {
                            _3195 = _3187 < capsuleCount;
                        }
                        else
                        {
                            _3195 = false;
                        }
                        if (_3195)
                        {
                            vec3 _3200 = capsuleBodies[_3187].xyz - pass_TEXCOORD0;
                            vec3 _3204 = _3200 - (_3179 * clamp(dot(_3200, _3179), 0.0, _3177));
                            if (dot(_3204, _3204) > (capsuleParts[_3187].z * capsuleParts[_3187].z))
                            {
                                _3185 = _3184;
                                int _3188 = _3187 + 1;
                                _3184 = _3185;
                                _3187 = _3188;
                                continue;
                            }
                            int _3214 = int(capsuleParts[_3187].x);
                            int _3217 = int(capsuleParts[_3187].y);
                            float _3219;
                            _3219 = _3184;
                            float _3220;
                            int _3222 = _3214;
                            for (;;)
                            {
                                bool _3231;
                                if (_3222 < (_3214 + _3217))
                                {
                                    _3231 = _3222 < 96;
                                }
                                else
                                {
                                    _3231 = false;
                                }
                                if (_3231)
                                {
                                    float _3296;
                                    do
                                    {
                                        vec3 _3239 = capsuleFrom[_3222].xyz - pass_TEXCOORD0;
                                        vec3 _3243 = capsuleTo[_3222].xyz - capsuleFrom[_3222].xyz;
                                        float _3245 = max(dot(_3243, _3243), 9.9999999392252902907785028219223e-09);
                                        float _3246 = dot(_3179, _3243);
                                        float _3248 = dot(_3243, _3239);
                                        float _3250 = _3245 - (_3246 * _3246);
                                        vec3 _3255 = _3239 + (_3243 * clamp((-_3248) / _3245, 0.0, 1.0));
                                        if (dot(_3255, _3255) < ((2.25 * capsuleFrom[_3222].w) * capsuleFrom[_3222].w))
                                        {
                                            _3296 = 1.0;
                                            break;
                                        }
                                        float _3271;
                                        if (_3250 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _3271 = clamp(((dot(_3179, _3239) * _3245) - (_3246 * _3248)) / _3250, 0.0, _3177);
                                        }
                                        else
                                        {
                                            _3271 = 0.0;
                                        }
                                        vec3 _3277 = _3239 + (_3243 * clamp(((_3246 * _3271) - _3248) / _3245, 0.0, 1.0));
                                        float _3279 = clamp(dot(_3179, _3277), 0.0, _3177);
                                        float _3280 = max(_3279, capsuleFrom[_3222].w);
                                        float _3284 = length(_3277 - (_3179 * _3279)) / _3280;
                                        float _3285 = capsuleFrom[_3222].w / _3280;
                                        _3296 = 1.0 - clamp((min(_3284 + _3285, _3182) - max(_3284 - _3285, -_3182)) / (2.0 * _3182), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _3220 = _3219 * _3296;
                                    _3219 = _3220;
                                    _3222++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _3185 = _3219;
                            int _3188 = _3187 + 1;
                            _3184 = _3185;
                            _3187 = _3188;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _3298 = _3156 * _3184;
                }
                else
                {
                    _3298 = _3156;
                }
                _3478 = _3298;
            }
            _2645 = _2644 + _3478;
            _2644 = _2645;
            _2647++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _3497;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _3490 = texture(texture5, pass_TEXCOORD1).xyz;
        _3497 = surfaceGlow.xyz * (_3490 * ((_3490 * ((_3490 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _3497 = surfaceGlow.xyz;
    }
    vec3 _3501 = (_2644 + _3497) * exposure;
    vec3 _3573;
    do
    {
        if (airHides.y <= 0.0)
        {
            _3573 = _3501;
            break;
        }
        float _3510 = max(length(_731), 0.001000000047497451305389404296875);
        float _3512 = dot(_731, sunDirection) / _3510;
        float _3515 = airAhead * airAhead;
        float _3521 = inversesqrt(max((1.0 + _3515) - ((2.0 * airAhead) * _3512), 9.9999997473787516355514526367188e-05));
        float _3550 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _3553 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _3554 = _3553 - _3550;
        float _3568;
        if (abs(_3554) > 0.001000000047497451305389404296875)
        {
            _3568 = (exp(-_3550) - exp(-_3553)) / _3554;
        }
        else
        {
            _3568 = exp(-_3550);
        }
        _3573 = mix(((airEven * (1.0 + (_3512 * _3512))) + (airForward * ((((1.0 - _3515) * _3521) * _3521) * _3521))) + airAround, _3501, exp((-airHides) * (_3510 * _3568)));
        break;
    } while(false);
    vec3 _3611;
    if (isUnbounded != 0)
    {
        _3611 = _3573;
    }
    else
    {
        vec3 _3610;
        do
        {
            float _3586 = max(_3573.x, max(_3573.y, _3573.z));
            if (_3586 < 0.7599999904632568359375)
            {
                _3610 = _3573;
                break;
            }
            float _3592 = 1.0 - (0.0576000027358531951904296875 / (_3586 + (-0.519999980926513671875)));
            _3610 = mix(mix(vec3(_3592), (_3573 * _3592) / vec3(_3586), vec3(1.0 / ((0.1500000059604644775390625 * (_3586 - _3592)) + 1.0))), mix(_3573, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_3573, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _3573)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _3611 = _3610;
    }
    bool _3616;
    vec3 _3634;
    do
    {
        _3616 = mistAhead.w <= 0.0;
        if (_3616)
        {
            _3634 = viewPos;
            break;
        }
        vec3 _3621 = pass_TEXCOORD0 - mistEye;
        _3634 = mistEye + (_3621 * min(1.0 / max(dot(_3621, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _3706;
    do
    {
        if (fogThickness <= 0.0)
        {
            _3706 = _3611;
            break;
        }
        vec3 _3642 = pass_TEXCOORD0 - _3634;
        float _3647 = sqrt(dot(_3642, _3642) * dot(sunDirection.xz, sunDirection.xz));
        float _3656;
        if (_3647 > 9.9999997473787516355514526367188e-05)
        {
            _3656 = clamp(dot(_3642.xz, sunDirection.xz) / _3647, 0.0, 1.0);
        }
        else
        {
            _3656 = 0.0;
        }
        float _3683 = max((_3634.y - fogFloor) * fogThinning, -4.0);
        float _3686 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _3687 = _3686 - _3683;
        float _3701;
        if (abs(_3687) > 0.001000000047497451305389404296875)
        {
            _3701 = (exp(-_3683) - exp(-_3686)) / _3687;
        }
        else
        {
            _3701 = exp(-_3683);
        }
        _3706 = mix(mix(fogColor, fogSunColor, vec3(_3656)) + (fogGlow * pow(clamp(dot(normalize(_3642), sunDirection), 0.0, 1.0), 12.0)), _3611, vec3(exp(((-fogThickness) * length(_3642)) * _3701)));
        break;
    } while(false);
    vec3 _3840;
    do
    {
        if (_3616)
        {
            _3840 = _3706;
            break;
        }
        vec3 _3713 = pass_TEXCOORD0 - mistEye;
        float _3717 = dot(_3713, mistAhead.xyz);
        vec2 _3731 = vec2(0.5) + ((vec2(dot(_3713, mistAcross.xyz), dot(_3713, mistUpward.xyz)) * 0.5) / vec2(max(_3717, 9.9999997473787516355514526367188e-05)));
        float _3739 = sqrt(clamp(_3717 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _3742 = floor(_3739 + (-0.5));
        float _3743 = (_3739 - 1.0) - _3742;
        float _3744 = _3742 - 1.0;
        vec4 _3769;
        do
        {
            if (_3744 < 0.0)
            {
                _3769 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3759 = mistTile.xy * 0.5;
            _3769 = textureLod(mistMap, (vec2(_3744 - mistTile.z * trunc(_3744 / mistTile.z), floor(_3744 / mistTile.z)) + clamp(_3731, _3759, vec2(1.0) - _3759)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3770 = 0.5 - _3743;
        float _3776 = min(_3742 + 1.0, mistUpward.w - 1.0);
        vec4 _3801;
        do
        {
            if (_3776 < 0.0)
            {
                _3801 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3791 = mistTile.xy * 0.5;
            _3801 = textureLod(mistMap, (vec2(_3776 - mistTile.z * trunc(_3776 / mistTile.z), floor(_3776 / mistTile.z)) + clamp(_3731, _3791, vec2(1.0) - _3791)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3802 = 0.5 + _3743;
        vec4 _3830;
        do
        {
            if (_3742 < 0.0)
            {
                _3830 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3820 = mistTile.xy * 0.5;
            _3830 = textureLod(mistMap, (vec2(_3742 - mistTile.z * trunc(_3742 / mistTile.z), floor(_3742 / mistTile.z)) + clamp(_3731, _3820, vec2(1.0) - _3820)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _3835 = ((_3769 * ((0.5 * _3770) * _3770)) + (_3830 * (0.75 - (_3743 * _3743)))) + (_3801 * ((0.5 * _3802) * _3802));
        _3840 = (_3706 * _3835.w) + _3835.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_3840, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
