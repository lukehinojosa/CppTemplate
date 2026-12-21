// Made from lit_plain_rooms_capsules_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. c0138ea8ecc967b4
vec3 _216;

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
INSIDE in vec4 pass_TEXCOORD2;
INSIDE in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _235 = texture(texture0, pass_TEXCOORD1);
    vec4 _240 = (_235 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _241 = _240.w;
    if (_241 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _247 = _240.xyz;
    vec3 _252 = _247 * ((_247 * ((_247 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _257 = normalize(pass_TEXCOORD3);
    vec3 _261 = normalize(viewPos - pass_TEXCOORD0);
    float _274;
    if ((surfaceMaps & 1) != 0)
    {
        _274 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _274 = surfaceNumbers.x;
    }
    float _285;
    if ((surfaceMaps & 4) != 0)
    {
        _285 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _285 = surfaceNumbers.y;
    }
    float _295;
    if ((surfaceMaps & 8) != 0)
    {
        _295 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _295 = 1.0;
    }
    vec3 _347;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _310 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _311 = dFdx(pass_TEXCOORD0);
        vec2 _313 = dFdx(pass_TEXCOORD1);
        vec2 _314 = dFdy(pass_TEXCOORD1);
        vec3 _315 = cross(dFdy(pass_TEXCOORD0), _257);
        vec3 _316 = cross(_257, _311);
        vec3 _321 = (_315 * _313.x) + (_316 * _314.x);
        vec3 _326 = (_315 * _313.y) + (_316 * _314.y);
        float _335 = inversesqrt(max(max(dot(_321, _321), dot(_326, _326)), 9.9999996826552253889678874634872e-21)) * ((dot(_311, _315) < 0.0) ? (-1.0) : 1.0);
        _347 = normalize((((_321 * _335) * _310.x) - ((_326 * _335) * _310.y)) + (_257 * _310.z));
    }
    else
    {
        _347 = _257;
    }
    float _348 = clamp(_285, 0.07999999821186065673828125, 1.0);
    vec3 _349 = dFdx(_347);
    vec3 _350 = dFdy(_347);
    float _355 = _348 * _348;
    float _361 = sqrt(sqrt(clamp((_355 * _355) + min(0.25 * (dot(_349, _349) + dot(_350, _350)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _363 = _252 * (1.0 - _274);
    vec3 _365 = mix(vec3(0.039999999105930328369140625), _252, vec3(_274));
    vec3 _370 = normalize(sunDirection);
    float _371 = _361 * _361;
    float _372 = max(_371, 0.02999999932944774627685546875);
    vec3 _373 = _347 * _347;
    vec3 _397 = (((ambientCube[int(_347.x < 0.0)] * _373.x) + (ambientCube[(_347.y < 0.0) ? 3 : 2] * _373.y)) + (ambientCube[(_347.z < 0.0) ? 5 : 4] * _373.z)).xyz;
    float _445;
    vec3 _446;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _406 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _411 = _257 * _257;
        vec3 _439 = ((_406 * _406) * bakedRange) * clamp(_397 / max((((ambientCube[int(_257.x < 0.0)] * _411.x) + (ambientCube[(_257.y < 0.0) ? 3 : 2] * _411.y)) + (ambientCube[(_257.z < 0.0) ? 5 : 4] * _411.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _445 = clamp(dot(_439, vec3(0.333000004291534423828125)) / max(dot(_397, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _446 = _439;
    }
    else
    {
        _445 = 1.0;
        _446 = _397;
    }
    vec3 _448 = reflect(-_261, _347);
    vec4 _450 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _361) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _451 = _450.x;
    vec2 _461 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_451 * _451, exp2((-9.27999973297119140625) * max(dot(_347, _261), 0.001000000047497451305389404296875))) * _451) + _450.y)) + _450.zw;
    float _472;
    _472 = 0.0;
    float _473;
    int _475 = 0;
    for (;;)
    {
        bool _485;
        if (_475 < 16)
        {
            _485 = _475 < capsuleCount;
        }
        else
        {
            _485 = false;
        }
        if (_485)
        {
            vec3 _490 = capsuleBodies[_475].xyz - pass_TEXCOORD0;
            if (dot(_490, _490) > (capsuleBodies[_475].w * capsuleBodies[_475].w))
            {
                _473 = _472;
                int _476 = _475 + 1;
                _472 = _473;
                _475 = _476;
                continue;
            }
            int _500 = int(capsuleParts[_475].x);
            int _503 = int(capsuleParts[_475].y);
            float _505;
            _505 = _472;
            float _506;
            int _508 = _500;
            for (;;)
            {
                bool _517;
                if (_508 < (_500 + _503))
                {
                    _517 = _508 < 96;
                }
                else
                {
                    _517 = false;
                }
                if (_517)
                {
                    vec3 _527 = ((capsuleFrom[_508].xyz + capsuleTo[_508].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_527, _527) < (capsuleTo[_508].w * capsuleTo[_508].w))
                    {
                        vec3 _536 = capsuleFrom[_508].xyz - pass_TEXCOORD0;
                        vec3 _537 = capsuleTo[_508].xyz - pass_TEXCOORD0;
                        vec3 _538 = _537 - _536;
                        float _540 = max(dot(_538, _538), 9.9999999392252902907785028219223e-09);
                        float _543 = (-dot(_536, _538)) / _540;
                        vec3 _546 = _536 + (_538 * clamp(_543, 0.0, 1.0));
                        float _548 = max(length(_546), capsuleFrom[_508].w);
                        float _553 = inversesqrt(_540);
                        vec3 _554 = _538 * _553;
                        float _556 = max(length(_536), capsuleFrom[_508].w);
                        float _558 = max(length(_537), capsuleFrom[_508].w);
                        float _584 = capsuleTo[_508].w - ((0.5 * _540) * _553);
                        _506 = _505 + ((clamp((((dot(_347, _536) / _556) + (dot(_347, _537) / _558)) + ((2.0 * dot(_347, _546)) / _548)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _548) * _548) / max(_584 * _584, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_508].w * capsuleFrom[_508].w) / (_548 * _548)) + (((0.6366198062896728515625 * capsuleFrom[_508].w) / max(length(_536 + (_538 * _543)), capsuleFrom[_508].w)) * abs((dot(_537, _554) / _558) - (dot(_536, _554) / _556)))));
                    }
                    else
                    {
                        _506 = _505;
                    }
                    _505 = _506;
                    _508++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _473 = _505;
            int _476 = _475 + 1;
            _472 = _473;
            _475 = _476;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _797;
    do
    {
        vec3 _744;
        bool _745;
        int _603 = 0;
        for (;;)
        {
            bool _614;
            if (_603 < 4)
            {
                _614 = _603 < roomCount;
            }
            else
            {
                _614 = false;
            }
            if (_614)
            {
                bool _630;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_603].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _630 = all(lessThan(pass_TEXCOORD0, roomHigh[_603].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _630 = false;
                }
                if (_630)
                {
                    float _637 = _448.x;
                    float _644;
                    if (_637 < 0.0)
                    {
                        _644 = min(_637, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _644 = max(_637, 9.9999997473787516355514526367188e-06);
                    }
                    float _645 = _448.y;
                    float _652;
                    if (_645 < 0.0)
                    {
                        _652 = min(_645, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _652 = max(_645, 9.9999997473787516355514526367188e-06);
                    }
                    float _653 = _448.z;
                    float _660;
                    if (_653 < 0.0)
                    {
                        _660 = min(_653, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _660 = max(_653, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _661 = vec3(_644, _652, _660);
                    vec3 _669 = max((roomLow[_603].xyz - pass_TEXCOORD0) / _661, (roomHigh[_603].xyz - pass_TEXCOORD0) / _661);
                    vec3 _682 = normalize((pass_TEXCOORD0 + (_661 * max(min(_669.x, min(_669.y, _669.z)), 0.0))) - roomPlace[_603].xyz);
                    float _686 = exp2(-floor((clamp((_361 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _692 = reflectionSize * _686;
                    vec3 _702 = _682 / vec3((abs(_682.x) + abs(_682.y)) + abs(_682.z));
                    vec2 _720;
                    if (_702.y >= 0.0)
                    {
                        _720 = _702.xz;
                    }
                    else
                    {
                        _720 = (vec2(1.0) - abs(_702.zx)) * vec2((_702.x < 0.0) ? (-1.0) : 1.0, (_702.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _744 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _686), float(_603)) + ((((((_720 * 0.5) + vec2(0.5)) * (_692 - 2.0)) + vec2(1.0)) / vec2(_692)) * _686)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _445, clamp(_361 * 2.0, 0.0, 1.0));
                    _745 = true;
                    break;
                }
                _603++;
                continue;
            }
            else
            {
                _744 = _216;
                _745 = false;
                break;
            }
        }
        if (_745)
        {
            _797 = _744;
            break;
        }
        vec3 _795;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _754 = _448 * _448;
                _795 = (((ambientCube[int(_448.x < 0.0)] * _754.x) + (ambientCube[(_448.y < 0.0) ? 3 : 2] * _754.y)) + (ambientCube[(_448.z < 0.0) ? 5 : 4] * _754.z)).xyz;
                break;
            }
            float _783 = _448.y;
            _795 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_783, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _371, 0.0199999995529651641845703125 + _371, _783)));
            break;
        } while(false);
        _797 = _795 * _445;
        break;
    } while(false);
    vec3 _800 = ((_446 * _363) + (_797 * ((_365 * _461.x) + vec3(_461.y * clamp(50.0 * _365.y, 0.0, 1.0))))) * (_295 * exp(-_472));
    vec3 _1285;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _815;
        int _819;
        float _1046;
        do
        {
            _815 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _816 = dFdx(_815);
            vec3 _817 = dFdy(_815);
            _819 = shadowsEnabled;
            if (_819 == 0)
            {
                _1046 = 0.0;
                break;
            }
            float _823 = dot(_257, _370);
            if (_823 <= 0.0)
            {
                _1046 = 1.0;
                break;
            }
            if (_815.z > 1.0)
            {
                _1046 = 0.0;
                break;
            }
            float _834 = 1.0 - (32.0 * shadowTexel);
            vec2 _838 = _815.xy - vec2(0.5);
            vec2 _843 = abs((_838 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _847 = max(_843.x, _843.y) * 2.0;
            bool _854;
            if (_847 >= _834)
            {
                _854 = shadowCount > 1;
            }
            else
            {
                _854 = false;
            }
            int _855 = int(_854);
            bool _856 = false;
            bool _857 = true;
            float _873;
            if (!_854)
            {
                _873 = _847;
            }
            else
            {
                vec2 _868 = abs((_838 * shadowAreas[1].x) + shadowAreas[1].yz);
                _873 = max(_868.x, _868.y) * 2.0;
            }
            if (_873 >= _834)
            {
                _1046 = 0.0;
                break;
            }
            float _882 = _816.x;
            float _883 = _817.y;
            float _885 = _816.y;
            float _886 = _817.x;
            float _889 = _816.z;
            float _891 = _817.z;
            vec3 _921 = vec3(_816.xy * shadowAreas[_855].x, _889);
            vec3 _926 = vec3(_817.xy * shadowAreas[_855].x, _891);
            int _929 = 0;
            int _930 = 0;
            float _936 = shadowTexel * 0.75;
            float _937 = _815.z - ((shadowTexelDepth / shadowAreas[_855].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_823 * _823, 1.0)) / _823, ((length(vec2((_889 * _883) - (_885 * _891), (_882 * _891) - (_889 * _886))) / max(abs((_882 * _883) - (_885 * _886)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _943 = abs(_921.xy) + abs(_926.xy);
            float _947 = max(max(_943.x, _943.y), 1.0000000116860974230803549289703e-07);
            float _950 = min(1.0, (10.0 * shadowTexel) / _947);
            float _951 = 0.560000002384185791015625 * _950;
            vec3 _952 = _921 * _951;
            float _953 = 0.189999997615814208984375 * _950;
            vec3 _954 = _921 * _953;
            vec3 _955 = _926 * _951;
            vec3 _956 = _926 * _953;
            float _958 = shadowTexel * (-0.75);
            vec3 _960 = (_954 + _955) + vec3(_958, _958, 0.0);
            vec2 _964 = vec2(float(_855 - 2 * (_855 / 2)), 0.0) + vec3(((_838 * shadowAreas[_855].x) + vec2(0.5)) + shadowAreas[_855].yz, _937).xy;
            vec3 _977 = (_952 - _956) + vec3(_936, _958, 0.0);
            vec3 _991 = (_956 - _952) + vec3(_958, _936, 0.0);
            vec3 _1005 = (vec3(_936, _936, 0.0) - _954) - _955;
            float _1018 = 2.5 * shadowTexel;
            float _1029 = clamp(((((((textureLod(shadowMap, vec3((_964 + _960.xy) * shadowSpace, _937 + min(_960.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_964 + _977.xy) * shadowSpace, _937 + min(_977.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_964 + _991.xy) * shadowSpace, _937 + min(_991.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_964 + _1005.xy) * shadowSpace, _937 + min(_1005.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1018 / clamp(1.5 * _947, shadowTexel * 0.3125, _1018), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1030 = 2;
            int _1031 = 1;
            float _1045;
            if ((_854 ? 2 : 1) < shadowCount)
            {
                _1045 = 1.0 - _1029;
            }
            else
            {
                _1045 = (1.0 - _1029) * clamp((_834 - _873) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1046 = _1045;
            break;
        } while(false);
        float _1047 = 1.0 - _1046;
        bool _1054;
        if (_819 != 0)
        {
            _1054 = shadowCount == 0;
        }
        else
        {
            _1054 = true;
        }
        bool _1060;
        if (!_1054)
        {
            _1060 = _815.z > 1.0;
        }
        else
        {
            _1060 = true;
        }
        bool _1085;
        if (!_1060)
        {
            int _1066 = shadowCount - 1;
            vec2 _1075 = abs(((_815.xy - vec2(0.5)) * shadowAreas[_1066].x) + shadowAreas[_1066].yz);
            _1085 = (max(_1075.x, _1075.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1085 = true;
        }
        float _1209;
        if (_1085)
        {
            float _1091 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1093;
            _1093 = 1.0;
            float _1094;
            int _1096 = 0;
            for (;;)
            {
                bool _1106;
                if (_1096 < 16)
                {
                    _1106 = _1096 < capsuleCount;
                }
                else
                {
                    _1106 = false;
                }
                if (_1106)
                {
                    vec3 _1111 = capsuleBodies[_1096].xyz - pass_TEXCOORD0;
                    vec3 _1115 = _1111 - (_370 * clamp(dot(_1111, _370), 0.0, 10000.0));
                    if (dot(_1115, _1115) > (capsuleParts[_1096].z * capsuleParts[_1096].z))
                    {
                        _1094 = _1093;
                        int _1097 = _1096 + 1;
                        _1093 = _1094;
                        _1096 = _1097;
                        continue;
                    }
                    int _1125 = int(capsuleParts[_1096].x);
                    int _1128 = int(capsuleParts[_1096].y);
                    float _1130;
                    _1130 = _1093;
                    float _1131;
                    int _1133 = _1125;
                    for (;;)
                    {
                        bool _1142;
                        if (_1133 < (_1125 + _1128))
                        {
                            _1142 = _1133 < 96;
                        }
                        else
                        {
                            _1142 = false;
                        }
                        if (_1142)
                        {
                            float _1207;
                            do
                            {
                                vec3 _1150 = capsuleFrom[_1133].xyz - pass_TEXCOORD0;
                                vec3 _1154 = capsuleTo[_1133].xyz - capsuleFrom[_1133].xyz;
                                float _1156 = max(dot(_1154, _1154), 9.9999999392252902907785028219223e-09);
                                float _1157 = dot(_370, _1154);
                                float _1159 = dot(_1154, _1150);
                                float _1161 = _1156 - (_1157 * _1157);
                                vec3 _1166 = _1150 + (_1154 * clamp((-_1159) / _1156, 0.0, 1.0));
                                if (dot(_1166, _1166) < ((2.25 * capsuleFrom[_1133].w) * capsuleFrom[_1133].w))
                                {
                                    _1207 = 1.0;
                                    break;
                                }
                                float _1182;
                                if (_1161 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1182 = clamp(((dot(_370, _1150) * _1156) - (_1157 * _1159)) / _1161, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1182 = 0.0;
                                }
                                vec3 _1188 = _1150 + (_1154 * clamp(((_1157 * _1182) - _1159) / _1156, 0.0, 1.0));
                                float _1190 = clamp(dot(_370, _1188), 0.0, 10000.0);
                                float _1191 = max(_1190, capsuleFrom[_1133].w);
                                float _1195 = length(_1188 - (_370 * _1190)) / _1191;
                                float _1196 = capsuleFrom[_1133].w / _1191;
                                _1207 = 1.0 - clamp((min(_1195 + _1196, _1091) - max(_1195 - _1196, -_1091)) / (2.0 * _1091), 0.0, 1.0);
                                break;
                            } while(false);
                            _1131 = _1130 * _1207;
                            _1130 = _1131;
                            _1133++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1094 = _1130;
                    int _1097 = _1096 + 1;
                    _1093 = _1094;
                    _1096 = _1097;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1209 = _1047 * _1093;
        }
        else
        {
            _1209 = _1047;
        }
        vec3 _1213 = normalize(_370 + _261);
        vec3 _1214 = cross(_347, _1213);
        float _1216 = clamp(dot(_370, _1213), 0.0, 1.0);
        float _1219 = clamp(dot(_347, _1213), 0.0, 1.0) * _372;
        float _1223 = _372 / (dot(_1214, _1214) + (_1219 * _1219));
        float _1281;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1281 = 1.0;
                break;
            }
            vec2 _1258 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1260 = abs(_1258 - vec2(0.5));
            _1281 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1258, 0.0).x, clamp((0.5 - max(_1260.x, _1260.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1285 = _800 + (((sunColor * clamp(dot(_347, _370), 0.0, 1.0)) * (_363 + (_365 * min((_1223 * _1223) / (max(_1216 * _1216, 0.100000001490116119384765625) * ((_372 * 4.0) + 2.0)), 64.0)))) * (_1209 * _1281));
    }
    else
    {
        _1285 = _800;
    }
    vec3 _1287;
    _1287 = _1285;
    vec3 _1288;
    int _1290 = 0;
    for (;;)
    {
        bool _1300;
        if (_1290 < 32)
        {
            _1300 = _1290 < lightCount;
        }
        else
        {
            _1300 = false;
        }
        if (_1300)
        {
            vec3 _1305 = lightPlace[_1290].xyz - pass_TEXCOORD0;
            float _1306 = dot(_1305, _1305);
            float _1309 = lightPlace[_1290].w * lightPlace[_1290].w;
            if (_1306 < _1309)
            {
                int _1320 = int(lightColor[_1290].w);
                int _1321 = _1320 & 3;
                vec3 _1334;
                if (_1321 >= 2)
                {
                    _1334 = _1305 + (lightSide[_1290].xyz * clamp((-dot(_1305, lightSide[_1290].xyz)) / max(dot(lightSide[_1290].xyz, lightSide[_1290].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1334 = _1305;
                }
                float _1335 = dot(_1334, _1334);
                vec3 _1338 = _1334 * inversesqrt(max(_1335, 9.9999999747524270787835121154785e-07));
                float _1339 = _1306 / _1309;
                float _1342 = clamp(1.0 - (_1339 * _1339), 0.0, 1.0);
                float _1348 = (_1342 * _1342) / max(_1335, max(lightAim[_1290].w * lightAim[_1290].w, 0.00999999977648258209228515625));
                float _1372;
                if (_1321 == 1)
                {
                    float _1360 = clamp((dot(-_1338, lightAim[_1290].xyz) - lightSide[_1290].x) * lightSide[_1290].y, 0.0, 1.0);
                    _1372 = _1348 * (_1360 * _1360);
                }
                else
                {
                    float _1371;
                    if (_1321 == 2)
                    {
                        _1371 = _1348 * clamp(-dot(_1338, lightAim[_1290].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1371 = _1348;
                    }
                    _1372 = _1371;
                }
                bvec3 _1375 = bvec3((_1320 & 64) != 0);
                vec3 _1383 = normalize(_1338 + _261);
                vec3 _1384 = cross(_347, _1383);
                float _1386 = clamp(dot(_1338, _1383), 0.0, 1.0);
                float _1389 = clamp(dot(_347, _1383), 0.0, 1.0) * _372;
                float _1393 = _372 / (dot(_1384, _1384) + (_1389 * _1389));
                vec3 _1405 = (min(lightColor[_1290].xyz * _1372, vec3(1000.0)) * clamp(dot(_347, _1338), 0.0, 1.0)) * (vec3(_1375.x ? vec3(0.0).x : _363.x, _1375.y ? vec3(0.0).y : _363.y, _1375.z ? vec3(0.0).z : _363.z) + (_365 * min((_1393 * _1393) / (max(_1386 * _1386, 0.100000001490116119384765625) * ((_372 * 4.0) + 2.0)), 64.0)));
                bool _1413;
                if (lightColor[_1290].w >= 128.0)
                {
                    _1413 = any(greaterThan(_1405, vec3(0.0)));
                }
                else
                {
                    _1413 = false;
                }
                vec3 _1542;
                if (_1413)
                {
                    float _1417 = max(length(_1305), 0.001000000047497451305389404296875);
                    vec3 _1419 = _1305 / vec3(_1417);
                    float _1424 = max(max(lightAim[_1290].w, 0.0199999995529651641845703125) / _1417, 0.00200000009499490261077880859375);
                    float _1426;
                    _1426 = 1.0;
                    float _1427;
                    int _1429 = 0;
                    for (;;)
                    {
                        bool _1439;
                        if (_1429 < 16)
                        {
                            _1439 = _1429 < capsuleCount;
                        }
                        else
                        {
                            _1439 = false;
                        }
                        if (_1439)
                        {
                            vec3 _1444 = capsuleBodies[_1429].xyz - pass_TEXCOORD0;
                            vec3 _1448 = _1444 - (_1419 * clamp(dot(_1444, _1419), 0.0, _1417));
                            if (dot(_1448, _1448) > (capsuleParts[_1429].z * capsuleParts[_1429].z))
                            {
                                _1427 = _1426;
                                int _1430 = _1429 + 1;
                                _1426 = _1427;
                                _1429 = _1430;
                                continue;
                            }
                            int _1458 = int(capsuleParts[_1429].x);
                            int _1461 = int(capsuleParts[_1429].y);
                            float _1463;
                            _1463 = _1426;
                            float _1464;
                            int _1466 = _1458;
                            for (;;)
                            {
                                bool _1475;
                                if (_1466 < (_1458 + _1461))
                                {
                                    _1475 = _1466 < 96;
                                }
                                else
                                {
                                    _1475 = false;
                                }
                                if (_1475)
                                {
                                    float _1540;
                                    do
                                    {
                                        vec3 _1483 = capsuleFrom[_1466].xyz - pass_TEXCOORD0;
                                        vec3 _1487 = capsuleTo[_1466].xyz - capsuleFrom[_1466].xyz;
                                        float _1489 = max(dot(_1487, _1487), 9.9999999392252902907785028219223e-09);
                                        float _1490 = dot(_1419, _1487);
                                        float _1492 = dot(_1487, _1483);
                                        float _1494 = _1489 - (_1490 * _1490);
                                        vec3 _1499 = _1483 + (_1487 * clamp((-_1492) / _1489, 0.0, 1.0));
                                        if (dot(_1499, _1499) < ((2.25 * capsuleFrom[_1466].w) * capsuleFrom[_1466].w))
                                        {
                                            _1540 = 1.0;
                                            break;
                                        }
                                        float _1515;
                                        if (_1494 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1515 = clamp(((dot(_1419, _1483) * _1489) - (_1490 * _1492)) / _1494, 0.0, _1417);
                                        }
                                        else
                                        {
                                            _1515 = 0.0;
                                        }
                                        vec3 _1521 = _1483 + (_1487 * clamp(((_1490 * _1515) - _1492) / _1489, 0.0, 1.0));
                                        float _1523 = clamp(dot(_1419, _1521), 0.0, _1417);
                                        float _1524 = max(_1523, capsuleFrom[_1466].w);
                                        float _1528 = length(_1521 - (_1419 * _1523)) / _1524;
                                        float _1529 = capsuleFrom[_1466].w / _1524;
                                        _1540 = 1.0 - clamp((min(_1528 + _1529, _1424) - max(_1528 - _1529, -_1424)) / (2.0 * _1424), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1464 = _1463 * _1540;
                                    _1463 = _1464;
                                    _1466++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1427 = _1463;
                            int _1430 = _1429 + 1;
                            _1426 = _1427;
                            _1429 = _1430;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1542 = _1405 * _1426;
                }
                else
                {
                    _1542 = _1405;
                }
                _1288 = _1287 + _1542;
            }
            else
            {
                _1288 = _1287;
            }
            _1287 = _1288;
            _1290++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1562;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1555 = texture(texture5, pass_TEXCOORD1).xyz;
        _1562 = surfaceGlow.xyz * (_1555 * ((_1555 * ((_1555 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1562 = surfaceGlow.xyz;
    }
    vec3 _1566 = (_1287 + _1562) * exposure;
    vec3 _1639;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1639 = _1566;
            break;
        }
        vec3 _1574 = pass_TEXCOORD0 - viewPos;
        float _1576 = max(length(_1574), 0.001000000047497451305389404296875);
        float _1578 = dot(_1574, sunDirection) / _1576;
        float _1581 = airAhead * airAhead;
        float _1587 = inversesqrt(max((1.0 + _1581) - ((2.0 * airAhead) * _1578), 9.9999997473787516355514526367188e-05));
        float _1616 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1619 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1620 = _1619 - _1616;
        float _1634;
        if (abs(_1620) > 0.001000000047497451305389404296875)
        {
            _1634 = (exp(-_1616) - exp(-_1619)) / _1620;
        }
        else
        {
            _1634 = exp(-_1616);
        }
        _1639 = mix(((airEven * (1.0 + (_1578 * _1578))) + (airForward * ((((1.0 - _1581) * _1587) * _1587) * _1587))) + airAround, _1566, exp((-airHides) * (_1576 * _1634)));
        break;
    } while(false);
    vec3 _1677;
    if (isUnbounded != 0)
    {
        _1677 = _1639;
    }
    else
    {
        vec3 _1676;
        do
        {
            float _1652 = max(_1639.x, max(_1639.y, _1639.z));
            if (_1652 < 0.7599999904632568359375)
            {
                _1676 = _1639;
                break;
            }
            float _1658 = 1.0 - (0.0576000027358531951904296875 / (_1652 + (-0.519999980926513671875)));
            _1676 = mix(mix(vec3(_1658), (_1639 * _1658) / vec3(_1652), vec3(1.0 / ((0.1500000059604644775390625 * (_1652 - _1658)) + 1.0))), mix(_1639, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1639, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1639)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1677 = _1676;
    }
    vec3 _1749;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1749 = _1677;
            break;
        }
        vec3 _1685 = pass_TEXCOORD0 - viewPos;
        float _1690 = sqrt(dot(_1685, _1685) * dot(sunDirection.xz, sunDirection.xz));
        float _1699;
        if (_1690 > 9.9999997473787516355514526367188e-05)
        {
            _1699 = clamp(dot(_1685.xz, sunDirection.xz) / _1690, 0.0, 1.0);
        }
        else
        {
            _1699 = 0.0;
        }
        float _1726 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1729 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1730 = _1729 - _1726;
        float _1744;
        if (abs(_1730) > 0.001000000047497451305389404296875)
        {
            _1744 = (exp(-_1726) - exp(-_1729)) / _1730;
        }
        else
        {
            _1744 = exp(-_1726);
        }
        _1749 = mix(mix(fogColor, fogSunColor, vec3(_1699)) + (fogGlow * pow(clamp(dot(normalize(_1685), sunDirection), 0.0, 1.0), 12.0)), _1677, vec3(exp(((-fogThickness) * length(_1685)) * _1744)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1749, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _241);
}
