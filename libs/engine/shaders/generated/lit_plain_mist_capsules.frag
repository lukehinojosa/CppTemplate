// Made from lit_plain_mist_capsules.frag.hlsl by tools/build_shaders.py; edit that file instead. 01cd71e0955d8e29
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
    vec4 _242 = texture(texture0, pass_TEXCOORD1);
    vec4 _247 = (_242 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _248 = _247.xyz;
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
    float _531;
    _531 = 0.0;
    float _532;
    int _534 = 0;
    for (;;)
    {
        bool _544;
        if (_534 < 16)
        {
            _544 = _534 < capsuleCount;
        }
        else
        {
            _544 = false;
        }
        if (_544)
        {
            vec3 _549 = capsuleBodies[_534].xyz - pass_TEXCOORD0;
            if (dot(_549, _549) > (capsuleBodies[_534].w * capsuleBodies[_534].w))
            {
                _532 = _531;
                int _535 = _534 + 1;
                _531 = _532;
                _534 = _535;
                continue;
            }
            int _559 = int(capsuleParts[_534].x);
            int _562 = int(capsuleParts[_534].y);
            float _564;
            _564 = _531;
            float _565;
            int _567 = _559;
            for (;;)
            {
                bool _576;
                if (_567 < (_559 + _562))
                {
                    _576 = _567 < 96;
                }
                else
                {
                    _576 = false;
                }
                if (_576)
                {
                    vec3 _586 = ((capsuleFrom[_567].xyz + capsuleTo[_567].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_586, _586) < (capsuleTo[_567].w * capsuleTo[_567].w))
                    {
                        vec3 _595 = capsuleFrom[_567].xyz - pass_TEXCOORD0;
                        vec3 _596 = capsuleTo[_567].xyz - pass_TEXCOORD0;
                        vec3 _597 = _596 - _595;
                        float _599 = max(dot(_597, _597), 9.9999999392252902907785028219223e-09);
                        float _602 = (-dot(_595, _597)) / _599;
                        vec3 _605 = _595 + (_597 * clamp(_602, 0.0, 1.0));
                        float _607 = max(length(_605), capsuleFrom[_567].w);
                        float _612 = inversesqrt(_599);
                        vec3 _613 = _597 * _612;
                        float _615 = max(length(_595), capsuleFrom[_567].w);
                        float _617 = max(length(_596), capsuleFrom[_567].w);
                        float _643 = capsuleTo[_567].w - ((0.5 * _599) * _612);
                        _565 = _564 + ((clamp((((dot(_348, _595) / _615) + (dot(_348, _596) / _617)) + ((2.0 * dot(_348, _605)) / _607)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _607) * _607) / max(_643 * _643, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_567].w * capsuleFrom[_567].w) / (_607 * _607)) + (((0.6366198062896728515625 * capsuleFrom[_567].w) / max(length(_595 + (_597 * _602)), capsuleFrom[_567].w)) * abs((dot(_596, _613) / _617) - (dot(_595, _613) / _615)))));
                    }
                    else
                    {
                        _565 = _564;
                    }
                    _564 = _565;
                    _567++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _532 = _564;
            int _535 = _534 + 1;
            _531 = _532;
            _534 = _535;
            continue;
        }
        else
        {
            break;
        }
    }
    float _657 = _296 * exp(-_531);
    vec3 _707;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _666 = _507 * _507;
            _707 = (((ambientCube[int(_507.x < 0.0)] * _666.x) + (ambientCube[(_507.y < 0.0) ? 3 : 2] * _666.y)) + (ambientCube[(_507.z < 0.0) ? 5 : 4] * _666.z)).xyz;
            break;
        }
        float _695 = _507.y;
        _707 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_695, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _426, 0.0199999995529651641845703125 + _426, _695)));
        break;
    } while(false);
    vec3 _711 = (((_501 * (1.0 + surfaceMoreSky)) * _413) + ((_707 * _500) * ((_420 * _520.x) + vec3(_520.y * clamp(50.0 * _420.y, 0.0, 1.0))))) * _657;
    vec3 _743;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _717 = -_348;
        _743 = _711 + ((((((ambientCube[int(_717.x < 0.0)] * _434) + (ambientCube[(_717.y < 0.0) ? 3 : 2] * _441)) + (ambientCube[(_717.z < 0.0) ? 5 : 4] * _449)).xyz * surfaceGlow.w) * _413) * _657);
    }
    else
    {
        _743 = _711;
    }
    vec3 _1234;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _758;
        int _762;
        float _989;
        do
        {
            _758 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _759 = dFdx(_758);
            vec3 _760 = dFdy(_758);
            _762 = shadowsEnabled;
            if (_762 == 0)
            {
                _989 = 0.0;
                break;
            }
            float _766 = dot(_258, _425);
            if (_766 <= 0.0)
            {
                _989 = 1.0;
                break;
            }
            if (_758.z > 1.0)
            {
                _989 = 0.0;
                break;
            }
            float _777 = 1.0 - (32.0 * shadowTexel);
            vec2 _781 = _758.xy - vec2(0.5);
            vec2 _786 = abs((_781 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _790 = max(_786.x, _786.y) * 2.0;
            bool _797;
            if (_790 >= _777)
            {
                _797 = shadowCount > 1;
            }
            else
            {
                _797 = false;
            }
            int _798 = int(_797);
            bool _799 = false;
            bool _800 = true;
            float _816;
            if (!_797)
            {
                _816 = _790;
            }
            else
            {
                vec2 _811 = abs((_781 * shadowAreas[1].x) + shadowAreas[1].yz);
                _816 = max(_811.x, _811.y) * 2.0;
            }
            if (_816 >= _777)
            {
                _989 = 0.0;
                break;
            }
            float _825 = _759.x;
            float _826 = _760.y;
            float _828 = _759.y;
            float _829 = _760.x;
            float _832 = _759.z;
            float _834 = _760.z;
            vec3 _864 = vec3(_759.xy * shadowAreas[_798].x, _832);
            vec3 _869 = vec3(_760.xy * shadowAreas[_798].x, _834);
            int _872 = 0;
            int _873 = 0;
            float _879 = shadowTexel * 0.75;
            float _880 = _758.z - ((shadowTexelDepth / shadowAreas[_798].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_766 * _766, 1.0)) / _766, ((length(vec2((_832 * _826) - (_828 * _834), (_825 * _834) - (_832 * _829))) / max(abs((_825 * _826) - (_828 * _829)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _886 = abs(_864.xy) + abs(_869.xy);
            float _890 = max(max(_886.x, _886.y), 1.0000000116860974230803549289703e-07);
            float _893 = min(1.0, (10.0 * shadowTexel) / _890);
            float _894 = 0.560000002384185791015625 * _893;
            vec3 _895 = _864 * _894;
            float _896 = 0.189999997615814208984375 * _893;
            vec3 _897 = _864 * _896;
            vec3 _898 = _869 * _894;
            vec3 _899 = _869 * _896;
            float _901 = shadowTexel * (-0.75);
            vec3 _903 = (_897 + _898) + vec3(_901, _901, 0.0);
            vec2 _907 = vec2(float(_798 - 2 * (_798 / 2)), 0.0) + vec3(((_781 * shadowAreas[_798].x) + vec2(0.5)) + shadowAreas[_798].yz, _880).xy;
            vec3 _920 = (_895 - _899) + vec3(_879, _901, 0.0);
            vec3 _934 = (_899 - _895) + vec3(_901, _879, 0.0);
            vec3 _948 = (vec3(_879, _879, 0.0) - _897) - _898;
            float _961 = 2.5 * shadowTexel;
            float _972 = clamp(((((((textureLod(shadowMap, vec3((_907 + _903.xy) * shadowSpace, _880 + min(_903.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_907 + _920.xy) * shadowSpace, _880 + min(_920.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_907 + _934.xy) * shadowSpace, _880 + min(_934.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_907 + _948.xy) * shadowSpace, _880 + min(_948.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _961 / clamp(1.5 * _890, shadowTexel * 0.3125, _961), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _973 = 2;
            int _974 = 1;
            float _988;
            if ((_797 ? 2 : 1) < shadowCount)
            {
                _988 = 1.0 - _972;
            }
            else
            {
                _988 = (1.0 - _972) * clamp((_777 - _816) * 8.3333339691162109375, 0.0, 1.0);
            }
            _989 = _988;
            break;
        } while(false);
        float _990 = 1.0 - _989;
        bool _997;
        if (_762 != 0)
        {
            _997 = shadowCount == 0;
        }
        else
        {
            _997 = true;
        }
        bool _1003;
        if (!_997)
        {
            _1003 = _758.z > 1.0;
        }
        else
        {
            _1003 = true;
        }
        bool _1028;
        if (!_1003)
        {
            int _1009 = shadowCount - 1;
            vec2 _1018 = abs(((_758.xy - vec2(0.5)) * shadowAreas[_1009].x) + shadowAreas[_1009].yz);
            _1028 = (max(_1018.x, _1018.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1028 = true;
        }
        float _1152;
        if (_1028)
        {
            float _1034 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1036;
            _1036 = 1.0;
            float _1037;
            int _1039 = 0;
            for (;;)
            {
                bool _1049;
                if (_1039 < 16)
                {
                    _1049 = _1039 < capsuleCount;
                }
                else
                {
                    _1049 = false;
                }
                if (_1049)
                {
                    vec3 _1054 = capsuleBodies[_1039].xyz - pass_TEXCOORD0;
                    vec3 _1058 = _1054 - (_425 * clamp(dot(_1054, _425), 0.0, 10000.0));
                    if (dot(_1058, _1058) > (capsuleParts[_1039].z * capsuleParts[_1039].z))
                    {
                        _1037 = _1036;
                        int _1040 = _1039 + 1;
                        _1036 = _1037;
                        _1039 = _1040;
                        continue;
                    }
                    int _1068 = int(capsuleParts[_1039].x);
                    int _1071 = int(capsuleParts[_1039].y);
                    float _1073;
                    _1073 = _1036;
                    float _1074;
                    int _1076 = _1068;
                    for (;;)
                    {
                        bool _1085;
                        if (_1076 < (_1068 + _1071))
                        {
                            _1085 = _1076 < 96;
                        }
                        else
                        {
                            _1085 = false;
                        }
                        if (_1085)
                        {
                            float _1150;
                            do
                            {
                                vec3 _1093 = capsuleFrom[_1076].xyz - pass_TEXCOORD0;
                                vec3 _1097 = capsuleTo[_1076].xyz - capsuleFrom[_1076].xyz;
                                float _1099 = max(dot(_1097, _1097), 9.9999999392252902907785028219223e-09);
                                float _1100 = dot(_425, _1097);
                                float _1102 = dot(_1097, _1093);
                                float _1104 = _1099 - (_1100 * _1100);
                                vec3 _1109 = _1093 + (_1097 * clamp((-_1102) / _1099, 0.0, 1.0));
                                if (dot(_1109, _1109) < ((2.25 * capsuleFrom[_1076].w) * capsuleFrom[_1076].w))
                                {
                                    _1150 = 1.0;
                                    break;
                                }
                                float _1125;
                                if (_1104 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1125 = clamp(((dot(_425, _1093) * _1099) - (_1100 * _1102)) / _1104, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1125 = 0.0;
                                }
                                vec3 _1131 = _1093 + (_1097 * clamp(((_1100 * _1125) - _1102) / _1099, 0.0, 1.0));
                                float _1133 = clamp(dot(_425, _1131), 0.0, 10000.0);
                                float _1134 = max(_1133, capsuleFrom[_1076].w);
                                float _1138 = length(_1131 - (_425 * _1133)) / _1134;
                                float _1139 = capsuleFrom[_1076].w / _1134;
                                _1150 = 1.0 - clamp((min(_1138 + _1139, _1034) - max(_1138 - _1139, -_1034)) / (2.0 * _1034), 0.0, 1.0);
                                break;
                            } while(false);
                            _1074 = _1073 * _1150;
                            _1073 = _1074;
                            _1076++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1037 = _1073;
                    int _1040 = _1039 + 1;
                    _1036 = _1037;
                    _1039 = _1040;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1152 = _990 * _1036;
        }
        else
        {
            _1152 = _990;
        }
        float _1153 = dot(_348, _425);
        vec3 _1156 = normalize(_425 + _262);
        vec3 _1157 = cross(_348, _1156);
        float _1159 = clamp(dot(_425, _1156), 0.0, 1.0);
        float _1162 = clamp(dot(_348, _1156), 0.0, 1.0) * _427;
        float _1166 = _427 / (dot(_1157, _1157) + (_1162 * _1162));
        float _1230;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1230 = 1.0;
                break;
            }
            vec2 _1207 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1209 = abs(_1207 - vec2(0.5));
            _1230 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1207, 0.0).x, clamp((0.5 - max(_1209.x, _1209.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1234 = _743 + ((((sunColor * clamp(_1153, 0.0, 1.0)) * (_413 + (_420 * min((_1166 * _1166) / (max(_1159 * _1159, 0.100000001490116119384765625) * ((_427 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _413) * (surfaceGlow.w * clamp(-_1153, 0.0, 1.0)))) * (_1152 * _1230));
    }
    else
    {
        _1234 = _743;
    }
    vec3 _1236;
    _1236 = _1234;
    vec3 _1237;
    int _1239 = 0;
    for (;;)
    {
        bool _1249;
        if (_1239 < 32)
        {
            _1249 = _1239 < lightCount;
        }
        else
        {
            _1249 = false;
        }
        if (_1249)
        {
            vec3 _1254 = lightPlace[_1239].xyz - pass_TEXCOORD0;
            float _1255 = dot(_1254, _1254);
            float _1258 = lightPlace[_1239].w * lightPlace[_1239].w;
            if (_1255 < _1258)
            {
                int _1270 = int(lightColor[_1239].w) & 3;
                vec3 _1283;
                if (_1270 >= 2)
                {
                    _1283 = _1254 + (lightSide[_1239].xyz * clamp((-dot(_1254, lightSide[_1239].xyz)) / max(dot(lightSide[_1239].xyz, lightSide[_1239].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1283 = _1254;
                }
                float _1284 = dot(_1283, _1283);
                vec3 _1287 = _1283 * inversesqrt(max(_1284, 9.9999999747524270787835121154785e-07));
                float _1288 = _1255 / _1258;
                float _1291 = clamp(1.0 - (_1288 * _1288), 0.0, 1.0);
                float _1297 = (_1291 * _1291) / max(_1284, max(lightAim[_1239].w * lightAim[_1239].w, 0.00999999977648258209228515625));
                float _1321;
                if (_1270 == 1)
                {
                    float _1309 = clamp((dot(-_1287, lightAim[_1239].xyz) - lightSide[_1239].x) * lightSide[_1239].y, 0.0, 1.0);
                    _1321 = _1297 * (_1309 * _1309);
                }
                else
                {
                    float _1320;
                    if (_1270 == 2)
                    {
                        _1320 = _1297 * clamp(-dot(_1287, lightAim[_1239].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1320 = _1297;
                    }
                    _1321 = _1320;
                }
                bvec3 _1330 = bvec3((int(lightColor[_1239].w) & 64) != 0);
                vec3 _1335 = normalize(_1287 + _262);
                vec3 _1336 = cross(_348, _1335);
                float _1338 = clamp(dot(_1287, _1335), 0.0, 1.0);
                float _1341 = clamp(dot(_348, _1335), 0.0, 1.0) * _427;
                float _1345 = _427 / (dot(_1336, _1336) + (_1341 * _1341));
                vec3 _1357 = (min(lightColor[_1239].xyz * _1321, vec3(1000.0)) * clamp(dot(_348, _1287), 0.0, 1.0)) * (vec3(_1330.x ? vec3(0.0).x : _413.x, _1330.y ? vec3(0.0).y : _413.y, _1330.z ? vec3(0.0).z : _413.z) + (_420 * min((_1345 * _1345) / (max(_1338 * _1338, 0.100000001490116119384765625) * ((_427 * 4.0) + 2.0)), 64.0)));
                bool _1363;
                if (lightColor[_1239].w >= 128.0)
                {
                    _1363 = any(greaterThan(_1357, vec3(0.0)));
                }
                else
                {
                    _1363 = false;
                }
                vec3 _1492;
                if (_1363)
                {
                    float _1367 = max(length(_1254), 0.001000000047497451305389404296875);
                    vec3 _1369 = _1254 / vec3(_1367);
                    float _1374 = max(max(lightAim[_1239].w, 0.0199999995529651641845703125) / _1367, 0.00200000009499490261077880859375);
                    float _1376;
                    _1376 = 1.0;
                    float _1377;
                    int _1379 = 0;
                    for (;;)
                    {
                        bool _1389;
                        if (_1379 < 16)
                        {
                            _1389 = _1379 < capsuleCount;
                        }
                        else
                        {
                            _1389 = false;
                        }
                        if (_1389)
                        {
                            vec3 _1394 = capsuleBodies[_1379].xyz - pass_TEXCOORD0;
                            vec3 _1398 = _1394 - (_1369 * clamp(dot(_1394, _1369), 0.0, _1367));
                            if (dot(_1398, _1398) > (capsuleParts[_1379].z * capsuleParts[_1379].z))
                            {
                                _1377 = _1376;
                                int _1380 = _1379 + 1;
                                _1376 = _1377;
                                _1379 = _1380;
                                continue;
                            }
                            int _1408 = int(capsuleParts[_1379].x);
                            int _1411 = int(capsuleParts[_1379].y);
                            float _1413;
                            _1413 = _1376;
                            float _1414;
                            int _1416 = _1408;
                            for (;;)
                            {
                                bool _1425;
                                if (_1416 < (_1408 + _1411))
                                {
                                    _1425 = _1416 < 96;
                                }
                                else
                                {
                                    _1425 = false;
                                }
                                if (_1425)
                                {
                                    float _1490;
                                    do
                                    {
                                        vec3 _1433 = capsuleFrom[_1416].xyz - pass_TEXCOORD0;
                                        vec3 _1437 = capsuleTo[_1416].xyz - capsuleFrom[_1416].xyz;
                                        float _1439 = max(dot(_1437, _1437), 9.9999999392252902907785028219223e-09);
                                        float _1440 = dot(_1369, _1437);
                                        float _1442 = dot(_1437, _1433);
                                        float _1444 = _1439 - (_1440 * _1440);
                                        vec3 _1449 = _1433 + (_1437 * clamp((-_1442) / _1439, 0.0, 1.0));
                                        if (dot(_1449, _1449) < ((2.25 * capsuleFrom[_1416].w) * capsuleFrom[_1416].w))
                                        {
                                            _1490 = 1.0;
                                            break;
                                        }
                                        float _1465;
                                        if (_1444 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1465 = clamp(((dot(_1369, _1433) * _1439) - (_1440 * _1442)) / _1444, 0.0, _1367);
                                        }
                                        else
                                        {
                                            _1465 = 0.0;
                                        }
                                        vec3 _1471 = _1433 + (_1437 * clamp(((_1440 * _1465) - _1442) / _1439, 0.0, 1.0));
                                        float _1473 = clamp(dot(_1369, _1471), 0.0, _1367);
                                        float _1474 = max(_1473, capsuleFrom[_1416].w);
                                        float _1478 = length(_1471 - (_1369 * _1473)) / _1474;
                                        float _1479 = capsuleFrom[_1416].w / _1474;
                                        _1490 = 1.0 - clamp((min(_1478 + _1479, _1374) - max(_1478 - _1479, -_1374)) / (2.0 * _1374), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1414 = _1413 * _1490;
                                    _1413 = _1414;
                                    _1416++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1377 = _1413;
                            int _1380 = _1379 + 1;
                            _1376 = _1377;
                            _1379 = _1380;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1492 = _1357 * _1376;
                }
                else
                {
                    _1492 = _1357;
                }
                _1237 = _1236 + _1492;
            }
            else
            {
                _1237 = _1236;
            }
            _1236 = _1237;
            _1239++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1512;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1505 = texture(texture5, pass_TEXCOORD1).xyz;
        _1512 = surfaceGlow.xyz * (_1505 * ((_1505 * ((_1505 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1512 = surfaceGlow.xyz;
    }
    vec3 _1516 = (_1236 + _1512) * exposure;
    vec3 _1589;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1589 = _1516;
            break;
        }
        vec3 _1524 = pass_TEXCOORD0 - viewPos;
        float _1526 = max(length(_1524), 0.001000000047497451305389404296875);
        float _1528 = dot(_1524, sunDirection) / _1526;
        float _1531 = airAhead * airAhead;
        float _1537 = inversesqrt(max((1.0 + _1531) - ((2.0 * airAhead) * _1528), 9.9999997473787516355514526367188e-05));
        float _1566 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1569 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1570 = _1569 - _1566;
        float _1584;
        if (abs(_1570) > 0.001000000047497451305389404296875)
        {
            _1584 = (exp(-_1566) - exp(-_1569)) / _1570;
        }
        else
        {
            _1584 = exp(-_1566);
        }
        _1589 = mix(((airEven * (1.0 + (_1528 * _1528))) + (airForward * ((((1.0 - _1531) * _1537) * _1537) * _1537))) + airAround, _1516, exp((-airHides) * (_1526 * _1584)));
        break;
    } while(false);
    vec3 _1627;
    if (isUnbounded != 0)
    {
        _1627 = _1589;
    }
    else
    {
        vec3 _1626;
        do
        {
            float _1602 = max(_1589.x, max(_1589.y, _1589.z));
            if (_1602 < 0.7599999904632568359375)
            {
                _1626 = _1589;
                break;
            }
            float _1608 = 1.0 - (0.0576000027358531951904296875 / (_1602 + (-0.519999980926513671875)));
            _1626 = mix(mix(vec3(_1608), (_1589 * _1608) / vec3(_1602), vec3(1.0 / ((0.1500000059604644775390625 * (_1602 - _1608)) + 1.0))), mix(_1589, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1589, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1589)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1627 = _1626;
    }
    bool _1632;
    vec3 _1650;
    do
    {
        _1632 = mistAhead.w <= 0.0;
        if (_1632)
        {
            _1650 = viewPos;
            break;
        }
        vec3 _1637 = pass_TEXCOORD0 - mistEye;
        _1650 = mistEye + (_1637 * min(1.0 / max(dot(_1637, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1722;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1722 = _1627;
            break;
        }
        vec3 _1658 = pass_TEXCOORD0 - _1650;
        float _1663 = sqrt(dot(_1658, _1658) * dot(sunDirection.xz, sunDirection.xz));
        float _1672;
        if (_1663 > 9.9999997473787516355514526367188e-05)
        {
            _1672 = clamp(dot(_1658.xz, sunDirection.xz) / _1663, 0.0, 1.0);
        }
        else
        {
            _1672 = 0.0;
        }
        float _1699 = max((_1650.y - fogFloor) * fogThinning, -4.0);
        float _1702 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1703 = _1702 - _1699;
        float _1717;
        if (abs(_1703) > 0.001000000047497451305389404296875)
        {
            _1717 = (exp(-_1699) - exp(-_1702)) / _1703;
        }
        else
        {
            _1717 = exp(-_1699);
        }
        _1722 = mix(mix(fogColor, fogSunColor, vec3(_1672)) + (fogGlow * pow(clamp(dot(normalize(_1658), sunDirection), 0.0, 1.0), 12.0)), _1627, vec3(exp(((-fogThickness) * length(_1658)) * _1717)));
        break;
    } while(false);
    vec3 _1856;
    do
    {
        if (_1632)
        {
            _1856 = _1722;
            break;
        }
        vec3 _1729 = pass_TEXCOORD0 - mistEye;
        float _1733 = dot(_1729, mistAhead.xyz);
        vec2 _1747 = vec2(0.5) + ((vec2(dot(_1729, mistAcross.xyz), dot(_1729, mistUpward.xyz)) * 0.5) / vec2(max(_1733, 9.9999997473787516355514526367188e-05)));
        float _1755 = sqrt(clamp(_1733 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1758 = floor(_1755 + (-0.5));
        float _1759 = (_1755 - 1.0) - _1758;
        float _1760 = _1758 - 1.0;
        vec4 _1785;
        do
        {
            if (_1760 < 0.0)
            {
                _1785 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1775 = mistTile.xy * 0.5;
            _1785 = textureLod(mistMap, (vec2(_1760 - mistTile.z * trunc(_1760 / mistTile.z), floor(_1760 / mistTile.z)) + clamp(_1747, _1775, vec2(1.0) - _1775)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1786 = 0.5 - _1759;
        float _1792 = min(_1758 + 1.0, mistUpward.w - 1.0);
        vec4 _1817;
        do
        {
            if (_1792 < 0.0)
            {
                _1817 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1807 = mistTile.xy * 0.5;
            _1817 = textureLod(mistMap, (vec2(_1792 - mistTile.z * trunc(_1792 / mistTile.z), floor(_1792 / mistTile.z)) + clamp(_1747, _1807, vec2(1.0) - _1807)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1818 = 0.5 + _1759;
        vec4 _1846;
        do
        {
            if (_1758 < 0.0)
            {
                _1846 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1836 = mistTile.xy * 0.5;
            _1846 = textureLod(mistMap, (vec2(_1758 - mistTile.z * trunc(_1758 / mistTile.z), floor(_1758 / mistTile.z)) + clamp(_1747, _1836, vec2(1.0) - _1836)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1851 = ((_1785 * ((0.5 * _1786) * _1786)) + (_1846 * (0.75 - (_1759 * _1759)))) + (_1817 * ((0.5 * _1818) * _1818));
        _1856 = (_1722 * _1851.w) + _1851.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1856, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _247.w);
}
