// Made from lit_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 606e78b9c602f407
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
    vec3 _309 = normalize(pass_TEXCOORD3);
    vec3 _310 = dFdx(pass_TEXCOORD0);
    vec3 _311 = dFdy(pass_TEXCOORD0);
    vec2 _315 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _317 = _310.xz * paintLook.x;
    vec2 _319 = _311.xz * paintLook.x;
    float _320 = _309.x;
    float _322 = _309.z;
    bool _324 = abs(_320) > abs(_322);
    vec2 _330;
    if (_324)
    {
        _330 = pass_TEXCOORD0.zy;
    }
    else
    {
        _330 = pass_TEXCOORD0.xy;
    }
    vec2 _331 = _330 * paintLook.x;
    vec2 _337;
    if (_324)
    {
        _337 = _310.zy;
    }
    else
    {
        _337 = _310.xy;
    }
    vec2 _338 = _337 * paintLook.x;
    vec2 _344;
    if (_324)
    {
        _344 = _311.zy;
    }
    else
    {
        _344 = _311.xy;
    }
    vec2 _345 = _344 * paintLook.x;
    float _346 = _309.y;
    float _347 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _346);
    float _348 = 1.0 - _347;
    float _349 = _315.x;
    float _351 = _315.y;
    vec2 _358 = vec2((_349 * 0.800000011920928955078125) - (_351 * 0.60000002384185791015625), (_349 * 0.60000002384185791015625) + (_351 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _359 = _317.x;
    float _361 = _317.y;
    vec2 _368 = vec2((_359 * 0.800000011920928955078125) - (_361 * 0.60000002384185791015625), (_359 * 0.60000002384185791015625) + (_361 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _369 = _319.x;
    float _371 = _319.y;
    vec2 _378 = vec2((_369 * 0.800000011920928955078125) - (_371 * 0.60000002384185791015625), (_369 * 0.60000002384185791015625) + (_371 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _299[5];
    _299[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _299[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _299[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _299[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _299[0] = clamp((((1.0 - _299[1]) - _299[2]) - _299[3]) - _299[4], 0.0, 1.0);
    float _406;
    _406 = 0.0;
    vec4 _300[5];
    vec3 _301[5];
    float _407;
    for (int _409 = 0; _409 < 5; _406 = _407, _409++)
    {
        _300[_409] = vec4(0.0);
        _301[_409] = vec3(0.0);
        if (_299[_409] > 0.0040000001899898052215576171875)
        {
            vec4 _460;
            if (_348 < 1.0)
            {
                vec4 _459;
                do
                {
                    if (_409 == 0)
                    {
                        _459 = textureGrad(texture0, _315, _317, _319);
                        break;
                    }
                    if (_409 == 1)
                    {
                        _459 = textureGrad(texture1, _315, _317, _319);
                        break;
                    }
                    if (_409 == 2)
                    {
                        _459 = textureGrad(texture2, _315, _317, _319);
                        break;
                    }
                    if (_409 == 3)
                    {
                        _459 = textureGrad(texture3, _315, _317, _319);
                        break;
                    }
                    _459 = textureGrad(texture4, _315, _317, _319);
                    break;
                } while(false);
                _460 = _459;
            }
            else
            {
                _460 = vec4(0.0);
            }
            vec4 _500;
            if (_348 > 0.0)
            {
                vec4 _499;
                do
                {
                    if (_409 == 0)
                    {
                        _499 = textureGrad(texture0, _331, _338, _345);
                        break;
                    }
                    if (_409 == 1)
                    {
                        _499 = textureGrad(texture1, _331, _338, _345);
                        break;
                    }
                    if (_409 == 2)
                    {
                        _499 = textureGrad(texture2, _331, _338, _345);
                        break;
                    }
                    if (_409 == 3)
                    {
                        _499 = textureGrad(texture3, _331, _338, _345);
                        break;
                    }
                    _499 = textureGrad(texture4, _331, _338, _345);
                    break;
                } while(false);
                _500 = _499;
            }
            else
            {
                _500 = vec4(0.0);
            }
            _300[_409] = mix(_460, _500, vec4(_348));
            vec4 _537;
            do
            {
                if (_409 == 0)
                {
                    _537 = textureGrad(texture0, _358, _368, _378);
                    break;
                }
                if (_409 == 1)
                {
                    _537 = textureGrad(texture1, _358, _368, _378);
                    break;
                }
                if (_409 == 2)
                {
                    _537 = textureGrad(texture2, _358, _368, _378);
                    break;
                }
                if (_409 == 3)
                {
                    _537 = textureGrad(texture3, _358, _368, _378);
                    break;
                }
                _537 = textureGrad(texture4, _358, _368, _378);
                break;
            } while(false);
            _300[_409].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _537.z));
            vec2 _548 = ((_460.xy * 2.0) - vec2(1.0)) * (_347 * 2.0);
            vec2 _553 = ((_500.xy * 2.0) - vec2(1.0)) * (_348 * 2.0);
            vec3 _566;
            if (_324)
            {
                _566 = vec3(0.0, _553.yx);
            }
            else
            {
                _566 = vec3(_553, 0.0);
            }
            _301[_409] = vec3(_548.x, 0.0, _548.y) + _566;
            _407 = max(_406, _300[_409].w + (_299[_409] * 1.60000002384185791015625));
        }
        else
        {
            _407 = _406;
        }
    }
    vec2 _575;
    vec3 _578;
    vec3 _580;
    float _582;
    _575 = vec2(0.0);
    _578 = vec3(0.0);
    _580 = vec3(0.0);
    _582 = 0.0;
    vec2 _576;
    vec3 _579;
    vec3 _581;
    float _583;
    for (int _584 = 0; _584 < 5; _575 = _576, _578 = _579, _580 = _581, _582 = _583, _584++)
    {
        float _603;
        if (_299[_584] > 0.0040000001899898052215576171875)
        {
            _603 = max(((_300[_584].w + (_299[_584] * 1.60000002384185791015625)) - _406) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _603 = 0.0;
        }
        _579 = _578 + (paintLayers[_584].xyz * ((_300[_584].z * 2.0) * _603));
        _581 = _580 + (_301[_584] * _603);
        _576 = _575 + (vec2(paintLayers[_584].w, _300[_584].w) * _603);
        _583 = _582 + _603;
    }
    float _621 = max(_582, 9.9999997473787516355514526367188e-05);
    float _624 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _625 = vec3(_621);
    float _627 = 1.0 - _624;
    vec3 _630 = normalize(_309 - ((_580 / _625) * _627));
    float _648;
    if (_299[0] > 0.0040000001899898052215576171875)
    {
        _648 = 0.5 + _300[0].z;
    }
    else
    {
        _648 = 1.0;
    }
    vec3 _650;
    _650 = vec3(0.0);
    for (int _653 = 0; _653 < 5; )
    {
        _650 += (max((pow(max(paintLayers[_653].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _299[_653]);
        _653++;
        continue;
    }
    vec3 _678 = clamp((pass_TEXCOORD2.xyz - (_650 * _627)) / vec3(max(_624, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _686 = mix(_578 / _625, (_678 * ((_678 * ((_678 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _648, vec3(_624));
    vec3 _692 = normalize(viewPos - pass_TEXCOORD0);
    float _705;
    if ((surfaceMaps & 1) != 0)
    {
        _705 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _705 = surfaceNumbers.x;
    }
    float _706 = clamp(mix(_575.x / _621, 1.0, _624), 0.07999999821186065673828125, 1.0);
    vec3 _707 = dFdx(_630);
    vec3 _708 = dFdy(_630);
    float _713 = _706 * _706;
    float _719 = sqrt(sqrt(clamp((_713 * _713) + min(0.25 * (dot(_707, _707) + dot(_708, _708)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _721 = _686 * (1.0 - _705);
    vec3 _729 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _686, vec3(_705)) * _627;
    float _731 = max(dot(_630, _692), 0.001000000047497451305389404296875);
    vec3 _732 = pass_TEXCOORD0 - viewPos;
    float _735 = dot(_732, viewForward);
    float _793;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _793 = 1.0;
            break;
        }
        vec2 _750 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _751 = floor(_750);
        vec2 _752 = _750 - _751;
        float _754;
        float _757;
        _754 = 0.0;
        _757 = 0.0;
        for (int _759 = 0; _759 < 4; )
        {
            vec2 _767 = vec2(float(_759 - 2 * (_759 / 2)), float(_759 / 2));
            vec4 _776 = textureLod(nookMap, ((_751 + _767) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _778 = mix(vec2(1.0) - _752, _752, _767);
            float _789 = ((_778.x * _778.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_776.y - _735) / max(_735, 0.100000001490116119384765625)));
            _754 += _789;
            _757 += (_776.x * _789);
            _759++;
            continue;
        }
        _793 = _757 / _754;
        break;
    } while(false);
    bool _795 = (surfaceMaps & 32) != 0;
    float _800;
    if (_795)
    {
        _800 = mix(1.0, _793, 0.5);
    }
    else
    {
        _800 = _793;
    }
    float _801 = min(mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _575.y / _621)), 1.0, _624), _800);
    vec3 _802 = _630 * _630;
    float _803 = _630.x;
    bool _804 = _803 < 0.0;
    float _808 = _802.x;
    float _810 = _630.y;
    bool _811 = _810 < 0.0;
    float _815 = _802.y;
    float _818 = _630.z;
    bool _819 = _818 < 0.0;
    float _823 = _802.z;
    vec3 _826 = (((ambientCube[int(_804)] * _808) + (ambientCube[_811 ? 3 : 2] * _815)) + (ambientCube[_819 ? 5 : 4] * _823)).xyz;
    vec3 _864;
    if (_795)
    {
        vec3 _833 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _834 = _309 * _309;
        _864 = ((_833 * _833) * bakedRange) * clamp(_826 / max((((ambientCube[int(_320 < 0.0)] * _834.x) + (ambientCube[(_346 < 0.0) ? 3 : 2] * _834.y)) + (ambientCube[(_322 < 0.0) ? 5 : 4] * _834.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _864 = _826;
    }
    vec3 _873 = -_630;
    vec3 _894 = (((ambientCube[int(_873.x < 0.0)] * _808) + (ambientCube[(_873.y < 0.0) ? 3 : 2] * _815)) + (ambientCube[(_873.z < 0.0) ? 5 : 4] * _823)).xyz;
    vec3 _899 = (_864 * (1.0 + (surfaceMoreSky + (_624 * paintLook.z)))) + (_894 * (_624 * paintLook.w));
    bool _902 = capsuleCount > 0;
    float _1031;
    if (_902)
    {
        float _906;
        _906 = 0.0;
        float _907;
        int _909 = 0;
        for (;;)
        {
            bool _917;
            if (_909 < 16)
            {
                _917 = _909 < capsuleCount;
            }
            else
            {
                _917 = false;
            }
            if (_917)
            {
                vec3 _922 = capsuleBodies[_909].xyz - pass_TEXCOORD0;
                if (dot(_922, _922) > (capsuleBodies[_909].w * capsuleBodies[_909].w))
                {
                    _907 = _906;
                    int _910 = _909 + 1;
                    _906 = _907;
                    _909 = _910;
                    continue;
                }
                int _932 = int(capsuleParts[_909].x);
                int _935 = int(capsuleParts[_909].y);
                float _937;
                _937 = _906;
                float _938;
                int _940 = _932;
                for (;;)
                {
                    bool _949;
                    if (_940 < (_932 + _935))
                    {
                        _949 = _940 < 96;
                    }
                    else
                    {
                        _949 = false;
                    }
                    if (_949)
                    {
                        vec3 _959 = ((capsuleFrom[_940].xyz + capsuleTo[_940].xyz) * 0.5) - pass_TEXCOORD0;
                        if (dot(_959, _959) < (capsuleTo[_940].w * capsuleTo[_940].w))
                        {
                            vec3 _968 = capsuleFrom[_940].xyz - pass_TEXCOORD0;
                            vec3 _969 = capsuleTo[_940].xyz - pass_TEXCOORD0;
                            vec3 _970 = _969 - _968;
                            float _972 = max(dot(_970, _970), 9.9999999392252902907785028219223e-09);
                            float _975 = (-dot(_968, _970)) / _972;
                            vec3 _978 = _968 + (_970 * clamp(_975, 0.0, 1.0));
                            float _980 = max(length(_978), capsuleFrom[_940].w);
                            float _985 = inversesqrt(_972);
                            vec3 _986 = _970 * _985;
                            float _988 = max(length(_968), capsuleFrom[_940].w);
                            float _990 = max(length(_969), capsuleFrom[_940].w);
                            float _1016 = capsuleTo[_940].w - ((0.5 * _972) * _985);
                            _938 = _937 + ((clamp((((dot(_630, _968) / _988) + (dot(_630, _969) / _990)) + ((2.0 * dot(_630, _978)) / _980)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _980) * _980) / max(_1016 * _1016, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_940].w * capsuleFrom[_940].w) / (_980 * _980)) + (((0.6366198062896728515625 * capsuleFrom[_940].w) / max(length(_968 + (_970 * _975)), capsuleFrom[_940].w)) * abs((dot(_969, _986) / _990) - (dot(_968, _986) / _988)))));
                        }
                        else
                        {
                            _938 = _937;
                        }
                        _937 = _938;
                        _940++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                _907 = _937;
                int _910 = _909 + 1;
                _906 = _907;
                _909 = _910;
                continue;
            }
            else
            {
                break;
            }
        }
        _1031 = _801 * exp(-_906);
    }
    else
    {
        _1031 = _801;
    }
    vec3 _1033 = reflect(-_692, _630);
    float _1037 = clamp((_719 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _1039 = min(floor(_1037), 4.0);
    vec4 _1041;
    _1041 = vec4(0.0);
    vec4 _1042;
    int _1044 = 0;
    for (;;)
    {
        bool _1054;
        if (_1044 < 4)
        {
            _1054 = _1044 < roomCount;
        }
        else
        {
            _1054 = false;
        }
        if (_1054)
        {
            vec3 _1063 = roomHigh[_1044].xyz - pass_TEXCOORD0;
            vec3 _1064 = min(pass_TEXCOORD0 - roomLow[_1044].xyz, _1063);
            float _1070 = min(_1064.x, min(_1064.y, _1064.z)) + 0.0500000007450580596923828125;
            float _1075 = clamp(_1070 * 2.857142925262451171875, 0.0, 1.0) + ((_1070 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_1075 <= 0.0)
            {
                _1042 = _1041;
                int _1045 = _1044 + 1;
                _1041 = _1042;
                _1044 = _1045;
                continue;
            }
            float _1079 = _1033.x;
            float _1086;
            if (_1079 < 0.0)
            {
                _1086 = min(_1079, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1086 = max(_1079, 9.9999997473787516355514526367188e-06);
            }
            float _1087 = _1033.y;
            float _1094;
            if (_1087 < 0.0)
            {
                _1094 = min(_1087, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1094 = max(_1087, 9.9999997473787516355514526367188e-06);
            }
            float _1095 = _1033.z;
            float _1102;
            if (_1095 < 0.0)
            {
                _1102 = min(_1095, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1102 = max(_1095, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1103 = vec3(_1086, _1094, _1102);
            vec3 _1107 = max((roomLow[_1044].xyz - pass_TEXCOORD0) / _1103, _1063 / _1103);
            vec3 _1120 = normalize((pass_TEXCOORD0 + (_1103 * max(min(_1107.x, min(_1107.y, _1107.z)), 0.0))) - roomPlace[_1044].xyz);
            float _1122 = exp2(-_1039);
            vec2 _1125 = vec2(2.0, reflectionRows);
            float _1128 = reflectionSize * _1122;
            vec3 _1138 = _1120 / vec3((abs(_1120.x) + abs(_1120.y)) + abs(_1120.z));
            vec2 _1145 = vec2((_1138.x < 0.0) ? (-1.0) : 1.0, (_1138.z < 0.0) ? (-1.0) : 1.0);
            bool _1147 = _1138.y >= 0.0;
            vec2 _1156;
            if (_1147)
            {
                _1156 = _1138.xz;
            }
            else
            {
                _1156 = (vec2(1.0) - abs(_1138.zx)) * _1145;
            }
            float _1166 = float(_1044);
            float _1177 = exp2((-1.0) - _1039);
            float _1178 = reflectionSize * _1177;
            vec2 _1187;
            if (_1147)
            {
                _1187 = _1138.xz;
            }
            else
            {
                _1187 = (vec2(1.0) - abs(_1138.zx)) * _1145;
            }
            vec3 _1208 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1122), _1166) + ((((((_1156 * 0.5) + vec2(0.5)) * (_1128 - 2.0)) + vec2(1.0)) / vec2(_1128)) * _1122)) / _1125, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1177), _1166) + ((((((_1187 * 0.5) + vec2(0.5)) * (_1178 - 2.0)) + vec2(1.0)) / vec2(_1178)) * _1177)) / _1125, 0.0).xyz, vec3(_1037 - _1039));
            _1042 = _1041 + (vec4(_1208, 1.0) * _1075);
            int _1045 = _1044 + 1;
            _1041 = _1042;
            _1044 = _1045;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1229;
    if (_1041.w > 0.0)
    {
        _1229 = vec4(_1041.xyz / vec3(_1041.w), clamp(_1041.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1229 = vec4(0.0);
    }
    vec4 _1231;
    _1231 = vec4(0.0);
    vec4 _1232;
    int _1234 = 0;
    for (;;)
    {
        bool _1244;
        if (_1234 < 4)
        {
            _1244 = _1234 < roomCount;
        }
        else
        {
            _1244 = false;
        }
        if (_1244)
        {
            vec3 _1253 = roomHigh[_1234].xyz - pass_TEXCOORD0;
            vec3 _1254 = min(pass_TEXCOORD0 - roomLow[_1234].xyz, _1253);
            float _1260 = min(_1254.x, min(_1254.y, _1254.z)) + 0.0500000007450580596923828125;
            float _1265 = clamp(_1260 * 2.857142925262451171875, 0.0, 1.0) + ((_1260 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_1265 <= 0.0)
            {
                _1232 = _1231;
                int _1235 = _1234 + 1;
                _1231 = _1232;
                _1234 = _1235;
                continue;
            }
            float _1274;
            if (_804)
            {
                _1274 = min(_803, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1274 = max(_803, 9.9999997473787516355514526367188e-06);
            }
            float _1280;
            if (_811)
            {
                _1280 = min(_810, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1280 = max(_810, 9.9999997473787516355514526367188e-06);
            }
            float _1286;
            if (_819)
            {
                _1286 = min(_818, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1286 = max(_818, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1287 = vec3(_1274, _1280, _1286);
            vec3 _1291 = max((roomLow[_1234].xyz - pass_TEXCOORD0) / _1287, _1253 / _1287);
            vec3 _1304 = normalize((pass_TEXCOORD0 + (_1287 * max(min(_1291.x, min(_1291.y, _1291.z)), 0.0))) - roomPlace[_1234].xyz);
            float _1310 = reflectionSize * 0.03125;
            vec3 _1320 = _1304 / vec3((abs(_1304.x) + abs(_1304.y)) + abs(_1304.z));
            vec2 _1338;
            if (_1320.y >= 0.0)
            {
                _1338 = _1320.xz;
            }
            else
            {
                _1338 = (vec2(1.0) - abs(_1320.zx)) * vec2((_1320.x < 0.0) ? (-1.0) : 1.0, (_1320.z < 0.0) ? (-1.0) : 1.0);
            }
            _1232 = _1231 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_1234)) + ((((((_1338 * 0.5) + vec2(0.5)) * (_1310 - 2.0)) + vec2(1.0)) / vec2(_1310)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _1265);
            int _1235 = _1234 + 1;
            _1231 = _1232;
            _1234 = _1235;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1375;
    if (_1231.w > 0.0)
    {
        _1375 = vec4(_1231.xyz / vec3(_1231.w), clamp(_1231.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1375 = vec4(0.0);
    }
    bool _1378 = skyRow >= 0;
    bool _1384;
    if (_1378)
    {
        _1384 = bakedRange <= 0.0;
    }
    else
    {
        _1384 = false;
    }
    vec3 _1457;
    if (_1384)
    {
        float _1414 = reflectionSize * 0.03125;
        vec3 _1421 = _630 / vec3((abs(_803) + abs(_810)) + abs(_818));
        vec2 _1439;
        if (_1421.y >= 0.0)
        {
            _1439 = _1421.xz;
        }
        else
        {
            _1439 = (vec2(1.0) - abs(_1421.zx)) * vec2((_1421.x < 0.0) ? (-1.0) : 1.0, (_1421.z < 0.0) ? (-1.0) : 1.0);
        }
        _1457 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_1439 * 0.5) + vec2(0.5)) * (_1414 - 2.0)) + vec2(1.0)) / vec2(_1414)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _1408;
        do
        {
            if (bakedRange > 0.0)
            {
                _1408 = _826;
                break;
            }
            _1408 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_810, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _810)));
            break;
        } while(false);
        _1457 = _1408;
    }
    float _1466 = clamp(dot(_899, vec3(0.333000004291534423828125)) / max(dot(mix(_1457, _1375.xyz, vec3(_1375.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _1468 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _719) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1469 = _1468.x;
    vec2 _1479 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1469 * _1469, exp2((-9.27999973297119140625) * _731)) * _1469) + _1468.y)) + _1468.zw;
    float _1485 = clamp(50.0 * _729.y, 0.0, 1.0);
    bool _1494;
    if (_1378)
    {
        _1494 = bakedRange <= 0.0;
    }
    else
    {
        _1494 = false;
    }
    vec3 _1636;
    if (_1494)
    {
        float _1549 = exp2(-_1039);
        vec2 _1552 = vec2(2.0, reflectionRows);
        float _1555 = reflectionSize * _1549;
        vec3 _1565 = _1033 / vec3((abs(_1033.x) + abs(_1033.y)) + abs(_1033.z));
        vec2 _1572 = vec2((_1565.x < 0.0) ? (-1.0) : 1.0, (_1565.z < 0.0) ? (-1.0) : 1.0);
        bool _1574 = _1565.y >= 0.0;
        vec2 _1583;
        if (_1574)
        {
            _1583 = _1565.xz;
        }
        else
        {
            _1583 = (vec2(1.0) - abs(_1565.zx)) * _1572;
        }
        float _1593 = float(skyRow);
        float _1604 = exp2((-1.0) - _1039);
        float _1605 = reflectionSize * _1604;
        vec2 _1614;
        if (_1574)
        {
            _1614 = _1565.xz;
        }
        else
        {
            _1614 = (vec2(1.0) - abs(_1565.zx)) * _1572;
        }
        _1636 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1549), _1593) + ((((((_1583 * 0.5) + vec2(0.5)) * (_1555 - 2.0)) + vec2(1.0)) / vec2(_1555)) * _1549)) / _1552, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1604), _1593) + ((((((_1614 * 0.5) + vec2(0.5)) * (_1605 - 2.0)) + vec2(1.0)) / vec2(_1605)) * _1604)) / _1552, 0.0).xyz, vec3(_1037 - _1039));
    }
    else
    {
        vec3 _1547;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1505 = _1033 * _1033;
                _1547 = (((ambientCube[int(_1033.x < 0.0)] * _1505.x) + (ambientCube[(_1033.y < 0.0) ? 3 : 2] * _1505.y)) + (ambientCube[(_1033.z < 0.0) ? 5 : 4] * _1505.z)).xyz;
                break;
            }
            float _1534 = _1033.y;
            float _1539 = _719 * _719;
            _1547 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1534, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1539, 0.0199999995529651641845703125 + _1539, _1534)));
            break;
        } while(false);
        _1636 = _1547;
    }
    vec3 _1658 = ((_899 * _721) * _1031) + ((mix(_1636 * _1466, _1229.xyz * mix(1.0, _1466, clamp(_719 * 2.0, 0.0, 1.0)), vec3(_1229.w)) * ((_729 * _1479.x) + vec3(_1479.y * _1485))) * clamp((pow(_731 + _1031, exp2(((-16.0) * _719) - 1.0)) - 1.0) + _1031, 0.0, 1.0));
    vec3 _1668;
    if (surfaceGlow.w > 0.0)
    {
        _1668 = _1658 + (((_894 * surfaceGlow.w) * _721) * _1031);
    }
    else
    {
        _1668 = _1658;
    }
    vec3 _1671 = normalize(sunDirection);
    vec3 _2643;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1686;
        int _1690;
        float _2337;
        do
        {
            _1686 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1687 = dFdx(_1686);
            vec3 _1688 = dFdy(_1686);
            _1690 = shadowsEnabled;
            if (_1690 == 0)
            {
                _2337 = 0.0;
                break;
            }
            float _1694 = dot(_309, _1671);
            if (_1694 <= 0.0)
            {
                _2337 = 1.0;
                break;
            }
            if (_1686.z > 1.0)
            {
                _2337 = 0.0;
                break;
            }
            float _1705 = 1.0 - (32.0 * shadowTexel);
            vec2 _1709 = _1686.xy - vec2(0.5);
            vec2 _1714 = abs((_1709 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1718 = max(_1714.x, _1714.y) * 2.0;
            bool _1725;
            if (_1718 >= _1705)
            {
                _1725 = shadowCount > 1;
            }
            else
            {
                _1725 = false;
            }
            float _1739;
            if (_1725)
            {
                vec2 _1734 = abs((_1709 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1739 = max(_1734.x, _1734.y) * 2.0;
            }
            else
            {
                _1739 = _1718;
            }
            bool _1747;
            if (_1739 >= _1705)
            {
                _1747 = shadowCount > 2;
            }
            else
            {
                _1747 = false;
            }
            float _1761;
            if (_1747)
            {
                vec2 _1756 = abs((_1709 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1761 = max(_1756.x, _1756.y) * 2.0;
            }
            else
            {
                _1761 = _1739;
            }
            bool _1769;
            if (_1761 >= _1705)
            {
                _1769 = shadowCount > 3;
            }
            else
            {
                _1769 = false;
            }
            float _1783;
            if (_1769)
            {
                vec2 _1778 = abs((_1709 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1783 = max(_1778.x, _1778.y) * 2.0;
            }
            else
            {
                _1783 = _1761;
            }
            int _1784 = _1769 ? 3 : (_1747 ? 2 : int(_1725));
            if (_1783 >= _1705)
            {
                _2337 = 0.0;
                break;
            }
            float _1793 = _1687.x;
            float _1794 = _1688.y;
            float _1796 = _1687.y;
            float _1797 = _1688.x;
            float _1800 = _1687.z;
            float _1802 = _1688.z;
            float _1818 = min(max(sqrt(1.0 - min(_1694 * _1694, 1.0)) / _1694, ((length(vec2((_1800 * _1794) - (_1796 * _1802), (_1793 * _1802) - (_1800 * _1797))) / max(abs((_1793 * _1794) - (_1796 * _1797)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1822 = bvec3(abs(_1671.y) > 0.9900000095367431640625);
            vec3 _1825 = normalize(cross(vec3(_1822.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1822.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1822.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _1671));
            vec2 _1833 = (vec2(dot(_309, _1825), dot(_309, cross(_1671, _1825))) * 1.5) * clamp(_1818 * 0.25, 0.0, 1.0);
            float _2190;
            if (softShadows != 0)
            {
                float _2189;
                do
                {
                    vec2 _1984 = vec2(float(_1784 - 2 * (_1784 / 2)), float(_1784 / 2));
                    vec2 _1991 = vec3(((_1709 * shadowAreas[_1784].x) + vec2(0.5)) + shadowAreas[_1784].yz, _1686.z).xy + (_1833 * shadowTexel);
                    float _1992 = _1686.z - ((shadowTexelDepth / shadowAreas[_1784].x) * (1.0 + (2.5 * _1818)));
                    vec3 _1995 = vec3(_1991, _1992);
                    float _1998 = tan(sunSize);
                    float _2005 = max(min(9.5 / max(_1998 * shadowAreas[_1784].x, 9.9999999747524270787835121154785e-07), _1992 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _2008 = ((_2005 * _1998) * shadowAreas[_1784].x) * shadowTexel;
                    float _2012 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _2016 = (((_1818 * _2008) / shadowTexel) * shadowTexelDepth) / shadowAreas[_1784].x;
                    vec2 _2020 = _1984 + _1995.xy;
                    float _2028;
                    _2028 = 1.0 - textureLod(shadowMap, vec3(_2020 * shadowSpace, _1992), 0.0);
                    for (int _2031 = 0; _2031 < 8; )
                    {
                        float _2035 = float(_2031);
                        float _2038 = (_2035 * 2.3999631404876708984375) + (_2012 * 6.283185482025146484375);
                        vec2 _2045 = vec2(cos(_2038), sin(_2038)) * sqrt((_2035 + 0.5) * 0.125);
                        float _2049 = (-_2016) * length(_2045);
                        _2028 += (1.0 - textureLod(shadowMap, vec3((_2020 + vec3(_2045 * _2008, _2049).xy) * shadowSpace, _1992 + min(_2049, 0.0)), 0.0));
                        _2031++;
                        continue;
                    }
                    bool _2067;
                    if (_2028 >= 0.00999999977648258209228515625)
                    {
                        _2067 = _2028 > 8.9899997711181640625;
                    }
                    else
                    {
                        _2067 = true;
                    }
                    if (_2067)
                    {
                        _2189 = float(_2028 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _2072 = _1687.xy;
                    vec2 _2075 = _1688.xy;
                    vec2 _2078 = abs(_2072 * shadowAreas[_1784].x) + abs(_2075 * shadowAreas[_1784].x);
                    float _2085 = min(1.0, (10.0 * shadowTexel) / max(max(_2078.x, _2078.y), 1.0000000116860974230803549289703e-07));
                    float _2087;
                    _2087 = 0.0;
                    float _2088;
                    for (int _2090 = 0; _2090 < 8; _2087 = _2088, _2090++)
                    {
                        float _2096 = float(_2090);
                        float _2097 = _2096 * 2.3999631404876708984375;
                        float _2099 = _2097 + ((1.0 - _2012) * 6.283185482025146484375);
                        float _2105 = sqrt((_2096 + 0.5) * 0.125);
                        vec2 _2108 = ((vec2(cos(_2099), sin(_2099)) * _2105) * 0.5) * _2085;
                        float _2109 = _2108.x;
                        float _2112 = _2108.y;
                        vec3 _2123 = _1995 + vec3(((_2072 * _2109) * shadowAreas[_1784].x) + ((_2075 * _2112) * shadowAreas[_1784].x), min((_2109 * _1800) + (_2112 * _1802), 0.0));
                        float _2125 = _2097 + (_2012 * 6.283185482025146484375);
                        vec2 _2132 = (((vec2(cos(_2125), sin(_2125)) * _2105) * _1998) * shadowAreas[_1784].x) * shadowTexel;
                        float _2137;
                        float _2139;
                        _2137 = 1.0;
                        _2139 = 1.0;
                        float _2134 = 0.0;
                        int _2141 = 0;
                        for (; _2141 < (4 + min(softShadows, 0)); )
                        {
                            float _2151 = ((float(_2141) + 0.5) + (0.5 * _2012)) * 0.25;
                            float _2154 = ((_2005 - 1.0) * _2151) * _2151;
                            float _2135 = 1.0 + _2154;
                            vec2 _2155 = _2132 * _2135;
                            float _2157 = ((-1.0) - _2154) * shadowTexelDepth;
                            float _2158 = _2155.x;
                            vec2 _2164 = _1984 + _2123.xy;
                            float _2138 = textureLod(shadowMap, vec3((_2164 + vec3(_2158, _2155.y, _2157).xy) * shadowSpace, _2123.z + min(_2157, 0.0)), 0.0);
                            float _2173 = (-_2134) * shadowTexelDepth;
                            _2134 = _2135;
                            _2137 = _2138;
                            _2139 *= (1.0 - clamp(_2138 - textureLod(shadowMap, vec3((_2164 + vec3(_2158, _2155.y, _2173).xy) * shadowSpace, _2123.z + min(_2173, 0.0)), 0.0), 0.0, 1.0));
                            _2141++;
                            continue;
                        }
                        _2088 = _2087 + (_2139 * _2137);
                    }
                    _2189 = _2087 * 0.125;
                    break;
                } while(false);
                _2190 = _2189;
            }
            else
            {
                vec3 _1854 = vec3(_1687.xy * shadowAreas[_1784].x, _1800);
                vec3 _1859 = vec3(_1688.xy * shadowAreas[_1784].x, _1802);
                float _1869 = shadowTexel * 0.75;
                vec2 _1872 = vec3(((_1709 * shadowAreas[_1784].x) + vec2(0.5)) + shadowAreas[_1784].yz, _1686.z).xy + (_1833 * shadowTexel);
                float _1873 = _1686.z - ((shadowTexelDepth / shadowAreas[_1784].x) * (1.0 + (2.5 * _1818)));
                vec2 _1881 = abs(_1854.xy) + abs(_1859.xy);
                float _1885 = max(max(_1881.x, _1881.y), 1.0000000116860974230803549289703e-07);
                float _1888 = min(1.0, (10.0 * shadowTexel) / _1885);
                float _1889 = 0.560000002384185791015625 * _1888;
                vec3 _1890 = _1854 * _1889;
                float _1891 = 0.189999997615814208984375 * _1888;
                vec3 _1892 = _1854 * _1891;
                vec3 _1893 = _1859 * _1889;
                vec3 _1894 = _1859 * _1891;
                float _1896 = shadowTexel * (-0.75);
                vec3 _1898 = (_1892 + _1893) + vec3(_1896, _1896, 0.0);
                vec2 _1902 = vec2(float(_1784 - 2 * (_1784 / 2)), float(_1784 / 2)) + vec3(_1872, _1873).xy;
                vec3 _1915 = (_1890 - _1894) + vec3(_1869, _1896, 0.0);
                vec3 _1929 = (_1894 - _1890) + vec3(_1896, _1869, 0.0);
                vec3 _1943 = (vec3(_1869, _1869, 0.0) - _1892) - _1893;
                float _1956 = 2.5 * shadowTexel;
                _2190 = clamp(((((((textureLod(shadowMap, vec3((_1902 + _1898.xy) * shadowSpace, _1873 + min(_1898.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1902 + _1915.xy) * shadowSpace, _1873 + min(_1915.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1902 + _1929.xy) * shadowSpace, _1873 + min(_1929.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1902 + _1943.xy) * shadowSpace, _1873 + min(_1943.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1956 / clamp(1.5 * _1885, shadowTexel * 0.3125, _1956), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _2194 = clamp(((_1783 - _1705) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _2335;
            if (_2194 > 0.0)
            {
                int _2198 = _1784 + 1;
                float _2333;
                if (_2198 < shadowCount)
                {
                    vec3 _2219 = vec3(_1687.xy * shadowAreas[_2198].x, _1800);
                    vec3 _2224 = vec3(_1688.xy * shadowAreas[_2198].x, _1802);
                    float _2234 = shadowTexel * 0.75;
                    vec2 _2237 = vec3(((_1709 * shadowAreas[_2198].x) + vec2(0.5)) + shadowAreas[_2198].yz, _1686.z).xy + (_1833 * shadowTexel);
                    float _2238 = _1686.z - ((shadowTexelDepth / shadowAreas[_2198].x) * (1.0 + (2.5 * _1818)));
                    vec2 _2246 = abs(_2219.xy) + abs(_2224.xy);
                    float _2250 = max(max(_2246.x, _2246.y), 1.0000000116860974230803549289703e-07);
                    float _2253 = min(1.0, (10.0 * shadowTexel) / _2250);
                    float _2254 = 0.560000002384185791015625 * _2253;
                    vec3 _2255 = _2219 * _2254;
                    float _2256 = 0.189999997615814208984375 * _2253;
                    vec3 _2257 = _2219 * _2256;
                    vec3 _2258 = _2224 * _2254;
                    vec3 _2259 = _2224 * _2256;
                    float _2261 = shadowTexel * (-0.75);
                    vec3 _2263 = (_2257 + _2258) + vec3(_2261, _2261, 0.0);
                    vec2 _2267 = vec2(float(_2198 - 2 * (_2198 / 2)), float(_2198 / 2)) + vec3(_2237, _2238).xy;
                    vec3 _2280 = (_2255 - _2259) + vec3(_2234, _2261, 0.0);
                    vec3 _2294 = (_2259 - _2255) + vec3(_2261, _2234, 0.0);
                    vec3 _2308 = (vec3(_2234, _2234, 0.0) - _2257) - _2258;
                    float _2321 = 2.5 * shadowTexel;
                    _2333 = clamp(((((((textureLod(shadowMap, vec3((_2267 + _2263.xy) * shadowSpace, _2238 + min(_2263.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2267 + _2280.xy) * shadowSpace, _2238 + min(_2280.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2267 + _2294.xy) * shadowSpace, _2238 + min(_2294.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2267 + _2308.xy) * shadowSpace, _2238 + min(_2308.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2321 / clamp(1.5 * _2250, shadowTexel * 0.3125, _2321), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _2333 = 1.0;
                }
                _2335 = mix(_2190, _2333, _2194);
            }
            else
            {
                _2335 = _2190;
            }
            _2337 = 1.0 - _2335;
            break;
        } while(false);
        float _2338 = 1.0 - _2337;
        float _2379;
        if (softShadows != 0)
        {
            float _2355 = (0.02999999932944774627685546875 * _735) + 0.0199999995529651641845703125;
            bool _2358 = abs(dFdx(_735)) < _2355;
            float _2363 = float(abs(dFdy(_735)) < _2355);
            float _2374 = 2.0;
            float _2375 = 1.0;
            _2379 = ((_2338 + (float(_2358) * (_2338 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_2338))))) + (_2363 * (_2338 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_2338))))) / ((_2358 ? 2.0 : 1.0) + _2363);
        }
        else
        {
            _2379 = _2338;
        }
        bool _2420;
        if (_902)
        {
            bool _2388;
            if (_1690 != 0)
            {
                _2388 = shadowCount == 0;
            }
            else
            {
                _2388 = true;
            }
            bool _2394;
            if (!_2388)
            {
                _2394 = _1686.z > 1.0;
            }
            else
            {
                _2394 = true;
            }
            bool _2419;
            if (!_2394)
            {
                int _2400 = shadowCount - 1;
                vec2 _2409 = abs(((_1686.xy - vec2(0.5)) * shadowAreas[_2400].x) + shadowAreas[_2400].yz);
                _2419 = (max(_2409.x, _2409.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
            }
            else
            {
                _2419 = true;
            }
            _2420 = _2419;
        }
        else
        {
            _2420 = false;
        }
        float _2542;
        if (_2420)
        {
            float _2426 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2428;
            _2428 = 1.0;
            float _2429;
            int _2431 = 0;
            for (;;)
            {
                bool _2439;
                if (_2431 < 16)
                {
                    _2439 = _2431 < capsuleCount;
                }
                else
                {
                    _2439 = false;
                }
                if (_2439)
                {
                    vec3 _2444 = capsuleBodies[_2431].xyz - pass_TEXCOORD0;
                    vec3 _2448 = _2444 - (_1671 * clamp(dot(_2444, _1671), 0.0, 10000.0));
                    if (dot(_2448, _2448) > (capsuleParts[_2431].z * capsuleParts[_2431].z))
                    {
                        _2429 = _2428;
                        int _2432 = _2431 + 1;
                        _2428 = _2429;
                        _2431 = _2432;
                        continue;
                    }
                    int _2458 = int(capsuleParts[_2431].x);
                    int _2461 = int(capsuleParts[_2431].y);
                    float _2463;
                    _2463 = _2428;
                    float _2464;
                    int _2466 = _2458;
                    for (;;)
                    {
                        bool _2475;
                        if (_2466 < (_2458 + _2461))
                        {
                            _2475 = _2466 < 96;
                        }
                        else
                        {
                            _2475 = false;
                        }
                        if (_2475)
                        {
                            float _2540;
                            do
                            {
                                vec3 _2483 = capsuleFrom[_2466].xyz - pass_TEXCOORD0;
                                vec3 _2487 = capsuleTo[_2466].xyz - capsuleFrom[_2466].xyz;
                                float _2489 = max(dot(_2487, _2487), 9.9999999392252902907785028219223e-09);
                                float _2490 = dot(_1671, _2487);
                                float _2492 = dot(_2487, _2483);
                                float _2494 = _2489 - (_2490 * _2490);
                                vec3 _2499 = _2483 + (_2487 * clamp((-_2492) / _2489, 0.0, 1.0));
                                if (dot(_2499, _2499) < ((2.25 * capsuleFrom[_2466].w) * capsuleFrom[_2466].w))
                                {
                                    _2540 = 1.0;
                                    break;
                                }
                                float _2515;
                                if (_2494 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2515 = clamp(((dot(_1671, _2483) * _2489) - (_2490 * _2492)) / _2494, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2515 = 0.0;
                                }
                                vec3 _2521 = _2483 + (_2487 * clamp(((_2490 * _2515) - _2492) / _2489, 0.0, 1.0));
                                float _2523 = clamp(dot(_1671, _2521), 0.0, 10000.0);
                                float _2524 = max(_2523, capsuleFrom[_2466].w);
                                float _2528 = length(_2521 - (_1671 * _2523)) / _2524;
                                float _2529 = capsuleFrom[_2466].w / _2524;
                                _2540 = 1.0 - clamp((min(_2528 + _2529, _2426) - max(_2528 - _2529, -_2426)) / (2.0 * _2426), 0.0, 1.0);
                                break;
                            } while(false);
                            _2464 = _2463 * _2540;
                            _2463 = _2464;
                            _2466++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2429 = _2463;
                    int _2432 = _2431 + 1;
                    _2428 = _2429;
                    _2431 = _2432;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2542 = _2379 * _2428;
        }
        else
        {
            _2542 = _2379;
        }
        float _2587;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2587 = 1.0;
                break;
            }
            vec2 _2564 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2566 = abs(_2564 - vec2(0.5));
            _2587 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2564, 0.0).x, clamp((0.5 - max(_2566.x, _2566.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _2589 = dot(_630, _1671);
        float _2590 = clamp(_2589, 0.0, 1.0);
        vec3 _2592 = normalize(_1671 + _692);
        float _2594 = clamp(dot(_630, _2592), 0.0, 1.0);
        float _2597 = _719 * _719;
        float _2598 = _2597 * _2597;
        float _2602 = (((_2594 * _2598) - _2594) * _2594) + 1.0;
        float _2604 = _2597 / clamp(_2597, 0.0, 1.0);
        float _2610 = 1.0 - _2598;
        _2643 = _1668 + ((((sunColor * _2590) * (_721 + ((_729 + ((vec3(_1485) - _729) * pow(1.0 - clamp(dot(_692, _2592), 0.0, 1.0), 5.0))) * min((((_2598 / (_2602 * _2602)) * _2604) * _2604) * (0.5 / max((_2590 * sqrt(((_731 * _731) * _2610) + _2598)) + (_731 * sqrt(((_2590 * _2590) * _2610) + _2598)), 9.9999997473787516355514526367188e-05)), 64.0)))) + ((sunColor * _721) * (surfaceGlow.w * clamp(-_2589, 0.0, 1.0)))) * (_2542 * _2587));
    }
    else
    {
        _2643 = _1668;
    }
    vec3 _2645;
    _2645 = _2643;
    vec3 _2646;
    int _2648 = 0;
    for (;;)
    {
        bool _2658;
        if (_2648 < 32)
        {
            _2658 = _2648 < lightCount;
        }
        else
        {
            _2658 = false;
        }
        if (_2658)
        {
            int _2670 = int(lightColor[_2648].w);
            int _2671 = _2670 & 3;
            int _2674 = ((_2670 >> 2) & 15) - 1;
            bvec3 _2685 = bvec3((_2670 & 64) != 0);
            vec3 _2686 = vec3(_2685.x ? vec3(0.0).x : _721.x, _2685.y ? vec3(0.0).y : _721.y, _2685.z ? vec3(0.0).z : _721.z);
            vec3 _3157;
            do
            {
                if (_2671 == 2)
                {
                    vec3 _2940;
                    do
                    {
                        vec3 _2694 = lightPlace[_2648].xyz - pass_TEXCOORD0;
                        float _2695 = dot(_2694, lightAim[_2648].xyz);
                        float _2697 = dot(_2694, _2694);
                        bool _2703;
                        if ((-_2695) > 0.0)
                        {
                            _2703 = _2697 > (lightPlace[_2648].w * lightPlace[_2648].w);
                        }
                        else
                        {
                            _2703 = true;
                        }
                        if (_2703)
                        {
                            _2940 = vec3(0.0);
                            break;
                        }
                        vec3 _2710 = normalize(cross(lightAim[_2648].xyz, lightSide[_2648].xyz)) * lightSide[_2648].w;
                        vec3 _2711 = lightPlace[_2648].xyz - lightSide[_2648].xyz;
                        vec3 _2714 = normalize((_2711 - _2710) - pass_TEXCOORD0);
                        vec3 _2715 = lightPlace[_2648].xyz + lightSide[_2648].xyz;
                        vec3 _2718 = normalize((_2715 - _2710) - pass_TEXCOORD0);
                        vec3 _2721 = normalize((_2715 + _2710) - pass_TEXCOORD0);
                        vec3 _2724 = normalize((_2711 + _2710) - pass_TEXCOORD0);
                        float _2726 = dot(_2714, _2718);
                        float _2727 = abs(_2726);
                        float _2735 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2727)) * _2727)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2727) * _2727));
                        float _2746;
                        if (_2726 > 0.0)
                        {
                            _2746 = _2735;
                        }
                        else
                        {
                            _2746 = (0.5 * inversesqrt(max(1.0 - (_2726 * _2726), 1.0000000116860974230803549289703e-07))) - _2735;
                        }
                        float _2749 = dot(_2718, _2721);
                        float _2750 = abs(_2749);
                        float _2758 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2750)) * _2750)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2750) * _2750));
                        float _2769;
                        if (_2749 > 0.0)
                        {
                            _2769 = _2758;
                        }
                        else
                        {
                            _2769 = (0.5 * inversesqrt(max(1.0 - (_2749 * _2749), 1.0000000116860974230803549289703e-07))) - _2758;
                        }
                        float _2773 = dot(_2721, _2724);
                        float _2774 = abs(_2773);
                        float _2782 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2774)) * _2774)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2774) * _2774));
                        float _2793;
                        if (_2773 > 0.0)
                        {
                            _2793 = _2782;
                        }
                        else
                        {
                            _2793 = (0.5 * inversesqrt(max(1.0 - (_2773 * _2773), 1.0000000116860974230803549289703e-07))) - _2782;
                        }
                        float _2797 = dot(_2724, _2714);
                        float _2798 = abs(_2797);
                        float _2806 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2798)) * _2798)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2798) * _2798));
                        float _2817;
                        if (_2797 > 0.0)
                        {
                            _2817 = _2806;
                        }
                        else
                        {
                            _2817 = (0.5 * inversesqrt(max(1.0 - (_2797 * _2797), 1.0000000116860974230803549289703e-07))) - _2806;
                        }
                        vec3 _2819 = (((cross(_2714, _2718) * _2746) + (cross(_2718, _2721) * _2769)) + (cross(_2721, _2724) * _2793)) + (cross(_2724, _2714) * _2817);
                        vec3 _2826;
                        if (dot(_2819, _2694) < 0.0)
                        {
                            _2826 = -_2819;
                        }
                        else
                        {
                            _2826 = _2819;
                        }
                        float _2827 = length(_2826);
                        float _2835 = _2697 / (lightPlace[_2648].w * lightPlace[_2648].w);
                        float _2838 = clamp(1.0 - (_2835 * _2835), 0.0, 1.0);
                        float _2841 = (4.0 * length(lightSide[_2648].xyz)) * lightSide[_2648].w;
                        float _2848 = dot(_1033, lightAim[_2648].xyz);
                        float _2855;
                        if (_2848 < (-0.001000000047497451305389404296875))
                        {
                            _2855 = _2695 / _2848;
                        }
                        else
                        {
                            _2855 = sqrt(_2697);
                        }
                        vec3 _2858 = (pass_TEXCOORD0 + (_1033 * _2855)) - lightPlace[_2648].xyz;
                        vec3 _2873 = ((lightPlace[_2648].xyz + (lightSide[_2648].xyz * clamp(dot(_2858, lightSide[_2648].xyz) / max(dot(lightSide[_2648].xyz, lightSide[_2648].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_2710 * clamp(dot(_2858, _2710) / max(dot(_2710, _2710), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _2875 = max(length(_2873), 0.001000000047497451305389404296875);
                        vec3 _2877 = vec3(_2875);
                        vec3 _2885 = _2873 / _2877;
                        float _2892 = clamp(dot(_630, _2885), 0.0, 1.0);
                        vec3 _2894 = normalize(_2885 + _692);
                        float _2896 = clamp(dot(_630, _2894), 0.0, 1.0);
                        float _2899 = _719 * _719;
                        float _2900 = _2899 * _2899;
                        float _2904 = (((_2896 * _2900) - _2896) * _2896) + 1.0;
                        float _2907 = _2899 / clamp(_2899 + clamp((sqrt(_2841) * 0.25) / _2875, 0.0, 1.0), 0.0, 1.0);
                        float _2913 = 1.0 - _2900;
                        vec3 _2938 = (((((_2686 * lightColor[_2648].xyz) * max(((_2827 * _2827) + dot(_630, _2826)) / (_2827 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_2841, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_2648].xyz * clamp(dot((-_2873) / _2877, lightAim[_2648].xyz), 0.0, 1.0)) / vec3(max(_2875 * _2875, 0.00999999977648258209228515625))) * _2892) * ((_729 + ((vec3(_1485) - _729) * pow(1.0 - clamp(dot(_692, _2894), 0.0, 1.0), 5.0))) * min((((_2900 / (_2904 * _2904)) * _2907) * _2907) * (0.5 / max((_2892 * sqrt(((_731 * _731) * _2913) + _2900)) + (_731 * sqrt(((_2892 * _2892) * _2913) + _2900)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _2838;
                        _2940 = _2938 * _2838;
                        break;
                    } while(false);
                    _3157 = _2940;
                    break;
                }
                vec3 _2941 = lightPlace[_2648].xyz - pass_TEXCOORD0;
                float _2942 = dot(_2941, _2941);
                bool _2943 = _2671 == 3;
                float _2950;
                if (_2943)
                {
                    _2950 = max(length(lightSide[_2648].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _2950 = 0.0;
                }
                float _2951 = lightPlace[_2648].w + _2950;
                if (_2942 > (_2951 * _2951))
                {
                    _3157 = vec3(0.0);
                    break;
                }
                vec3 _3002;
                float _3003;
                vec3 _3004;
                if (_2943)
                {
                    vec3 _2960 = lightSide[_2648].xyz / vec3(_2950);
                    float _2961 = dot(_2941, _2960);
                    float _2968 = max(sqrt(max(_2942 - (_2961 * _2961), 0.0)), max(lightAim[_2648].w, 0.0500000007450580596923828125));
                    vec3 _2972 = lightPlace[_2648].xyz + (_2960 * clamp(-_2961, -_2950, _2950));
                    vec3 _2973 = _2972 - pass_TEXCOORD0;
                    float _2989 = dot(lightSide[_2648].xyz, _1033);
                    _3002 = lightPlace[_2648].xyz + (lightSide[_2648].xyz * clamp(((dot(_1033, _2941) * _2989) - dot(_2941, lightSide[_2648].xyz)) / max(dot(lightSide[_2648].xyz, lightSide[_2648].xyz) - (_2989 * _2989), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _3003 = ((atan((_2950 + _2961) / _2968) + atan((_2950 - _2961) / _2968)) / ((2.0 * _2950) * _2968)) * max(dot(_2973, _2973), max(lightAim[_2648].w * lightAim[_2648].w, 0.00999999977648258209228515625));
                    _3004 = _2972;
                }
                else
                {
                    _3002 = lightPlace[_2648].xyz;
                    _3003 = 1.0;
                    _3004 = lightPlace[_2648].xyz;
                }
                vec3 _3005 = _3004 - pass_TEXCOORD0;
                float _3006 = dot(_3005, _3005);
                float _3008 = _3006 / (lightPlace[_2648].w * lightPlace[_2648].w);
                float _3011 = clamp(1.0 - (_3008 * _3008), 0.0, 1.0);
                vec3 _3018 = (lightColor[_2648].xyz * ((_3011 * _3011) / max(_3006, max(lightAim[_2648].w * lightAim[_2648].w, 0.00999999977648258209228515625)))) * _3003;
                vec3 _3021 = _3005 * inversesqrt(max(_3006, 9.9999999747524270787835121154785e-07));
                vec3 _3034;
                if (_2671 == 1)
                {
                    float _3031 = clamp((dot(-_3021, lightAim[_2648].xyz) - lightSide[_2648].x) * lightSide[_2648].y, 0.0, 1.0);
                    _3034 = _3018 * (_3031 * _3031);
                }
                else
                {
                    _3034 = _3018;
                }
                bool _3039;
                if (lightAim[_2648].w <= 0.0)
                {
                    _3039 = _2671 != 3;
                }
                else
                {
                    _3039 = false;
                }
                if (_3039)
                {
                    float _3043 = clamp(dot(_630, _3021), 0.0, 1.0);
                    vec3 _3045 = normalize(_3021 + _692);
                    float _3047 = clamp(dot(_630, _3045), 0.0, 1.0);
                    float _3050 = _719 * _719;
                    float _3051 = _3050 * _3050;
                    float _3055 = (((_3047 * _3051) - _3047) * _3047) + 1.0;
                    float _3057 = _3050 / clamp(_3050, 0.0, 1.0);
                    float _3063 = 1.0 - _3051;
                    _3157 = (_3034 * _3043) * (_2686 + ((_729 + ((vec3(_1485) - _729) * pow(1.0 - clamp(dot(_692, _3045), 0.0, 1.0), 5.0))) * min((((_3051 / (_3055 * _3055)) * _3057) * _3057) * (0.5 / max((_3043 * sqrt(((_731 * _731) * _3063) + _3051)) + (_731 * sqrt(((_3043 * _3043) * _3063) + _3051)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _3088 = _3002 - pass_TEXCOORD0;
                vec3 _3091 = (_1033 * dot(_3088, _1033)) - _3088;
                vec3 _3098 = _3088 + (_3091 * clamp(lightAim[_2648].w * inversesqrt(max(dot(_3091, _3091), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _3100 = max(length(_3098), 0.001000000047497451305389404296875);
                vec3 _3106 = _3098 / vec3(_3100);
                float _3111 = clamp(dot(_630, _3106), 0.0, 1.0);
                vec3 _3113 = normalize(_3106 + _692);
                float _3115 = clamp(dot(_630, _3113), 0.0, 1.0);
                float _3118 = _719 * _719;
                float _3119 = _3118 * _3118;
                float _3123 = (((_3115 * _3119) - _3115) * _3115) + 1.0;
                float _3126 = _3118 / clamp(_3118 + clamp((lightAim[_2648].w * 0.5) / _3100, 0.0, 1.0), 0.0, 1.0);
                float _3132 = 1.0 - _3119;
                _3157 = ((_3034 * clamp(dot(_630, _3021), 0.0, 1.0)) * _2686) + ((_3034 * _3111) * ((_729 + ((vec3(_1485) - _729) * pow(1.0 - clamp(dot(_692, _3113), 0.0, 1.0), 5.0))) * min((((_3119 / (_3123 * _3123)) * _3126) * _3126) * (0.5 / max((_3111 * sqrt(((_731 * _731) * _3132) + _3119)) + (_731 * sqrt(((_3111 * _3111) * _3132) + _3119)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _3164;
            if (_2674 >= 0)
            {
                _3164 = any(greaterThan(_3157, _2645 * 0.00999999977648258209228515625));
            }
            else
            {
                _3164 = false;
            }
            vec3 _3479;
            if (_3164)
            {
                float _3477;
                do
                {
                    vec3 _3304 = pass_TEXCOORD0 - lightPlace[_2648].xyz;
                    float _3313 = ((2.0 * lightShadowPlace[_2674].w) * length(_3304)) / (lightShadowPlace[_2674].z / lightShadowTexel);
                    vec3 _3323 = _3304 + ((_630 * _3313) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_630, -normalize(_3304)), 0.0, 1.0)))));
                    bool _3329;
                    if (_2671 != 0)
                    {
                        _3329 = _2671 == 3;
                    }
                    else
                    {
                        _3329 = true;
                    }
                    vec3 _3407;
                    vec2 _3408;
                    if (_3329)
                    {
                        int _3398;
                        vec3 _3399;
                        do
                        {
                            vec3 _3347 = abs(_3323);
                            float _3348 = _3347.x;
                            float _3349 = _3347.y;
                            bool _3355;
                            if (_3348 >= _3349)
                            {
                                _3355 = _3348 >= _3347.z;
                            }
                            else
                            {
                                _3355 = false;
                            }
                            if (_3355)
                            {
                                bool _3359 = _3323.x > 0.0;
                                float _3367;
                                if (_3359)
                                {
                                    _3367 = _3323.z;
                                }
                                else
                                {
                                    _3367 = -_3323.z;
                                }
                                _3398 = _3359 ? 0 : 1;
                                _3399 = vec3(_3367, _3323.y, _3348);
                                break;
                            }
                            float _3370 = _3347.z;
                            if (_3349 >= _3370)
                            {
                                bool _3375 = _3323.y > 0.0;
                                float _3383;
                                if (_3375)
                                {
                                    _3383 = _3323.x;
                                }
                                else
                                {
                                    _3383 = -_3323.x;
                                }
                                _3398 = _3375 ? 2 : 3;
                                _3399 = vec3(_3383, _3323.z, _3349);
                                break;
                            }
                            bool _3387 = _3323.z > 0.0;
                            float _3395;
                            if (_3387)
                            {
                                _3395 = -_3323.x;
                            }
                            else
                            {
                                _3395 = _3323.x;
                            }
                            _3398 = _3387 ? 4 : 5;
                            _3399 = vec3(_3395, _3323.y, _3370);
                            break;
                        } while(false);
                        _3407 = _3399;
                        _3408 = lightShadowPlace[_2674].xy + (vec2(float(_3398 - 3 * (_3398 / 3)), float(_3398 / 3)) * lightShadowPlace[_2674].z);
                    }
                    else
                    {
                        bvec3 _3336 = bvec3(abs(lightAim[_2648].y) > 0.9900000095367431640625);
                        vec3 _3339 = normalize(cross(lightAim[_2648].xyz, vec3(_3336.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _3336.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _3336.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _3407 = vec3(dot(_3323, _3339), dot(_3323, cross(_3339, lightAim[_2648].xyz)), dot(_3323, lightAim[_2648].xyz));
                        _3408 = lightShadowPlace[_2674].xy;
                    }
                    if (_3407.z <= 0.0500000007450580596923828125)
                    {
                        _3477 = 1.0;
                        break;
                    }
                    vec2 _3418 = ((_3407.xy / vec2(_3407.z * lightShadowPlace[_2674].w)) * 0.5) + vec2(0.5);
                    bool _3426;
                    if (!any(lessThan(_3418, vec2(0.0))))
                    {
                        _3426 = any(greaterThan(_3418, vec2(1.0)));
                    }
                    else
                    {
                        _3426 = true;
                    }
                    if (_3426)
                    {
                        _3477 = 1.0;
                        break;
                    }
                    float _3436 = (lightPlace[_2648].w / (lightPlace[_2648].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_3407.z - (_3313 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _3437 = vec2(lightShadowTexel);
                    vec2 _3438 = _3408 + _3437;
                    vec2 _3441 = (_3408 + vec2(lightShadowPlace[_2674].z)) - _3437;
                    vec2 _3443 = _3408 + (_3418 * lightShadowPlace[_2674].z);
                    float _3444 = lightShadowTexel * 1.7000000476837158203125;
                    float _3452;
                    _3452 = textureLod(lightShadowMap, vec3(clamp(_3443, _3438, _3441), _3436), 0.0) * 1.5;
                    for (int _3455 = 0; _3455 < 8; )
                    {
                        float _3461 = (float(_3455) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _3452 += textureLod(lightShadowMap, vec3(clamp(_3443 + ((vec2(cos(_3461), sin(_3461)) * (((_3455 - 2 * (_3455 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _3444), _3438, _3441), _3436), 0.0);
                        _3455++;
                        continue;
                    }
                    _3477 = _3452 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _3479 = _3157 * _3477;
            }
            else
            {
                bool _3173;
                if ((_2670 >= 128) ? _902 : false)
                {
                    _3173 = any(greaterThan(_3157, vec3(0.0)));
                }
                else
                {
                    _3173 = false;
                }
                vec3 _3299;
                if (_3173)
                {
                    vec3 _3176 = lightPlace[_2648].xyz - pass_TEXCOORD0;
                    float _3178 = max(length(_3176), 0.001000000047497451305389404296875);
                    vec3 _3180 = _3176 / vec3(_3178);
                    float _3183 = max(max(lightAim[_2648].w, 0.0199999995529651641845703125) / _3178, 0.00200000009499490261077880859375);
                    float _3185;
                    _3185 = 1.0;
                    float _3186;
                    int _3188 = 0;
                    for (;;)
                    {
                        bool _3196;
                        if (_3188 < 16)
                        {
                            _3196 = _3188 < capsuleCount;
                        }
                        else
                        {
                            _3196 = false;
                        }
                        if (_3196)
                        {
                            vec3 _3201 = capsuleBodies[_3188].xyz - pass_TEXCOORD0;
                            vec3 _3205 = _3201 - (_3180 * clamp(dot(_3201, _3180), 0.0, _3178));
                            if (dot(_3205, _3205) > (capsuleParts[_3188].z * capsuleParts[_3188].z))
                            {
                                _3186 = _3185;
                                int _3189 = _3188 + 1;
                                _3185 = _3186;
                                _3188 = _3189;
                                continue;
                            }
                            int _3215 = int(capsuleParts[_3188].x);
                            int _3218 = int(capsuleParts[_3188].y);
                            float _3220;
                            _3220 = _3185;
                            float _3221;
                            int _3223 = _3215;
                            for (;;)
                            {
                                bool _3232;
                                if (_3223 < (_3215 + _3218))
                                {
                                    _3232 = _3223 < 96;
                                }
                                else
                                {
                                    _3232 = false;
                                }
                                if (_3232)
                                {
                                    float _3297;
                                    do
                                    {
                                        vec3 _3240 = capsuleFrom[_3223].xyz - pass_TEXCOORD0;
                                        vec3 _3244 = capsuleTo[_3223].xyz - capsuleFrom[_3223].xyz;
                                        float _3246 = max(dot(_3244, _3244), 9.9999999392252902907785028219223e-09);
                                        float _3247 = dot(_3180, _3244);
                                        float _3249 = dot(_3244, _3240);
                                        float _3251 = _3246 - (_3247 * _3247);
                                        vec3 _3256 = _3240 + (_3244 * clamp((-_3249) / _3246, 0.0, 1.0));
                                        if (dot(_3256, _3256) < ((2.25 * capsuleFrom[_3223].w) * capsuleFrom[_3223].w))
                                        {
                                            _3297 = 1.0;
                                            break;
                                        }
                                        float _3272;
                                        if (_3251 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _3272 = clamp(((dot(_3180, _3240) * _3246) - (_3247 * _3249)) / _3251, 0.0, _3178);
                                        }
                                        else
                                        {
                                            _3272 = 0.0;
                                        }
                                        vec3 _3278 = _3240 + (_3244 * clamp(((_3247 * _3272) - _3249) / _3246, 0.0, 1.0));
                                        float _3280 = clamp(dot(_3180, _3278), 0.0, _3178);
                                        float _3281 = max(_3280, capsuleFrom[_3223].w);
                                        float _3285 = length(_3278 - (_3180 * _3280)) / _3281;
                                        float _3286 = capsuleFrom[_3223].w / _3281;
                                        _3297 = 1.0 - clamp((min(_3285 + _3286, _3183) - max(_3285 - _3286, -_3183)) / (2.0 * _3183), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _3221 = _3220 * _3297;
                                    _3220 = _3221;
                                    _3223++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _3186 = _3220;
                            int _3189 = _3188 + 1;
                            _3185 = _3186;
                            _3188 = _3189;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _3299 = _3157 * _3185;
                }
                else
                {
                    _3299 = _3157;
                }
                _3479 = _3299;
            }
            _2646 = _2645 + _3479;
            _2645 = _2646;
            _2648++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _3498;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _3491 = texture(texture5, pass_TEXCOORD1).xyz;
        _3498 = surfaceGlow.xyz * (_3491 * ((_3491 * ((_3491 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _3498 = surfaceGlow.xyz;
    }
    vec3 _3502 = (_2645 + _3498) * exposure;
    vec3 _3574;
    do
    {
        if (airHides.y <= 0.0)
        {
            _3574 = _3502;
            break;
        }
        float _3511 = max(length(_732), 0.001000000047497451305389404296875);
        float _3513 = dot(_732, sunDirection) / _3511;
        float _3516 = airAhead * airAhead;
        float _3522 = inversesqrt(max((1.0 + _3516) - ((2.0 * airAhead) * _3513), 9.9999997473787516355514526367188e-05));
        float _3551 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _3554 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _3555 = _3554 - _3551;
        float _3569;
        if (abs(_3555) > 0.001000000047497451305389404296875)
        {
            _3569 = (exp(-_3551) - exp(-_3554)) / _3555;
        }
        else
        {
            _3569 = exp(-_3551);
        }
        _3574 = mix(((airEven * (1.0 + (_3513 * _3513))) + (airForward * ((((1.0 - _3516) * _3522) * _3522) * _3522))) + airAround, _3502, exp((-airHides) * (_3511 * _3569)));
        break;
    } while(false);
    vec3 _3612;
    if (isUnbounded != 0)
    {
        _3612 = _3574;
    }
    else
    {
        vec3 _3611;
        do
        {
            float _3587 = max(_3574.x, max(_3574.y, _3574.z));
            if (_3587 < 0.7599999904632568359375)
            {
                _3611 = _3574;
                break;
            }
            float _3593 = 1.0 - (0.0576000027358531951904296875 / (_3587 + (-0.519999980926513671875)));
            _3611 = mix(mix(vec3(_3593), (_3574 * _3593) / vec3(_3587), vec3(1.0 / ((0.1500000059604644775390625 * (_3587 - _3593)) + 1.0))), mix(_3574, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_3574, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _3574)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _3612 = _3611;
    }
    bool _3617;
    vec3 _3635;
    do
    {
        _3617 = mistAhead.w <= 0.0;
        if (_3617)
        {
            _3635 = viewPos;
            break;
        }
        vec3 _3622 = pass_TEXCOORD0 - mistEye;
        _3635 = mistEye + (_3622 * min(1.0 / max(dot(_3622, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _3707;
    do
    {
        if (fogThickness <= 0.0)
        {
            _3707 = _3612;
            break;
        }
        vec3 _3643 = pass_TEXCOORD0 - _3635;
        float _3648 = sqrt(dot(_3643, _3643) * dot(sunDirection.xz, sunDirection.xz));
        float _3657;
        if (_3648 > 9.9999997473787516355514526367188e-05)
        {
            _3657 = clamp(dot(_3643.xz, sunDirection.xz) / _3648, 0.0, 1.0);
        }
        else
        {
            _3657 = 0.0;
        }
        float _3684 = max((_3635.y - fogFloor) * fogThinning, -4.0);
        float _3687 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _3688 = _3687 - _3684;
        float _3702;
        if (abs(_3688) > 0.001000000047497451305389404296875)
        {
            _3702 = (exp(-_3684) - exp(-_3687)) / _3688;
        }
        else
        {
            _3702 = exp(-_3684);
        }
        _3707 = mix(mix(fogColor, fogSunColor, vec3(_3657)) + (fogGlow * pow(clamp(dot(normalize(_3643), sunDirection), 0.0, 1.0), 12.0)), _3612, vec3(exp(((-fogThickness) * length(_3643)) * _3702)));
        break;
    } while(false);
    vec3 _3841;
    do
    {
        if (_3617)
        {
            _3841 = _3707;
            break;
        }
        vec3 _3714 = pass_TEXCOORD0 - mistEye;
        float _3718 = dot(_3714, mistAhead.xyz);
        vec2 _3732 = vec2(0.5) + ((vec2(dot(_3714, mistAcross.xyz), dot(_3714, mistUpward.xyz)) * 0.5) / vec2(max(_3718, 9.9999997473787516355514526367188e-05)));
        float _3740 = sqrt(clamp(_3718 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _3743 = floor(_3740 + (-0.5));
        float _3744 = (_3740 - 1.0) - _3743;
        float _3745 = _3743 - 1.0;
        vec4 _3770;
        do
        {
            if (_3745 < 0.0)
            {
                _3770 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3760 = mistTile.xy * 0.5;
            _3770 = textureLod(mistMap, (vec2(_3745 - mistTile.z * trunc(_3745 / mistTile.z), floor(_3745 / mistTile.z)) + clamp(_3732, _3760, vec2(1.0) - _3760)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3771 = 0.5 - _3744;
        float _3777 = min(_3743 + 1.0, mistUpward.w - 1.0);
        vec4 _3802;
        do
        {
            if (_3777 < 0.0)
            {
                _3802 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3792 = mistTile.xy * 0.5;
            _3802 = textureLod(mistMap, (vec2(_3777 - mistTile.z * trunc(_3777 / mistTile.z), floor(_3777 / mistTile.z)) + clamp(_3732, _3792, vec2(1.0) - _3792)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3803 = 0.5 + _3744;
        vec4 _3831;
        do
        {
            if (_3743 < 0.0)
            {
                _3831 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3821 = mistTile.xy * 0.5;
            _3831 = textureLod(mistMap, (vec2(_3743 - mistTile.z * trunc(_3743 / mistTile.z), floor(_3743 / mistTile.z)) + clamp(_3732, _3821, vec2(1.0) - _3821)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _3836 = ((_3770 * ((0.5 * _3771) * _3771)) + (_3831 * (0.75 - (_3744 * _3744)))) + (_3802 * ((0.5 * _3803) * _3803));
        _3841 = (_3707 * _3836.w) + _3836.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_3841, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
