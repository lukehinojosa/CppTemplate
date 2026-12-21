// Made from lit_plain_mist_capsules.frag.hlsl by tools/build_shaders.py; edit that file instead. 104fb8af5c1857e0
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
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2D texture5;
uniform sampler2D mistMap;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
INSIDE in vec4 pass_TEXCOORD2;
INSIDE in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _229 = texture(texture0, pass_TEXCOORD1);
    vec4 _234 = (_229 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _235 = _234.xyz;
    vec3 _240 = _235 * ((_235 * ((_235 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _245 = normalize(pass_TEXCOORD3);
    vec3 _249 = normalize(viewPos - pass_TEXCOORD0);
    float _262;
    if ((surfaceMaps & 1) != 0)
    {
        _262 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _262 = surfaceNumbers.x;
    }
    float _273;
    if ((surfaceMaps & 4) != 0)
    {
        _273 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _273 = surfaceNumbers.y;
    }
    float _283;
    if ((surfaceMaps & 8) != 0)
    {
        _283 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _283 = 1.0;
    }
    vec3 _335;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _298 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _299 = dFdx(pass_TEXCOORD0);
        vec2 _301 = dFdx(pass_TEXCOORD1);
        vec2 _302 = dFdy(pass_TEXCOORD1);
        vec3 _303 = cross(dFdy(pass_TEXCOORD0), _245);
        vec3 _304 = cross(_245, _299);
        vec3 _309 = (_303 * _301.x) + (_304 * _302.x);
        vec3 _314 = (_303 * _301.y) + (_304 * _302.y);
        float _323 = inversesqrt(max(max(dot(_309, _309), dot(_314, _314)), 9.9999996826552253889678874634872e-21)) * ((dot(_299, _303) < 0.0) ? (-1.0) : 1.0);
        _335 = normalize((((_309 * _323) * _298.x) - ((_314 * _323) * _298.y)) + (_245 * _298.z));
    }
    else
    {
        _335 = _245;
    }
    float _336 = clamp(_273, 0.07999999821186065673828125, 1.0);
    vec3 _337 = dFdx(_335);
    vec3 _338 = dFdy(_335);
    float _343 = _336 * _336;
    float _349 = sqrt(sqrt(clamp((_343 * _343) + min(0.25 * (dot(_337, _337) + dot(_338, _338)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _351 = _240 * (1.0 - _262);
    vec3 _353 = mix(vec3(0.039999999105930328369140625), _240, vec3(_262));
    vec3 _358 = normalize(sunDirection);
    float _359 = _349 * _349;
    float _360 = max(_359, 0.02999999932944774627685546875);
    vec3 _361 = _335 * _335;
    vec3 _385 = (((ambientCube[int(_335.x < 0.0)] * _361.x) + (ambientCube[(_335.y < 0.0) ? 3 : 2] * _361.y)) + (ambientCube[(_335.z < 0.0) ? 5 : 4] * _361.z)).xyz;
    float _433;
    vec3 _434;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _394 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _399 = _245 * _245;
        vec3 _427 = ((_394 * _394) * bakedRange) * clamp(_385 / max((((ambientCube[int(_245.x < 0.0)] * _399.x) + (ambientCube[(_245.y < 0.0) ? 3 : 2] * _399.y)) + (ambientCube[(_245.z < 0.0) ? 5 : 4] * _399.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _433 = clamp(dot(_427, vec3(0.333000004291534423828125)) / max(dot(_385, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _434 = _427;
    }
    else
    {
        _433 = 1.0;
        _434 = _385;
    }
    vec3 _436 = reflect(-_249, _335);
    vec4 _438 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _349) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _439 = _438.x;
    vec2 _449 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_439 * _439, exp2((-9.27999973297119140625) * max(dot(_335, _249), 0.001000000047497451305389404296875))) * _439) + _438.y)) + _438.zw;
    float _460;
    _460 = 0.0;
    float _461;
    int _463 = 0;
    for (;;)
    {
        bool _473;
        if (_463 < 16)
        {
            _473 = _463 < capsuleCount;
        }
        else
        {
            _473 = false;
        }
        if (_473)
        {
            vec3 _478 = capsuleBodies[_463].xyz - pass_TEXCOORD0;
            if (dot(_478, _478) > (capsuleBodies[_463].w * capsuleBodies[_463].w))
            {
                _461 = _460;
                int _464 = _463 + 1;
                _460 = _461;
                _463 = _464;
                continue;
            }
            int _488 = int(capsuleParts[_463].x);
            int _491 = int(capsuleParts[_463].y);
            float _493;
            _493 = _460;
            float _494;
            int _496 = _488;
            for (;;)
            {
                bool _505;
                if (_496 < (_488 + _491))
                {
                    _505 = _496 < 96;
                }
                else
                {
                    _505 = false;
                }
                if (_505)
                {
                    vec3 _515 = ((capsuleFrom[_496].xyz + capsuleTo[_496].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_515, _515) < (capsuleTo[_496].w * capsuleTo[_496].w))
                    {
                        vec3 _524 = capsuleFrom[_496].xyz - pass_TEXCOORD0;
                        vec3 _525 = capsuleTo[_496].xyz - pass_TEXCOORD0;
                        vec3 _526 = _525 - _524;
                        float _528 = max(dot(_526, _526), 9.9999999392252902907785028219223e-09);
                        float _531 = (-dot(_524, _526)) / _528;
                        vec3 _534 = _524 + (_526 * clamp(_531, 0.0, 1.0));
                        float _536 = max(length(_534), capsuleFrom[_496].w);
                        float _541 = inversesqrt(_528);
                        vec3 _542 = _526 * _541;
                        float _544 = max(length(_524), capsuleFrom[_496].w);
                        float _546 = max(length(_525), capsuleFrom[_496].w);
                        float _572 = capsuleTo[_496].w - ((0.5 * _528) * _541);
                        _494 = _493 + ((clamp((((dot(_335, _524) / _544) + (dot(_335, _525) / _546)) + ((2.0 * dot(_335, _534)) / _536)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _536) * _536) / max(_572 * _572, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_496].w * capsuleFrom[_496].w) / (_536 * _536)) + (((0.6366198062896728515625 * capsuleFrom[_496].w) / max(length(_524 + (_526 * _531)), capsuleFrom[_496].w)) * abs((dot(_525, _542) / _546) - (dot(_524, _542) / _544)))));
                    }
                    else
                    {
                        _494 = _493;
                    }
                    _493 = _494;
                    _496++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _461 = _493;
            int _464 = _463 + 1;
            _460 = _461;
            _463 = _464;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _636;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _595 = _436 * _436;
            _636 = (((ambientCube[int(_436.x < 0.0)] * _595.x) + (ambientCube[(_436.y < 0.0) ? 3 : 2] * _595.y)) + (ambientCube[(_436.z < 0.0) ? 5 : 4] * _595.z)).xyz;
            break;
        }
        float _624 = _436.y;
        _636 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_624, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _359, 0.0199999995529651641845703125 + _359, _624)));
        break;
    } while(false);
    vec3 _640 = ((_434 * _351) + ((_636 * _433) * ((_353 * _449.x) + vec3(_449.y * clamp(50.0 * _353.y, 0.0, 1.0))))) * (_283 * exp(-_460));
    vec3 _1125;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _655;
        int _659;
        float _886;
        do
        {
            _655 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _656 = dFdx(_655);
            vec3 _657 = dFdy(_655);
            _659 = shadowsEnabled;
            if (_659 == 0)
            {
                _886 = 0.0;
                break;
            }
            float _663 = dot(_245, _358);
            if (_663 <= 0.0)
            {
                _886 = 1.0;
                break;
            }
            if (_655.z > 1.0)
            {
                _886 = 0.0;
                break;
            }
            float _674 = 1.0 - (32.0 * shadowTexel);
            vec2 _678 = _655.xy - vec2(0.5);
            vec2 _683 = abs((_678 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _687 = max(_683.x, _683.y) * 2.0;
            bool _694;
            if (_687 >= _674)
            {
                _694 = shadowCount > 1;
            }
            else
            {
                _694 = false;
            }
            int _695 = int(_694);
            bool _696 = false;
            bool _697 = true;
            float _713;
            if (!_694)
            {
                _713 = _687;
            }
            else
            {
                vec2 _708 = abs((_678 * shadowAreas[1].x) + shadowAreas[1].yz);
                _713 = max(_708.x, _708.y) * 2.0;
            }
            if (_713 >= _674)
            {
                _886 = 0.0;
                break;
            }
            float _722 = _656.x;
            float _723 = _657.y;
            float _725 = _656.y;
            float _726 = _657.x;
            float _729 = _656.z;
            float _731 = _657.z;
            vec3 _761 = vec3(_656.xy * shadowAreas[_695].x, _729);
            vec3 _766 = vec3(_657.xy * shadowAreas[_695].x, _731);
            int _769 = 0;
            int _770 = 0;
            float _776 = shadowTexel * 0.75;
            float _777 = _655.z - ((shadowTexelDepth / shadowAreas[_695].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_663 * _663, 1.0)) / _663, ((length(vec2((_729 * _723) - (_725 * _731), (_722 * _731) - (_729 * _726))) / max(abs((_722 * _723) - (_725 * _726)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _783 = abs(_761.xy) + abs(_766.xy);
            float _787 = max(max(_783.x, _783.y), 1.0000000116860974230803549289703e-07);
            float _790 = min(1.0, (10.0 * shadowTexel) / _787);
            float _791 = 0.560000002384185791015625 * _790;
            vec3 _792 = _761 * _791;
            float _793 = 0.189999997615814208984375 * _790;
            vec3 _794 = _761 * _793;
            vec3 _795 = _766 * _791;
            vec3 _796 = _766 * _793;
            float _798 = shadowTexel * (-0.75);
            vec3 _800 = (_794 + _795) + vec3(_798, _798, 0.0);
            vec2 _804 = vec2(float(_695 - 2 * (_695 / 2)), 0.0) + vec3(((_678 * shadowAreas[_695].x) + vec2(0.5)) + shadowAreas[_695].yz, _777).xy;
            vec3 _817 = (_792 - _796) + vec3(_776, _798, 0.0);
            vec3 _831 = (_796 - _792) + vec3(_798, _776, 0.0);
            vec3 _845 = (vec3(_776, _776, 0.0) - _794) - _795;
            float _858 = 2.5 * shadowTexel;
            float _869 = clamp(((((((textureLod(shadowMap, vec3((_804 + _800.xy) * shadowSpace, _777 + min(_800.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_804 + _817.xy) * shadowSpace, _777 + min(_817.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_804 + _831.xy) * shadowSpace, _777 + min(_831.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_804 + _845.xy) * shadowSpace, _777 + min(_845.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _858 / clamp(1.5 * _787, shadowTexel * 0.3125, _858), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _870 = 2;
            int _871 = 1;
            float _885;
            if ((_694 ? 2 : 1) < shadowCount)
            {
                _885 = 1.0 - _869;
            }
            else
            {
                _885 = (1.0 - _869) * clamp((_674 - _713) * 8.3333339691162109375, 0.0, 1.0);
            }
            _886 = _885;
            break;
        } while(false);
        float _887 = 1.0 - _886;
        bool _894;
        if (_659 != 0)
        {
            _894 = shadowCount == 0;
        }
        else
        {
            _894 = true;
        }
        bool _900;
        if (!_894)
        {
            _900 = _655.z > 1.0;
        }
        else
        {
            _900 = true;
        }
        bool _925;
        if (!_900)
        {
            int _906 = shadowCount - 1;
            vec2 _915 = abs(((_655.xy - vec2(0.5)) * shadowAreas[_906].x) + shadowAreas[_906].yz);
            _925 = (max(_915.x, _915.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _925 = true;
        }
        float _1049;
        if (_925)
        {
            float _931 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _933;
            _933 = 1.0;
            float _934;
            int _936 = 0;
            for (;;)
            {
                bool _946;
                if (_936 < 16)
                {
                    _946 = _936 < capsuleCount;
                }
                else
                {
                    _946 = false;
                }
                if (_946)
                {
                    vec3 _951 = capsuleBodies[_936].xyz - pass_TEXCOORD0;
                    vec3 _955 = _951 - (_358 * clamp(dot(_951, _358), 0.0, 10000.0));
                    if (dot(_955, _955) > (capsuleParts[_936].z * capsuleParts[_936].z))
                    {
                        _934 = _933;
                        int _937 = _936 + 1;
                        _933 = _934;
                        _936 = _937;
                        continue;
                    }
                    int _965 = int(capsuleParts[_936].x);
                    int _968 = int(capsuleParts[_936].y);
                    float _970;
                    _970 = _933;
                    float _971;
                    int _973 = _965;
                    for (;;)
                    {
                        bool _982;
                        if (_973 < (_965 + _968))
                        {
                            _982 = _973 < 96;
                        }
                        else
                        {
                            _982 = false;
                        }
                        if (_982)
                        {
                            float _1047;
                            do
                            {
                                vec3 _990 = capsuleFrom[_973].xyz - pass_TEXCOORD0;
                                vec3 _994 = capsuleTo[_973].xyz - capsuleFrom[_973].xyz;
                                float _996 = max(dot(_994, _994), 9.9999999392252902907785028219223e-09);
                                float _997 = dot(_358, _994);
                                float _999 = dot(_994, _990);
                                float _1001 = _996 - (_997 * _997);
                                vec3 _1006 = _990 + (_994 * clamp((-_999) / _996, 0.0, 1.0));
                                if (dot(_1006, _1006) < ((2.25 * capsuleFrom[_973].w) * capsuleFrom[_973].w))
                                {
                                    _1047 = 1.0;
                                    break;
                                }
                                float _1022;
                                if (_1001 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1022 = clamp(((dot(_358, _990) * _996) - (_997 * _999)) / _1001, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1022 = 0.0;
                                }
                                vec3 _1028 = _990 + (_994 * clamp(((_997 * _1022) - _999) / _996, 0.0, 1.0));
                                float _1030 = clamp(dot(_358, _1028), 0.0, 10000.0);
                                float _1031 = max(_1030, capsuleFrom[_973].w);
                                float _1035 = length(_1028 - (_358 * _1030)) / _1031;
                                float _1036 = capsuleFrom[_973].w / _1031;
                                _1047 = 1.0 - clamp((min(_1035 + _1036, _931) - max(_1035 - _1036, -_931)) / (2.0 * _931), 0.0, 1.0);
                                break;
                            } while(false);
                            _971 = _970 * _1047;
                            _970 = _971;
                            _973++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _934 = _970;
                    int _937 = _936 + 1;
                    _933 = _934;
                    _936 = _937;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1049 = _887 * _933;
        }
        else
        {
            _1049 = _887;
        }
        vec3 _1053 = normalize(_358 + _249);
        vec3 _1054 = cross(_335, _1053);
        float _1056 = clamp(dot(_358, _1053), 0.0, 1.0);
        float _1059 = clamp(dot(_335, _1053), 0.0, 1.0) * _360;
        float _1063 = _360 / (dot(_1054, _1054) + (_1059 * _1059));
        float _1121;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1121 = 1.0;
                break;
            }
            vec2 _1098 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1100 = abs(_1098 - vec2(0.5));
            _1121 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1098, 0.0).x, clamp((0.5 - max(_1100.x, _1100.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1125 = _640 + (((sunColor * clamp(dot(_335, _358), 0.0, 1.0)) * (_351 + (_353 * min((_1063 * _1063) / (max(_1056 * _1056, 0.100000001490116119384765625) * ((_360 * 4.0) + 2.0)), 64.0)))) * (_1049 * _1121));
    }
    else
    {
        _1125 = _640;
    }
    vec3 _1127;
    _1127 = _1125;
    vec3 _1128;
    int _1130 = 0;
    for (;;)
    {
        bool _1140;
        if (_1130 < 32)
        {
            _1140 = _1130 < lightCount;
        }
        else
        {
            _1140 = false;
        }
        if (_1140)
        {
            vec3 _1145 = lightPlace[_1130].xyz - pass_TEXCOORD0;
            float _1146 = dot(_1145, _1145);
            float _1149 = lightPlace[_1130].w * lightPlace[_1130].w;
            if (_1146 < _1149)
            {
                int _1160 = int(lightColor[_1130].w);
                int _1161 = _1160 & 3;
                vec3 _1174;
                if (_1161 >= 2)
                {
                    _1174 = _1145 + (lightSide[_1130].xyz * clamp((-dot(_1145, lightSide[_1130].xyz)) / max(dot(lightSide[_1130].xyz, lightSide[_1130].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1174 = _1145;
                }
                float _1175 = dot(_1174, _1174);
                vec3 _1178 = _1174 * inversesqrt(max(_1175, 9.9999999747524270787835121154785e-07));
                float _1179 = _1146 / _1149;
                float _1182 = clamp(1.0 - (_1179 * _1179), 0.0, 1.0);
                float _1188 = (_1182 * _1182) / max(_1175, max(lightAim[_1130].w * lightAim[_1130].w, 0.00999999977648258209228515625));
                float _1212;
                if (_1161 == 1)
                {
                    float _1200 = clamp((dot(-_1178, lightAim[_1130].xyz) - lightSide[_1130].x) * lightSide[_1130].y, 0.0, 1.0);
                    _1212 = _1188 * (_1200 * _1200);
                }
                else
                {
                    float _1211;
                    if (_1161 == 2)
                    {
                        _1211 = _1188 * clamp(-dot(_1178, lightAim[_1130].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1211 = _1188;
                    }
                    _1212 = _1211;
                }
                bvec3 _1215 = bvec3((_1160 & 64) != 0);
                vec3 _1223 = normalize(_1178 + _249);
                vec3 _1224 = cross(_335, _1223);
                float _1226 = clamp(dot(_1178, _1223), 0.0, 1.0);
                float _1229 = clamp(dot(_335, _1223), 0.0, 1.0) * _360;
                float _1233 = _360 / (dot(_1224, _1224) + (_1229 * _1229));
                vec3 _1245 = (min(lightColor[_1130].xyz * _1212, vec3(1000.0)) * clamp(dot(_335, _1178), 0.0, 1.0)) * (vec3(_1215.x ? vec3(0.0).x : _351.x, _1215.y ? vec3(0.0).y : _351.y, _1215.z ? vec3(0.0).z : _351.z) + (_353 * min((_1233 * _1233) / (max(_1226 * _1226, 0.100000001490116119384765625) * ((_360 * 4.0) + 2.0)), 64.0)));
                bool _1253;
                if (lightColor[_1130].w >= 128.0)
                {
                    _1253 = any(greaterThan(_1245, vec3(0.0)));
                }
                else
                {
                    _1253 = false;
                }
                vec3 _1382;
                if (_1253)
                {
                    float _1257 = max(length(_1145), 0.001000000047497451305389404296875);
                    vec3 _1259 = _1145 / vec3(_1257);
                    float _1264 = max(max(lightAim[_1130].w, 0.0199999995529651641845703125) / _1257, 0.00200000009499490261077880859375);
                    float _1266;
                    _1266 = 1.0;
                    float _1267;
                    int _1269 = 0;
                    for (;;)
                    {
                        bool _1279;
                        if (_1269 < 16)
                        {
                            _1279 = _1269 < capsuleCount;
                        }
                        else
                        {
                            _1279 = false;
                        }
                        if (_1279)
                        {
                            vec3 _1284 = capsuleBodies[_1269].xyz - pass_TEXCOORD0;
                            vec3 _1288 = _1284 - (_1259 * clamp(dot(_1284, _1259), 0.0, _1257));
                            if (dot(_1288, _1288) > (capsuleParts[_1269].z * capsuleParts[_1269].z))
                            {
                                _1267 = _1266;
                                int _1270 = _1269 + 1;
                                _1266 = _1267;
                                _1269 = _1270;
                                continue;
                            }
                            int _1298 = int(capsuleParts[_1269].x);
                            int _1301 = int(capsuleParts[_1269].y);
                            float _1303;
                            _1303 = _1266;
                            float _1304;
                            int _1306 = _1298;
                            for (;;)
                            {
                                bool _1315;
                                if (_1306 < (_1298 + _1301))
                                {
                                    _1315 = _1306 < 96;
                                }
                                else
                                {
                                    _1315 = false;
                                }
                                if (_1315)
                                {
                                    float _1380;
                                    do
                                    {
                                        vec3 _1323 = capsuleFrom[_1306].xyz - pass_TEXCOORD0;
                                        vec3 _1327 = capsuleTo[_1306].xyz - capsuleFrom[_1306].xyz;
                                        float _1329 = max(dot(_1327, _1327), 9.9999999392252902907785028219223e-09);
                                        float _1330 = dot(_1259, _1327);
                                        float _1332 = dot(_1327, _1323);
                                        float _1334 = _1329 - (_1330 * _1330);
                                        vec3 _1339 = _1323 + (_1327 * clamp((-_1332) / _1329, 0.0, 1.0));
                                        if (dot(_1339, _1339) < ((2.25 * capsuleFrom[_1306].w) * capsuleFrom[_1306].w))
                                        {
                                            _1380 = 1.0;
                                            break;
                                        }
                                        float _1355;
                                        if (_1334 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1355 = clamp(((dot(_1259, _1323) * _1329) - (_1330 * _1332)) / _1334, 0.0, _1257);
                                        }
                                        else
                                        {
                                            _1355 = 0.0;
                                        }
                                        vec3 _1361 = _1323 + (_1327 * clamp(((_1330 * _1355) - _1332) / _1329, 0.0, 1.0));
                                        float _1363 = clamp(dot(_1259, _1361), 0.0, _1257);
                                        float _1364 = max(_1363, capsuleFrom[_1306].w);
                                        float _1368 = length(_1361 - (_1259 * _1363)) / _1364;
                                        float _1369 = capsuleFrom[_1306].w / _1364;
                                        _1380 = 1.0 - clamp((min(_1368 + _1369, _1264) - max(_1368 - _1369, -_1264)) / (2.0 * _1264), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1304 = _1303 * _1380;
                                    _1303 = _1304;
                                    _1306++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1267 = _1303;
                            int _1270 = _1269 + 1;
                            _1266 = _1267;
                            _1269 = _1270;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1382 = _1245 * _1266;
                }
                else
                {
                    _1382 = _1245;
                }
                _1128 = _1127 + _1382;
            }
            else
            {
                _1128 = _1127;
            }
            _1127 = _1128;
            _1130++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1402;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1395 = texture(texture5, pass_TEXCOORD1).xyz;
        _1402 = surfaceGlow.xyz * (_1395 * ((_1395 * ((_1395 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1402 = surfaceGlow.xyz;
    }
    vec3 _1406 = (_1127 + _1402) * exposure;
    vec3 _1479;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1479 = _1406;
            break;
        }
        vec3 _1414 = pass_TEXCOORD0 - viewPos;
        float _1416 = max(length(_1414), 0.001000000047497451305389404296875);
        float _1418 = dot(_1414, sunDirection) / _1416;
        float _1421 = airAhead * airAhead;
        float _1427 = inversesqrt(max((1.0 + _1421) - ((2.0 * airAhead) * _1418), 9.9999997473787516355514526367188e-05));
        float _1456 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1459 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1460 = _1459 - _1456;
        float _1474;
        if (abs(_1460) > 0.001000000047497451305389404296875)
        {
            _1474 = (exp(-_1456) - exp(-_1459)) / _1460;
        }
        else
        {
            _1474 = exp(-_1456);
        }
        _1479 = mix(((airEven * (1.0 + (_1418 * _1418))) + (airForward * ((((1.0 - _1421) * _1427) * _1427) * _1427))) + airAround, _1406, exp((-airHides) * (_1416 * _1474)));
        break;
    } while(false);
    vec3 _1517;
    if (isUnbounded != 0)
    {
        _1517 = _1479;
    }
    else
    {
        vec3 _1516;
        do
        {
            float _1492 = max(_1479.x, max(_1479.y, _1479.z));
            if (_1492 < 0.7599999904632568359375)
            {
                _1516 = _1479;
                break;
            }
            float _1498 = 1.0 - (0.0576000027358531951904296875 / (_1492 + (-0.519999980926513671875)));
            _1516 = mix(mix(vec3(_1498), (_1479 * _1498) / vec3(_1492), vec3(1.0 / ((0.1500000059604644775390625 * (_1492 - _1498)) + 1.0))), mix(_1479, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1479, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1479)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1517 = _1516;
    }
    bool _1522;
    vec3 _1540;
    do
    {
        _1522 = mistAhead.w <= 0.0;
        if (_1522)
        {
            _1540 = viewPos;
            break;
        }
        vec3 _1527 = pass_TEXCOORD0 - mistEye;
        _1540 = mistEye + (_1527 * min(1.0 / max(dot(_1527, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1612;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1612 = _1517;
            break;
        }
        vec3 _1548 = pass_TEXCOORD0 - _1540;
        float _1553 = sqrt(dot(_1548, _1548) * dot(sunDirection.xz, sunDirection.xz));
        float _1562;
        if (_1553 > 9.9999997473787516355514526367188e-05)
        {
            _1562 = clamp(dot(_1548.xz, sunDirection.xz) / _1553, 0.0, 1.0);
        }
        else
        {
            _1562 = 0.0;
        }
        float _1589 = max((_1540.y - fogFloor) * fogThinning, -4.0);
        float _1592 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1593 = _1592 - _1589;
        float _1607;
        if (abs(_1593) > 0.001000000047497451305389404296875)
        {
            _1607 = (exp(-_1589) - exp(-_1592)) / _1593;
        }
        else
        {
            _1607 = exp(-_1589);
        }
        _1612 = mix(mix(fogColor, fogSunColor, vec3(_1562)) + (fogGlow * pow(clamp(dot(normalize(_1548), sunDirection), 0.0, 1.0), 12.0)), _1517, vec3(exp(((-fogThickness) * length(_1548)) * _1607)));
        break;
    } while(false);
    vec3 _1746;
    do
    {
        if (_1522)
        {
            _1746 = _1612;
            break;
        }
        vec3 _1619 = pass_TEXCOORD0 - mistEye;
        float _1623 = dot(_1619, mistAhead.xyz);
        vec2 _1637 = vec2(0.5) + ((vec2(dot(_1619, mistAcross.xyz), dot(_1619, mistUpward.xyz)) * 0.5) / vec2(max(_1623, 9.9999997473787516355514526367188e-05)));
        float _1645 = sqrt(clamp(_1623 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1648 = floor(_1645 + (-0.5));
        float _1649 = (_1645 - 1.0) - _1648;
        float _1650 = _1648 - 1.0;
        vec4 _1675;
        do
        {
            if (_1650 < 0.0)
            {
                _1675 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1665 = mistTile.xy * 0.5;
            _1675 = textureLod(mistMap, (vec2(_1650 - mistTile.z * trunc(_1650 / mistTile.z), floor(_1650 / mistTile.z)) + clamp(_1637, _1665, vec2(1.0) - _1665)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1676 = 0.5 - _1649;
        float _1682 = min(_1648 + 1.0, mistUpward.w - 1.0);
        vec4 _1707;
        do
        {
            if (_1682 < 0.0)
            {
                _1707 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1697 = mistTile.xy * 0.5;
            _1707 = textureLod(mistMap, (vec2(_1682 - mistTile.z * trunc(_1682 / mistTile.z), floor(_1682 / mistTile.z)) + clamp(_1637, _1697, vec2(1.0) - _1697)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1708 = 0.5 + _1649;
        vec4 _1736;
        do
        {
            if (_1648 < 0.0)
            {
                _1736 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1726 = mistTile.xy * 0.5;
            _1736 = textureLod(mistMap, (vec2(_1648 - mistTile.z * trunc(_1648 / mistTile.z), floor(_1648 / mistTile.z)) + clamp(_1637, _1726, vec2(1.0) - _1726)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1741 = ((_1675 * ((0.5 * _1676) * _1676)) + (_1736 * (0.75 - (_1649 * _1649)))) + (_1707 * ((0.5 * _1708) * _1708));
        _1746 = (_1612 * _1741.w) + _1741.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1746, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _234.w);
}
