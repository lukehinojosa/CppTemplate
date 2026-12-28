// Made from lit_plain_mist_rooms_capsules_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. e7a557970ea61c4e
vec3 _246;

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
    vec3 _266 = normalize(pass_TEXCOORD3);
    vec3 _267 = dFdx(pass_TEXCOORD0);
    vec3 _268 = dFdy(pass_TEXCOORD0);
    vec2 _272 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _274 = _267.xz * paintLook.x;
    vec2 _276 = _268.xz * paintLook.x;
    float _277 = _266.x;
    float _279 = _266.z;
    bool _281 = abs(_277) > abs(_279);
    vec2 _287;
    if (_281)
    {
        _287 = pass_TEXCOORD0.zy;
    }
    else
    {
        _287 = pass_TEXCOORD0.xy;
    }
    vec2 _288 = _287 * paintLook.x;
    vec2 _294;
    if (_281)
    {
        _294 = _267.zy;
    }
    else
    {
        _294 = _267.xy;
    }
    vec2 _295 = _294 * paintLook.x;
    vec2 _301;
    if (_281)
    {
        _301 = _268.zy;
    }
    else
    {
        _301 = _268.xy;
    }
    vec2 _302 = _301 * paintLook.x;
    float _303 = _266.y;
    float _304 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _303);
    float _305 = 1.0 - _304;
    float _306 = _272.x;
    float _308 = _272.y;
    vec2 _315 = vec2((_306 * 0.800000011920928955078125) - (_308 * 0.60000002384185791015625), (_306 * 0.60000002384185791015625) + (_308 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _316 = _274.x;
    float _318 = _274.y;
    vec2 _325 = vec2((_316 * 0.800000011920928955078125) - (_318 * 0.60000002384185791015625), (_316 * 0.60000002384185791015625) + (_318 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _326 = _276.x;
    float _328 = _276.y;
    vec2 _335 = vec2((_326 * 0.800000011920928955078125) - (_328 * 0.60000002384185791015625), (_326 * 0.60000002384185791015625) + (_328 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _257[5];
    _257[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _257[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _257[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _257[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _257[0] = clamp((((1.0 - _257[1]) - _257[2]) - _257[3]) - _257[4], 0.0, 1.0);
    float _363;
    _363 = 0.0;
    vec4 _258[5];
    vec3 _259[5];
    float _364;
    for (int _366 = 0; _366 < 5; _363 = _364, _366++)
    {
        _258[_366] = vec4(0.0);
        _259[_366] = vec3(0.0);
        if (_257[_366] > 0.0040000001899898052215576171875)
        {
            vec4 _417;
            if (_305 < 1.0)
            {
                vec4 _416;
                do
                {
                    if (_366 == 0)
                    {
                        _416 = textureGrad(texture0, _272, _274, _276);
                        break;
                    }
                    if (_366 == 1)
                    {
                        _416 = textureGrad(texture1, _272, _274, _276);
                        break;
                    }
                    if (_366 == 2)
                    {
                        _416 = textureGrad(texture2, _272, _274, _276);
                        break;
                    }
                    if (_366 == 3)
                    {
                        _416 = textureGrad(texture3, _272, _274, _276);
                        break;
                    }
                    _416 = textureGrad(texture4, _272, _274, _276);
                    break;
                } while(false);
                _417 = _416;
            }
            else
            {
                _417 = vec4(0.0);
            }
            vec4 _457;
            if (_305 > 0.0)
            {
                vec4 _456;
                do
                {
                    if (_366 == 0)
                    {
                        _456 = textureGrad(texture0, _288, _295, _302);
                        break;
                    }
                    if (_366 == 1)
                    {
                        _456 = textureGrad(texture1, _288, _295, _302);
                        break;
                    }
                    if (_366 == 2)
                    {
                        _456 = textureGrad(texture2, _288, _295, _302);
                        break;
                    }
                    if (_366 == 3)
                    {
                        _456 = textureGrad(texture3, _288, _295, _302);
                        break;
                    }
                    _456 = textureGrad(texture4, _288, _295, _302);
                    break;
                } while(false);
                _457 = _456;
            }
            else
            {
                _457 = vec4(0.0);
            }
            _258[_366] = mix(_417, _457, vec4(_305));
            vec4 _494;
            do
            {
                if (_366 == 0)
                {
                    _494 = textureGrad(texture0, _315, _325, _335);
                    break;
                }
                if (_366 == 1)
                {
                    _494 = textureGrad(texture1, _315, _325, _335);
                    break;
                }
                if (_366 == 2)
                {
                    _494 = textureGrad(texture2, _315, _325, _335);
                    break;
                }
                if (_366 == 3)
                {
                    _494 = textureGrad(texture3, _315, _325, _335);
                    break;
                }
                _494 = textureGrad(texture4, _315, _325, _335);
                break;
            } while(false);
            _258[_366].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _494.z));
            vec2 _505 = ((_417.xy * 2.0) - vec2(1.0)) * (_304 * 2.0);
            vec2 _510 = ((_457.xy * 2.0) - vec2(1.0)) * (_305 * 2.0);
            vec3 _523;
            if (_281)
            {
                _523 = vec3(0.0, _510.yx);
            }
            else
            {
                _523 = vec3(_510, 0.0);
            }
            _259[_366] = vec3(_505.x, 0.0, _505.y) + _523;
            _364 = max(_363, _258[_366].w + (_257[_366] * 1.60000002384185791015625));
        }
        else
        {
            _364 = _363;
        }
    }
    vec2 _532;
    vec3 _535;
    vec3 _537;
    float _539;
    _532 = vec2(0.0);
    _535 = vec3(0.0);
    _537 = vec3(0.0);
    _539 = 0.0;
    vec2 _533;
    vec3 _536;
    vec3 _538;
    float _540;
    for (int _541 = 0; _541 < 5; _532 = _533, _535 = _536, _537 = _538, _539 = _540, _541++)
    {
        float _560;
        if (_257[_541] > 0.0040000001899898052215576171875)
        {
            _560 = max(((_258[_541].w + (_257[_541] * 1.60000002384185791015625)) - _363) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _560 = 0.0;
        }
        _536 = _535 + (paintLayers[_541].xyz * ((_258[_541].z * 2.0) * _560));
        _538 = _537 + (_259[_541] * _560);
        _533 = _532 + (vec2(paintLayers[_541].w, _258[_541].w) * _560);
        _540 = _539 + _560;
    }
    float _578 = max(_539, 9.9999997473787516355514526367188e-05);
    float _581 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _582 = vec3(_578);
    float _584 = 1.0 - _581;
    vec3 _587 = normalize(_266 - ((_537 / _582) * _584));
    float _605;
    if (_257[0] > 0.0040000001899898052215576171875)
    {
        _605 = 0.5 + _258[0].z;
    }
    else
    {
        _605 = 1.0;
    }
    vec3 _607;
    _607 = vec3(0.0);
    for (int _610 = 0; _610 < 5; )
    {
        _607 += (max((pow(max(paintLayers[_610].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _257[_610]);
        _610++;
        continue;
    }
    vec3 _635 = clamp((pass_TEXCOORD2.xyz - (_607 * _584)) / vec3(max(_581, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _643 = mix(_535 / _582, (_635 * ((_635 * ((_635 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _605, vec3(_581));
    vec3 _649 = normalize(viewPos - pass_TEXCOORD0);
    float _662;
    if ((surfaceMaps & 1) != 0)
    {
        _662 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _662 = surfaceNumbers.x;
    }
    float _663 = clamp(mix(_532.x / _578, 1.0, _581), 0.07999999821186065673828125, 1.0);
    vec3 _664 = dFdx(_587);
    vec3 _665 = dFdy(_587);
    float _670 = _663 * _663;
    float _676 = sqrt(sqrt(clamp((_670 * _670) + min(0.25 * (dot(_664, _664) + dot(_665, _665)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _678 = _643 * (1.0 - _662);
    vec3 _686 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _643, vec3(_662)) * _584;
    vec3 _691 = normalize(sunDirection);
    float _692 = _676 * _676;
    float _693 = max(_692, 0.02999999932944774627685546875);
    vec3 _694 = _587 * _587;
    float _700 = _694.x;
    float _707 = _694.y;
    float _715 = _694.z;
    vec3 _718 = (((ambientCube[int(_587.x < 0.0)] * _700) + (ambientCube[(_587.y < 0.0) ? 3 : 2] * _707)) + (ambientCube[(_587.z < 0.0) ? 5 : 4] * _715)).xyz;
    float _763;
    vec3 _764;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _727 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _732 = _266 * _266;
        vec3 _757 = ((_727 * _727) * bakedRange) * clamp(_718 / max((((ambientCube[int(_277 < 0.0)] * _732.x) + (ambientCube[(_303 < 0.0) ? 3 : 2] * _732.y)) + (ambientCube[(_279 < 0.0) ? 5 : 4] * _732.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _763 = clamp(dot(_757, vec3(0.333000004291534423828125)) / max(dot(_718, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _764 = _757;
    }
    else
    {
        _763 = 1.0;
        _764 = _718;
    }
    vec3 _773 = -_587;
    vec3 _794 = (((ambientCube[int(_773.x < 0.0)] * _700) + (ambientCube[(_773.y < 0.0) ? 3 : 2] * _707)) + (ambientCube[(_773.z < 0.0) ? 5 : 4] * _715)).xyz;
    vec3 _801 = reflect(-_649, _587);
    vec4 _803 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _676) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _804 = _803.x;
    vec2 _814 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_804 * _804, exp2((-9.27999973297119140625) * max(dot(_587, _649), 0.001000000047497451305389404296875))) * _804) + _803.y)) + _803.zw;
    float _825;
    _825 = 0.0;
    float _826;
    int _828 = 0;
    for (;;)
    {
        bool _838;
        if (_828 < 16)
        {
            _838 = _828 < capsuleCount;
        }
        else
        {
            _838 = false;
        }
        if (_838)
        {
            vec3 _843 = capsuleBodies[_828].xyz - pass_TEXCOORD0;
            if (dot(_843, _843) > (capsuleBodies[_828].w * capsuleBodies[_828].w))
            {
                _826 = _825;
                int _829 = _828 + 1;
                _825 = _826;
                _828 = _829;
                continue;
            }
            int _853 = int(capsuleParts[_828].x);
            int _856 = int(capsuleParts[_828].y);
            float _858;
            _858 = _825;
            float _859;
            int _861 = _853;
            for (;;)
            {
                bool _870;
                if (_861 < (_853 + _856))
                {
                    _870 = _861 < 96;
                }
                else
                {
                    _870 = false;
                }
                if (_870)
                {
                    vec3 _880 = ((capsuleFrom[_861].xyz + capsuleTo[_861].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_880, _880) < (capsuleTo[_861].w * capsuleTo[_861].w))
                    {
                        vec3 _889 = capsuleFrom[_861].xyz - pass_TEXCOORD0;
                        vec3 _890 = capsuleTo[_861].xyz - pass_TEXCOORD0;
                        vec3 _891 = _890 - _889;
                        float _893 = max(dot(_891, _891), 9.9999999392252902907785028219223e-09);
                        float _896 = (-dot(_889, _891)) / _893;
                        vec3 _899 = _889 + (_891 * clamp(_896, 0.0, 1.0));
                        float _901 = max(length(_899), capsuleFrom[_861].w);
                        float _906 = inversesqrt(_893);
                        vec3 _907 = _891 * _906;
                        float _909 = max(length(_889), capsuleFrom[_861].w);
                        float _911 = max(length(_890), capsuleFrom[_861].w);
                        float _937 = capsuleTo[_861].w - ((0.5 * _893) * _906);
                        _859 = _858 + ((clamp((((dot(_587, _889) / _909) + (dot(_587, _890) / _911)) + ((2.0 * dot(_587, _899)) / _901)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _901) * _901) / max(_937 * _937, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_861].w * capsuleFrom[_861].w) / (_901 * _901)) + (((0.6366198062896728515625 * capsuleFrom[_861].w) / max(length(_889 + (_891 * _896)), capsuleFrom[_861].w)) * abs((dot(_890, _907) / _911) - (dot(_889, _907) / _909)))));
                    }
                    else
                    {
                        _859 = _858;
                    }
                    _858 = _859;
                    _861++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _826 = _858;
            int _829 = _828 + 1;
            _825 = _826;
            _828 = _829;
            continue;
        }
        else
        {
            break;
        }
    }
    float _951 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _532.y / _578)), 1.0, _581) * exp(-_825);
    vec3 _1150;
    do
    {
        vec3 _1097;
        bool _1098;
        int _956 = 0;
        for (;;)
        {
            bool _967;
            if (_956 < 4)
            {
                _967 = _956 < roomCount;
            }
            else
            {
                _967 = false;
            }
            if (_967)
            {
                bool _983;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_956].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _983 = all(lessThan(pass_TEXCOORD0, roomHigh[_956].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _983 = false;
                }
                if (_983)
                {
                    float _990 = _801.x;
                    float _997;
                    if (_990 < 0.0)
                    {
                        _997 = min(_990, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _997 = max(_990, 9.9999997473787516355514526367188e-06);
                    }
                    float _998 = _801.y;
                    float _1005;
                    if (_998 < 0.0)
                    {
                        _1005 = min(_998, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1005 = max(_998, 9.9999997473787516355514526367188e-06);
                    }
                    float _1006 = _801.z;
                    float _1013;
                    if (_1006 < 0.0)
                    {
                        _1013 = min(_1006, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1013 = max(_1006, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1014 = vec3(_997, _1005, _1013);
                    vec3 _1022 = max((roomLow[_956].xyz - pass_TEXCOORD0) / _1014, (roomHigh[_956].xyz - pass_TEXCOORD0) / _1014);
                    vec3 _1035 = normalize((pass_TEXCOORD0 + (_1014 * max(min(_1022.x, min(_1022.y, _1022.z)), 0.0))) - roomPlace[_956].xyz);
                    float _1039 = exp2(-floor((clamp((_676 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1045 = reflectionSize * _1039;
                    vec3 _1055 = _1035 / vec3((abs(_1035.x) + abs(_1035.y)) + abs(_1035.z));
                    vec2 _1073;
                    if (_1055.y >= 0.0)
                    {
                        _1073 = _1055.xz;
                    }
                    else
                    {
                        _1073 = (vec2(1.0) - abs(_1055.zx)) * vec2((_1055.x < 0.0) ? (-1.0) : 1.0, (_1055.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1097 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1039), float(_956)) + ((((((_1073 * 0.5) + vec2(0.5)) * (_1045 - 2.0)) + vec2(1.0)) / vec2(_1045)) * _1039)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _763, clamp(_676 * 2.0, 0.0, 1.0));
                    _1098 = true;
                    break;
                }
                _956++;
                continue;
            }
            else
            {
                _1097 = _246;
                _1098 = false;
                break;
            }
        }
        if (_1098)
        {
            _1150 = _1097;
            break;
        }
        vec3 _1148;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1107 = _801 * _801;
                _1148 = (((ambientCube[int(_801.x < 0.0)] * _1107.x) + (ambientCube[(_801.y < 0.0) ? 3 : 2] * _1107.y)) + (ambientCube[(_801.z < 0.0) ? 5 : 4] * _1107.z)).xyz;
                break;
            }
            float _1136 = _801.y;
            _1148 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1136, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _692, 0.0199999995529651641845703125 + _692, _1136)));
            break;
        } while(false);
        _1150 = _1148 * _763;
        break;
    } while(false);
    vec3 _1153 = ((((_764 * (1.0 + (surfaceMoreSky + (_581 * paintLook.z)))) + (_794 * (_581 * paintLook.w))) * _678) + (_1150 * ((_686 * _814.x) + vec3(_814.y * clamp(50.0 * _686.y, 0.0, 1.0))))) * _951;
    vec3 _1163;
    if (surfaceGlow.w > 0.0)
    {
        _1163 = _1153 + (((_794 * surfaceGlow.w) * _678) * _951);
    }
    else
    {
        _1163 = _1153;
    }
    vec3 _1653;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1178;
        int _1182;
        float _1409;
        do
        {
            _1178 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1179 = dFdx(_1178);
            vec3 _1180 = dFdy(_1178);
            _1182 = shadowsEnabled;
            if (_1182 == 0)
            {
                _1409 = 0.0;
                break;
            }
            float _1186 = dot(_266, _691);
            if (_1186 <= 0.0)
            {
                _1409 = 1.0;
                break;
            }
            if (_1178.z > 1.0)
            {
                _1409 = 0.0;
                break;
            }
            float _1197 = 1.0 - (32.0 * shadowTexel);
            vec2 _1201 = _1178.xy - vec2(0.5);
            vec2 _1206 = abs((_1201 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1210 = max(_1206.x, _1206.y) * 2.0;
            bool _1217;
            if (_1210 >= _1197)
            {
                _1217 = shadowCount > 1;
            }
            else
            {
                _1217 = false;
            }
            int _1218 = int(_1217);
            bool _1219 = false;
            bool _1220 = true;
            float _1236;
            if (!_1217)
            {
                _1236 = _1210;
            }
            else
            {
                vec2 _1231 = abs((_1201 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1236 = max(_1231.x, _1231.y) * 2.0;
            }
            if (_1236 >= _1197)
            {
                _1409 = 0.0;
                break;
            }
            float _1245 = _1179.x;
            float _1246 = _1180.y;
            float _1248 = _1179.y;
            float _1249 = _1180.x;
            float _1252 = _1179.z;
            float _1254 = _1180.z;
            vec3 _1284 = vec3(_1179.xy * shadowAreas[_1218].x, _1252);
            vec3 _1289 = vec3(_1180.xy * shadowAreas[_1218].x, _1254);
            int _1292 = 0;
            int _1293 = 0;
            float _1299 = shadowTexel * 0.75;
            float _1300 = _1178.z - ((shadowTexelDepth / shadowAreas[_1218].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_1186 * _1186, 1.0)) / _1186, ((length(vec2((_1252 * _1246) - (_1248 * _1254), (_1245 * _1254) - (_1252 * _1249))) / max(abs((_1245 * _1246) - (_1248 * _1249)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1306 = abs(_1284.xy) + abs(_1289.xy);
            float _1310 = max(max(_1306.x, _1306.y), 1.0000000116860974230803549289703e-07);
            float _1313 = min(1.0, (10.0 * shadowTexel) / _1310);
            float _1314 = 0.560000002384185791015625 * _1313;
            vec3 _1315 = _1284 * _1314;
            float _1316 = 0.189999997615814208984375 * _1313;
            vec3 _1317 = _1284 * _1316;
            vec3 _1318 = _1289 * _1314;
            vec3 _1319 = _1289 * _1316;
            float _1321 = shadowTexel * (-0.75);
            vec3 _1323 = (_1317 + _1318) + vec3(_1321, _1321, 0.0);
            vec2 _1327 = vec2(float(_1218 - 2 * (_1218 / 2)), 0.0) + vec3(((_1201 * shadowAreas[_1218].x) + vec2(0.5)) + shadowAreas[_1218].yz, _1300).xy;
            vec3 _1340 = (_1315 - _1319) + vec3(_1299, _1321, 0.0);
            vec3 _1354 = (_1319 - _1315) + vec3(_1321, _1299, 0.0);
            vec3 _1368 = (vec3(_1299, _1299, 0.0) - _1317) - _1318;
            float _1381 = 2.5 * shadowTexel;
            float _1392 = clamp(((((((textureLod(shadowMap, vec3((_1327 + _1323.xy) * shadowSpace, _1300 + min(_1323.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1327 + _1340.xy) * shadowSpace, _1300 + min(_1340.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1327 + _1354.xy) * shadowSpace, _1300 + min(_1354.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1327 + _1368.xy) * shadowSpace, _1300 + min(_1368.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1381 / clamp(1.5 * _1310, shadowTexel * 0.3125, _1381), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1393 = 2;
            int _1394 = 1;
            float _1408;
            if ((_1217 ? 2 : 1) < shadowCount)
            {
                _1408 = 1.0 - _1392;
            }
            else
            {
                _1408 = (1.0 - _1392) * clamp((_1197 - _1236) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1409 = _1408;
            break;
        } while(false);
        float _1410 = 1.0 - _1409;
        bool _1417;
        if (_1182 != 0)
        {
            _1417 = shadowCount == 0;
        }
        else
        {
            _1417 = true;
        }
        bool _1423;
        if (!_1417)
        {
            _1423 = _1178.z > 1.0;
        }
        else
        {
            _1423 = true;
        }
        bool _1448;
        if (!_1423)
        {
            int _1429 = shadowCount - 1;
            vec2 _1438 = abs(((_1178.xy - vec2(0.5)) * shadowAreas[_1429].x) + shadowAreas[_1429].yz);
            _1448 = (max(_1438.x, _1438.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1448 = true;
        }
        float _1572;
        if (_1448)
        {
            float _1454 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1456;
            _1456 = 1.0;
            float _1457;
            int _1459 = 0;
            for (;;)
            {
                bool _1469;
                if (_1459 < 16)
                {
                    _1469 = _1459 < capsuleCount;
                }
                else
                {
                    _1469 = false;
                }
                if (_1469)
                {
                    vec3 _1474 = capsuleBodies[_1459].xyz - pass_TEXCOORD0;
                    vec3 _1478 = _1474 - (_691 * clamp(dot(_1474, _691), 0.0, 10000.0));
                    if (dot(_1478, _1478) > (capsuleParts[_1459].z * capsuleParts[_1459].z))
                    {
                        _1457 = _1456;
                        int _1460 = _1459 + 1;
                        _1456 = _1457;
                        _1459 = _1460;
                        continue;
                    }
                    int _1488 = int(capsuleParts[_1459].x);
                    int _1491 = int(capsuleParts[_1459].y);
                    float _1493;
                    _1493 = _1456;
                    float _1494;
                    int _1496 = _1488;
                    for (;;)
                    {
                        bool _1505;
                        if (_1496 < (_1488 + _1491))
                        {
                            _1505 = _1496 < 96;
                        }
                        else
                        {
                            _1505 = false;
                        }
                        if (_1505)
                        {
                            float _1570;
                            do
                            {
                                vec3 _1513 = capsuleFrom[_1496].xyz - pass_TEXCOORD0;
                                vec3 _1517 = capsuleTo[_1496].xyz - capsuleFrom[_1496].xyz;
                                float _1519 = max(dot(_1517, _1517), 9.9999999392252902907785028219223e-09);
                                float _1520 = dot(_691, _1517);
                                float _1522 = dot(_1517, _1513);
                                float _1524 = _1519 - (_1520 * _1520);
                                vec3 _1529 = _1513 + (_1517 * clamp((-_1522) / _1519, 0.0, 1.0));
                                if (dot(_1529, _1529) < ((2.25 * capsuleFrom[_1496].w) * capsuleFrom[_1496].w))
                                {
                                    _1570 = 1.0;
                                    break;
                                }
                                float _1545;
                                if (_1524 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1545 = clamp(((dot(_691, _1513) * _1519) - (_1520 * _1522)) / _1524, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1545 = 0.0;
                                }
                                vec3 _1551 = _1513 + (_1517 * clamp(((_1520 * _1545) - _1522) / _1519, 0.0, 1.0));
                                float _1553 = clamp(dot(_691, _1551), 0.0, 10000.0);
                                float _1554 = max(_1553, capsuleFrom[_1496].w);
                                float _1558 = length(_1551 - (_691 * _1553)) / _1554;
                                float _1559 = capsuleFrom[_1496].w / _1554;
                                _1570 = 1.0 - clamp((min(_1558 + _1559, _1454) - max(_1558 - _1559, -_1454)) / (2.0 * _1454), 0.0, 1.0);
                                break;
                            } while(false);
                            _1494 = _1493 * _1570;
                            _1493 = _1494;
                            _1496++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1457 = _1493;
                    int _1460 = _1459 + 1;
                    _1456 = _1457;
                    _1459 = _1460;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1572 = _1410 * _1456;
        }
        else
        {
            _1572 = _1410;
        }
        float _1573 = dot(_587, _691);
        vec3 _1576 = normalize(_691 + _649);
        vec3 _1577 = cross(_587, _1576);
        float _1579 = clamp(dot(_691, _1576), 0.0, 1.0);
        float _1582 = clamp(dot(_587, _1576), 0.0, 1.0) * _693;
        float _1586 = _693 / (dot(_1577, _1577) + (_1582 * _1582));
        float _1649;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1649 = 1.0;
                break;
            }
            vec2 _1626 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1628 = abs(_1626 - vec2(0.5));
            _1649 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1626, 0.0).x, clamp((0.5 - max(_1628.x, _1628.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1653 = _1163 + ((((sunColor * clamp(_1573, 0.0, 1.0)) * (_678 + (_686 * min((_1586 * _1586) / (max(_1579 * _1579, 0.100000001490116119384765625) * ((_693 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _678) * (surfaceGlow.w * clamp(-_1573, 0.0, 1.0)))) * (_1572 * _1649));
    }
    else
    {
        _1653 = _1163;
    }
    vec3 _1655;
    _1655 = _1653;
    vec3 _1656;
    int _1658 = 0;
    for (;;)
    {
        bool _1668;
        if (_1658 < 32)
        {
            _1668 = _1658 < lightCount;
        }
        else
        {
            _1668 = false;
        }
        if (_1668)
        {
            vec3 _1673 = lightPlace[_1658].xyz - pass_TEXCOORD0;
            float _1674 = dot(_1673, _1673);
            float _1677 = lightPlace[_1658].w * lightPlace[_1658].w;
            if (_1674 < _1677)
            {
                int _1689 = int(lightColor[_1658].w) & 3;
                vec3 _1702;
                if (_1689 >= 2)
                {
                    _1702 = _1673 + (lightSide[_1658].xyz * clamp((-dot(_1673, lightSide[_1658].xyz)) / max(dot(lightSide[_1658].xyz, lightSide[_1658].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1702 = _1673;
                }
                float _1703 = dot(_1702, _1702);
                vec3 _1706 = _1702 * inversesqrt(max(_1703, 9.9999999747524270787835121154785e-07));
                float _1707 = _1674 / _1677;
                float _1710 = clamp(1.0 - (_1707 * _1707), 0.0, 1.0);
                float _1716 = (_1710 * _1710) / max(_1703, max(lightAim[_1658].w * lightAim[_1658].w, 0.00999999977648258209228515625));
                float _1740;
                if (_1689 == 1)
                {
                    float _1728 = clamp((dot(-_1706, lightAim[_1658].xyz) - lightSide[_1658].x) * lightSide[_1658].y, 0.0, 1.0);
                    _1740 = _1716 * (_1728 * _1728);
                }
                else
                {
                    float _1739;
                    if (_1689 == 2)
                    {
                        _1739 = _1716 * clamp(-dot(_1706, lightAim[_1658].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1739 = _1716;
                    }
                    _1740 = _1739;
                }
                bvec3 _1749 = bvec3((int(lightColor[_1658].w) & 64) != 0);
                vec3 _1754 = normalize(_1706 + _649);
                vec3 _1755 = cross(_587, _1754);
                float _1757 = clamp(dot(_1706, _1754), 0.0, 1.0);
                float _1760 = clamp(dot(_587, _1754), 0.0, 1.0) * _693;
                float _1764 = _693 / (dot(_1755, _1755) + (_1760 * _1760));
                vec3 _1776 = (min(lightColor[_1658].xyz * _1740, vec3(1000.0)) * clamp(dot(_587, _1706), 0.0, 1.0)) * (vec3(_1749.x ? vec3(0.0).x : _678.x, _1749.y ? vec3(0.0).y : _678.y, _1749.z ? vec3(0.0).z : _678.z) + (_686 * min((_1764 * _1764) / (max(_1757 * _1757, 0.100000001490116119384765625) * ((_693 * 4.0) + 2.0)), 64.0)));
                bool _1782;
                if (lightColor[_1658].w >= 128.0)
                {
                    _1782 = any(greaterThan(_1776, vec3(0.0)));
                }
                else
                {
                    _1782 = false;
                }
                vec3 _1911;
                if (_1782)
                {
                    float _1786 = max(length(_1673), 0.001000000047497451305389404296875);
                    vec3 _1788 = _1673 / vec3(_1786);
                    float _1793 = max(max(lightAim[_1658].w, 0.0199999995529651641845703125) / _1786, 0.00200000009499490261077880859375);
                    float _1795;
                    _1795 = 1.0;
                    float _1796;
                    int _1798 = 0;
                    for (;;)
                    {
                        bool _1808;
                        if (_1798 < 16)
                        {
                            _1808 = _1798 < capsuleCount;
                        }
                        else
                        {
                            _1808 = false;
                        }
                        if (_1808)
                        {
                            vec3 _1813 = capsuleBodies[_1798].xyz - pass_TEXCOORD0;
                            vec3 _1817 = _1813 - (_1788 * clamp(dot(_1813, _1788), 0.0, _1786));
                            if (dot(_1817, _1817) > (capsuleParts[_1798].z * capsuleParts[_1798].z))
                            {
                                _1796 = _1795;
                                int _1799 = _1798 + 1;
                                _1795 = _1796;
                                _1798 = _1799;
                                continue;
                            }
                            int _1827 = int(capsuleParts[_1798].x);
                            int _1830 = int(capsuleParts[_1798].y);
                            float _1832;
                            _1832 = _1795;
                            float _1833;
                            int _1835 = _1827;
                            for (;;)
                            {
                                bool _1844;
                                if (_1835 < (_1827 + _1830))
                                {
                                    _1844 = _1835 < 96;
                                }
                                else
                                {
                                    _1844 = false;
                                }
                                if (_1844)
                                {
                                    float _1909;
                                    do
                                    {
                                        vec3 _1852 = capsuleFrom[_1835].xyz - pass_TEXCOORD0;
                                        vec3 _1856 = capsuleTo[_1835].xyz - capsuleFrom[_1835].xyz;
                                        float _1858 = max(dot(_1856, _1856), 9.9999999392252902907785028219223e-09);
                                        float _1859 = dot(_1788, _1856);
                                        float _1861 = dot(_1856, _1852);
                                        float _1863 = _1858 - (_1859 * _1859);
                                        vec3 _1868 = _1852 + (_1856 * clamp((-_1861) / _1858, 0.0, 1.0));
                                        if (dot(_1868, _1868) < ((2.25 * capsuleFrom[_1835].w) * capsuleFrom[_1835].w))
                                        {
                                            _1909 = 1.0;
                                            break;
                                        }
                                        float _1884;
                                        if (_1863 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1884 = clamp(((dot(_1788, _1852) * _1858) - (_1859 * _1861)) / _1863, 0.0, _1786);
                                        }
                                        else
                                        {
                                            _1884 = 0.0;
                                        }
                                        vec3 _1890 = _1852 + (_1856 * clamp(((_1859 * _1884) - _1861) / _1858, 0.0, 1.0));
                                        float _1892 = clamp(dot(_1788, _1890), 0.0, _1786);
                                        float _1893 = max(_1892, capsuleFrom[_1835].w);
                                        float _1897 = length(_1890 - (_1788 * _1892)) / _1893;
                                        float _1898 = capsuleFrom[_1835].w / _1893;
                                        _1909 = 1.0 - clamp((min(_1897 + _1898, _1793) - max(_1897 - _1898, -_1793)) / (2.0 * _1793), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1833 = _1832 * _1909;
                                    _1832 = _1833;
                                    _1835++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1796 = _1832;
                            int _1799 = _1798 + 1;
                            _1795 = _1796;
                            _1798 = _1799;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1911 = _1776 * _1795;
                }
                else
                {
                    _1911 = _1776;
                }
                _1656 = _1655 + _1911;
            }
            else
            {
                _1656 = _1655;
            }
            _1655 = _1656;
            _1658++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1931;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1924 = texture(texture5, pass_TEXCOORD1).xyz;
        _1931 = surfaceGlow.xyz * (_1924 * ((_1924 * ((_1924 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1931 = surfaceGlow.xyz;
    }
    vec3 _1935 = (_1655 + _1931) * exposure;
    vec3 _2008;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2008 = _1935;
            break;
        }
        vec3 _1943 = pass_TEXCOORD0 - viewPos;
        float _1945 = max(length(_1943), 0.001000000047497451305389404296875);
        float _1947 = dot(_1943, sunDirection) / _1945;
        float _1950 = airAhead * airAhead;
        float _1956 = inversesqrt(max((1.0 + _1950) - ((2.0 * airAhead) * _1947), 9.9999997473787516355514526367188e-05));
        float _1985 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1988 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1989 = _1988 - _1985;
        float _2003;
        if (abs(_1989) > 0.001000000047497451305389404296875)
        {
            _2003 = (exp(-_1985) - exp(-_1988)) / _1989;
        }
        else
        {
            _2003 = exp(-_1985);
        }
        _2008 = mix(((airEven * (1.0 + (_1947 * _1947))) + (airForward * ((((1.0 - _1950) * _1956) * _1956) * _1956))) + airAround, _1935, exp((-airHides) * (_1945 * _2003)));
        break;
    } while(false);
    vec3 _2046;
    if (isUnbounded != 0)
    {
        _2046 = _2008;
    }
    else
    {
        vec3 _2045;
        do
        {
            float _2021 = max(_2008.x, max(_2008.y, _2008.z));
            if (_2021 < 0.7599999904632568359375)
            {
                _2045 = _2008;
                break;
            }
            float _2027 = 1.0 - (0.0576000027358531951904296875 / (_2021 + (-0.519999980926513671875)));
            _2045 = mix(mix(vec3(_2027), (_2008 * _2027) / vec3(_2021), vec3(1.0 / ((0.1500000059604644775390625 * (_2021 - _2027)) + 1.0))), mix(_2008, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2008, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2008)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2046 = _2045;
    }
    bool _2051;
    vec3 _2069;
    do
    {
        _2051 = mistAhead.w <= 0.0;
        if (_2051)
        {
            _2069 = viewPos;
            break;
        }
        vec3 _2056 = pass_TEXCOORD0 - mistEye;
        _2069 = mistEye + (_2056 * min(1.0 / max(dot(_2056, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2141;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2141 = _2046;
            break;
        }
        vec3 _2077 = pass_TEXCOORD0 - _2069;
        float _2082 = sqrt(dot(_2077, _2077) * dot(sunDirection.xz, sunDirection.xz));
        float _2091;
        if (_2082 > 9.9999997473787516355514526367188e-05)
        {
            _2091 = clamp(dot(_2077.xz, sunDirection.xz) / _2082, 0.0, 1.0);
        }
        else
        {
            _2091 = 0.0;
        }
        float _2118 = max((_2069.y - fogFloor) * fogThinning, -4.0);
        float _2121 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2122 = _2121 - _2118;
        float _2136;
        if (abs(_2122) > 0.001000000047497451305389404296875)
        {
            _2136 = (exp(-_2118) - exp(-_2121)) / _2122;
        }
        else
        {
            _2136 = exp(-_2118);
        }
        _2141 = mix(mix(fogColor, fogSunColor, vec3(_2091)) + (fogGlow * pow(clamp(dot(normalize(_2077), sunDirection), 0.0, 1.0), 12.0)), _2046, vec3(exp(((-fogThickness) * length(_2077)) * _2136)));
        break;
    } while(false);
    vec3 _2275;
    do
    {
        if (_2051)
        {
            _2275 = _2141;
            break;
        }
        vec3 _2148 = pass_TEXCOORD0 - mistEye;
        float _2152 = dot(_2148, mistAhead.xyz);
        vec2 _2166 = vec2(0.5) + ((vec2(dot(_2148, mistAcross.xyz), dot(_2148, mistUpward.xyz)) * 0.5) / vec2(max(_2152, 9.9999997473787516355514526367188e-05)));
        float _2174 = sqrt(clamp(_2152 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2177 = floor(_2174 + (-0.5));
        float _2178 = (_2174 - 1.0) - _2177;
        float _2179 = _2177 - 1.0;
        vec4 _2204;
        do
        {
            if (_2179 < 0.0)
            {
                _2204 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2194 = mistTile.xy * 0.5;
            _2204 = textureLod(mistMap, (vec2(_2179 - mistTile.z * trunc(_2179 / mistTile.z), floor(_2179 / mistTile.z)) + clamp(_2166, _2194, vec2(1.0) - _2194)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2205 = 0.5 - _2178;
        float _2211 = min(_2177 + 1.0, mistUpward.w - 1.0);
        vec4 _2236;
        do
        {
            if (_2211 < 0.0)
            {
                _2236 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2226 = mistTile.xy * 0.5;
            _2236 = textureLod(mistMap, (vec2(_2211 - mistTile.z * trunc(_2211 / mistTile.z), floor(_2211 / mistTile.z)) + clamp(_2166, _2226, vec2(1.0) - _2226)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2237 = 0.5 + _2178;
        vec4 _2265;
        do
        {
            if (_2177 < 0.0)
            {
                _2265 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2255 = mistTile.xy * 0.5;
            _2265 = textureLod(mistMap, (vec2(_2177 - mistTile.z * trunc(_2177 / mistTile.z), floor(_2177 / mistTile.z)) + clamp(_2166, _2255, vec2(1.0) - _2255)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2270 = ((_2204 * ((0.5 * _2205) * _2205)) + (_2265 * (0.75 - (_2178 * _2178)))) + (_2236 * ((0.5 * _2237) * _2237));
        _2275 = (_2141 * _2270.w) + _2270.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2275, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
