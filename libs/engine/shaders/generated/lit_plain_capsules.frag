// Made from lit_plain_capsules.frag.hlsl by tools/build_shaders.py; edit that file instead. c328c798289253ba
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

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _220 = texture(texture0, pass_TEXCOORD1);
    vec4 _225 = (_220 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _226 = _225.xyz;
    vec3 _231 = _226 * ((_226 * ((_226 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _236 = normalize(pass_TEXCOORD3);
    vec3 _240 = normalize(viewPos - pass_TEXCOORD0);
    float _253;
    if ((surfaceMaps & 1) != 0)
    {
        _253 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _253 = surfaceNumbers.x;
    }
    float _264;
    if ((surfaceMaps & 4) != 0)
    {
        _264 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _264 = surfaceNumbers.y;
    }
    float _274;
    if ((surfaceMaps & 8) != 0)
    {
        _274 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _274 = 1.0;
    }
    vec3 _326;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _289 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _290 = dFdx(pass_TEXCOORD1);
        vec2 _291 = dFdy(pass_TEXCOORD1);
        vec3 _292 = dFdx(pass_TEXCOORD0);
        vec3 _294 = cross(dFdy(pass_TEXCOORD0), _236);
        vec3 _295 = cross(_236, _292);
        vec3 _300 = (_294 * _290.x) + (_295 * _291.x);
        vec3 _305 = (_294 * _290.y) + (_295 * _291.y);
        float _314 = inversesqrt(max(max(dot(_300, _300), dot(_305, _305)), 9.9999996826552253889678874634872e-21)) * ((dot(_292, _294) < 0.0) ? (-1.0) : 1.0);
        _326 = normalize((((_300 * _314) * _289.x) - ((_305 * _314) * _289.y)) + (_236 * _289.z));
    }
    else
    {
        _326 = _236;
    }
    float _327 = clamp(_264, 0.07999999821186065673828125, 1.0);
    vec3 _328 = dFdx(_326);
    vec3 _329 = dFdy(_326);
    float _334 = _327 * _327;
    float _340 = sqrt(sqrt(clamp((_334 * _334) + min(0.25 * (dot(_328, _328) + dot(_329, _329)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _342 = _231 * (1.0 - _253);
    vec3 _349 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _231, vec3(_253));
    vec3 _354 = normalize(sunDirection);
    float _355 = _340 * _340;
    float _356 = max(_355, 0.02999999932944774627685546875);
    vec3 _357 = _326 * _326;
    float _363 = _357.x;
    float _370 = _357.y;
    float _378 = _357.z;
    vec3 _381 = (((ambientCube[int(_326.x < 0.0)] * _363) + (ambientCube[(_326.y < 0.0) ? 3 : 2] * _370)) + (ambientCube[(_326.z < 0.0) ? 5 : 4] * _378)).xyz;
    float _429;
    vec3 _430;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _390 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _395 = _236 * _236;
        vec3 _423 = ((_390 * _390) * bakedRange) * clamp(_381 / max((((ambientCube[int(_236.x < 0.0)] * _395.x) + (ambientCube[(_236.y < 0.0) ? 3 : 2] * _395.y)) + (ambientCube[(_236.z < 0.0) ? 5 : 4] * _395.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _429 = clamp(dot(_423, vec3(0.333000004291534423828125)) / max(dot(_381, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _430 = _423;
    }
    else
    {
        _429 = 1.0;
        _430 = _381;
    }
    vec3 _436 = reflect(-_240, _326);
    vec4 _438 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _340) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _439 = _438.x;
    vec2 _449 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_439 * _439, exp2((-9.27999973297119140625) * max(dot(_326, _240), 0.001000000047497451305389404296875))) * _439) + _438.y)) + _438.zw;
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
                        _494 = _493 + ((clamp((((dot(_326, _524) / _544) + (dot(_326, _525) / _546)) + ((2.0 * dot(_326, _534)) / _536)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _536) * _536) / max(_572 * _572, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_496].w * capsuleFrom[_496].w) / (_536 * _536)) + (((0.6366198062896728515625 * capsuleFrom[_496].w) / max(length(_524 + (_526 * _531)), capsuleFrom[_496].w)) * abs((dot(_525, _542) / _546) - (dot(_524, _542) / _544)))));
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
    float _586 = _274 * exp(-_460);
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
        _636 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_624, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _355, 0.0199999995529651641845703125 + _355, _624)));
        break;
    } while(false);
    vec3 _640 = (((_430 * (1.0 + surfaceMoreSky)) * _342) + ((_636 * _429) * ((_349 * _449.x) + vec3(_449.y * clamp(50.0 * _349.y, 0.0, 1.0))))) * _586;
    vec3 _672;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _646 = -_326;
        _672 = _640 + ((((((ambientCube[int(_646.x < 0.0)] * _363) + (ambientCube[(_646.y < 0.0) ? 3 : 2] * _370)) + (ambientCube[(_646.z < 0.0) ? 5 : 4] * _378)).xyz * surfaceGlow.w) * _342) * _586);
    }
    else
    {
        _672 = _640;
    }
    vec3 _1163;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _687;
        int _691;
        float _918;
        do
        {
            _687 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _688 = dFdx(_687);
            vec3 _689 = dFdy(_687);
            _691 = shadowsEnabled;
            if (_691 == 0)
            {
                _918 = 0.0;
                break;
            }
            float _695 = dot(_236, _354);
            if (_695 <= 0.0)
            {
                _918 = 1.0;
                break;
            }
            if (_687.z > 1.0)
            {
                _918 = 0.0;
                break;
            }
            float _706 = 1.0 - (32.0 * shadowTexel);
            vec2 _710 = _687.xy - vec2(0.5);
            vec2 _715 = abs((_710 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _719 = max(_715.x, _715.y) * 2.0;
            bool _726;
            if (_719 >= _706)
            {
                _726 = shadowCount > 1;
            }
            else
            {
                _726 = false;
            }
            int _727 = int(_726);
            bool _728 = false;
            bool _729 = true;
            float _745;
            if (!_726)
            {
                _745 = _719;
            }
            else
            {
                vec2 _740 = abs((_710 * shadowAreas[1].x) + shadowAreas[1].yz);
                _745 = max(_740.x, _740.y) * 2.0;
            }
            if (_745 >= _706)
            {
                _918 = 0.0;
                break;
            }
            float _754 = _688.x;
            float _755 = _689.y;
            float _757 = _688.y;
            float _758 = _689.x;
            float _761 = _688.z;
            float _763 = _689.z;
            vec3 _793 = vec3(_688.xy * shadowAreas[_727].x, _761);
            vec3 _798 = vec3(_689.xy * shadowAreas[_727].x, _763);
            int _801 = 0;
            int _802 = 0;
            float _808 = shadowTexel * 0.75;
            float _809 = _687.z - ((shadowTexelDepth / shadowAreas[_727].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_695 * _695, 1.0)) / _695, ((length(vec2((_761 * _755) - (_757 * _763), (_754 * _763) - (_761 * _758))) / max(abs((_754 * _755) - (_757 * _758)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _815 = abs(_793.xy) + abs(_798.xy);
            float _819 = max(max(_815.x, _815.y), 1.0000000116860974230803549289703e-07);
            float _822 = min(1.0, (10.0 * shadowTexel) / _819);
            float _823 = 0.560000002384185791015625 * _822;
            vec3 _824 = _793 * _823;
            float _825 = 0.189999997615814208984375 * _822;
            vec3 _826 = _793 * _825;
            vec3 _827 = _798 * _823;
            vec3 _828 = _798 * _825;
            float _830 = shadowTexel * (-0.75);
            vec3 _832 = (_826 + _827) + vec3(_830, _830, 0.0);
            vec2 _836 = vec2(float(_727 - 2 * (_727 / 2)), 0.0) + vec3(((_710 * shadowAreas[_727].x) + vec2(0.5)) + shadowAreas[_727].yz, _809).xy;
            vec3 _849 = (_824 - _828) + vec3(_808, _830, 0.0);
            vec3 _863 = (_828 - _824) + vec3(_830, _808, 0.0);
            vec3 _877 = (vec3(_808, _808, 0.0) - _826) - _827;
            float _890 = 2.5 * shadowTexel;
            float _901 = clamp(((((((textureLod(shadowMap, vec3((_836 + _832.xy) * shadowSpace, _809 + min(_832.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_836 + _849.xy) * shadowSpace, _809 + min(_849.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_836 + _863.xy) * shadowSpace, _809 + min(_863.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_836 + _877.xy) * shadowSpace, _809 + min(_877.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _890 / clamp(1.5 * _819, shadowTexel * 0.3125, _890), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _902 = 2;
            int _903 = 1;
            float _917;
            if ((_726 ? 2 : 1) < shadowCount)
            {
                _917 = 1.0 - _901;
            }
            else
            {
                _917 = (1.0 - _901) * clamp((_706 - _745) * 8.3333339691162109375, 0.0, 1.0);
            }
            _918 = _917;
            break;
        } while(false);
        float _919 = 1.0 - _918;
        bool _926;
        if (_691 != 0)
        {
            _926 = shadowCount == 0;
        }
        else
        {
            _926 = true;
        }
        bool _932;
        if (!_926)
        {
            _932 = _687.z > 1.0;
        }
        else
        {
            _932 = true;
        }
        bool _957;
        if (!_932)
        {
            int _938 = shadowCount - 1;
            vec2 _947 = abs(((_687.xy - vec2(0.5)) * shadowAreas[_938].x) + shadowAreas[_938].yz);
            _957 = (max(_947.x, _947.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _957 = true;
        }
        float _1081;
        if (_957)
        {
            float _963 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _965;
            _965 = 1.0;
            float _966;
            int _968 = 0;
            for (;;)
            {
                bool _978;
                if (_968 < 16)
                {
                    _978 = _968 < capsuleCount;
                }
                else
                {
                    _978 = false;
                }
                if (_978)
                {
                    vec3 _983 = capsuleBodies[_968].xyz - pass_TEXCOORD0;
                    vec3 _987 = _983 - (_354 * clamp(dot(_983, _354), 0.0, 10000.0));
                    if (dot(_987, _987) > (capsuleParts[_968].z * capsuleParts[_968].z))
                    {
                        _966 = _965;
                        int _969 = _968 + 1;
                        _965 = _966;
                        _968 = _969;
                        continue;
                    }
                    int _997 = int(capsuleParts[_968].x);
                    int _1000 = int(capsuleParts[_968].y);
                    float _1002;
                    _1002 = _965;
                    float _1003;
                    int _1005 = _997;
                    for (;;)
                    {
                        bool _1014;
                        if (_1005 < (_997 + _1000))
                        {
                            _1014 = _1005 < 96;
                        }
                        else
                        {
                            _1014 = false;
                        }
                        if (_1014)
                        {
                            float _1079;
                            do
                            {
                                vec3 _1022 = capsuleFrom[_1005].xyz - pass_TEXCOORD0;
                                vec3 _1026 = capsuleTo[_1005].xyz - capsuleFrom[_1005].xyz;
                                float _1028 = max(dot(_1026, _1026), 9.9999999392252902907785028219223e-09);
                                float _1029 = dot(_354, _1026);
                                float _1031 = dot(_1026, _1022);
                                float _1033 = _1028 - (_1029 * _1029);
                                vec3 _1038 = _1022 + (_1026 * clamp((-_1031) / _1028, 0.0, 1.0));
                                if (dot(_1038, _1038) < ((2.25 * capsuleFrom[_1005].w) * capsuleFrom[_1005].w))
                                {
                                    _1079 = 1.0;
                                    break;
                                }
                                float _1054;
                                if (_1033 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1054 = clamp(((dot(_354, _1022) * _1028) - (_1029 * _1031)) / _1033, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1054 = 0.0;
                                }
                                vec3 _1060 = _1022 + (_1026 * clamp(((_1029 * _1054) - _1031) / _1028, 0.0, 1.0));
                                float _1062 = clamp(dot(_354, _1060), 0.0, 10000.0);
                                float _1063 = max(_1062, capsuleFrom[_1005].w);
                                float _1067 = length(_1060 - (_354 * _1062)) / _1063;
                                float _1068 = capsuleFrom[_1005].w / _1063;
                                _1079 = 1.0 - clamp((min(_1067 + _1068, _963) - max(_1067 - _1068, -_963)) / (2.0 * _963), 0.0, 1.0);
                                break;
                            } while(false);
                            _1003 = _1002 * _1079;
                            _1002 = _1003;
                            _1005++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _966 = _1002;
                    int _969 = _968 + 1;
                    _965 = _966;
                    _968 = _969;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1081 = _919 * _965;
        }
        else
        {
            _1081 = _919;
        }
        float _1082 = dot(_326, _354);
        vec3 _1085 = normalize(_354 + _240);
        vec3 _1086 = cross(_326, _1085);
        float _1088 = clamp(dot(_354, _1085), 0.0, 1.0);
        float _1091 = clamp(dot(_326, _1085), 0.0, 1.0) * _356;
        float _1095 = _356 / (dot(_1086, _1086) + (_1091 * _1091));
        float _1159;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1159 = 1.0;
                break;
            }
            vec2 _1136 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1138 = abs(_1136 - vec2(0.5));
            _1159 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1136, 0.0).x, clamp((0.5 - max(_1138.x, _1138.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1163 = _672 + ((((sunColor * clamp(_1082, 0.0, 1.0)) * (_342 + (_349 * min((_1095 * _1095) / (max(_1088 * _1088, 0.100000001490116119384765625) * ((_356 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _342) * (surfaceGlow.w * clamp(-_1082, 0.0, 1.0)))) * (_1081 * _1159));
    }
    else
    {
        _1163 = _672;
    }
    vec3 _1165;
    _1165 = _1163;
    vec3 _1166;
    int _1168 = 0;
    for (;;)
    {
        bool _1178;
        if (_1168 < 32)
        {
            _1178 = _1168 < lightCount;
        }
        else
        {
            _1178 = false;
        }
        if (_1178)
        {
            vec3 _1183 = lightPlace[_1168].xyz - pass_TEXCOORD0;
            float _1184 = dot(_1183, _1183);
            float _1187 = lightPlace[_1168].w * lightPlace[_1168].w;
            if (_1184 < _1187)
            {
                int _1199 = int(lightColor[_1168].w) & 3;
                vec3 _1212;
                if (_1199 >= 2)
                {
                    _1212 = _1183 + (lightSide[_1168].xyz * clamp((-dot(_1183, lightSide[_1168].xyz)) / max(dot(lightSide[_1168].xyz, lightSide[_1168].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1212 = _1183;
                }
                float _1213 = dot(_1212, _1212);
                vec3 _1216 = _1212 * inversesqrt(max(_1213, 9.9999999747524270787835121154785e-07));
                float _1217 = _1184 / _1187;
                float _1220 = clamp(1.0 - (_1217 * _1217), 0.0, 1.0);
                float _1226 = (_1220 * _1220) / max(_1213, max(lightAim[_1168].w * lightAim[_1168].w, 0.00999999977648258209228515625));
                float _1250;
                if (_1199 == 1)
                {
                    float _1238 = clamp((dot(-_1216, lightAim[_1168].xyz) - lightSide[_1168].x) * lightSide[_1168].y, 0.0, 1.0);
                    _1250 = _1226 * (_1238 * _1238);
                }
                else
                {
                    float _1249;
                    if (_1199 == 2)
                    {
                        _1249 = _1226 * clamp(-dot(_1216, lightAim[_1168].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1249 = _1226;
                    }
                    _1250 = _1249;
                }
                bvec3 _1259 = bvec3((int(lightColor[_1168].w) & 64) != 0);
                vec3 _1264 = normalize(_1216 + _240);
                vec3 _1265 = cross(_326, _1264);
                float _1267 = clamp(dot(_1216, _1264), 0.0, 1.0);
                float _1270 = clamp(dot(_326, _1264), 0.0, 1.0) * _356;
                float _1274 = _356 / (dot(_1265, _1265) + (_1270 * _1270));
                vec3 _1286 = (min(lightColor[_1168].xyz * _1250, vec3(1000.0)) * clamp(dot(_326, _1216), 0.0, 1.0)) * (vec3(_1259.x ? vec3(0.0).x : _342.x, _1259.y ? vec3(0.0).y : _342.y, _1259.z ? vec3(0.0).z : _342.z) + (_349 * min((_1274 * _1274) / (max(_1267 * _1267, 0.100000001490116119384765625) * ((_356 * 4.0) + 2.0)), 64.0)));
                bool _1292;
                if (lightColor[_1168].w >= 128.0)
                {
                    _1292 = any(greaterThan(_1286, vec3(0.0)));
                }
                else
                {
                    _1292 = false;
                }
                vec3 _1421;
                if (_1292)
                {
                    float _1296 = max(length(_1183), 0.001000000047497451305389404296875);
                    vec3 _1298 = _1183 / vec3(_1296);
                    float _1303 = max(max(lightAim[_1168].w, 0.0199999995529651641845703125) / _1296, 0.00200000009499490261077880859375);
                    float _1305;
                    _1305 = 1.0;
                    float _1306;
                    int _1308 = 0;
                    for (;;)
                    {
                        bool _1318;
                        if (_1308 < 16)
                        {
                            _1318 = _1308 < capsuleCount;
                        }
                        else
                        {
                            _1318 = false;
                        }
                        if (_1318)
                        {
                            vec3 _1323 = capsuleBodies[_1308].xyz - pass_TEXCOORD0;
                            vec3 _1327 = _1323 - (_1298 * clamp(dot(_1323, _1298), 0.0, _1296));
                            if (dot(_1327, _1327) > (capsuleParts[_1308].z * capsuleParts[_1308].z))
                            {
                                _1306 = _1305;
                                int _1309 = _1308 + 1;
                                _1305 = _1306;
                                _1308 = _1309;
                                continue;
                            }
                            int _1337 = int(capsuleParts[_1308].x);
                            int _1340 = int(capsuleParts[_1308].y);
                            float _1342;
                            _1342 = _1305;
                            float _1343;
                            int _1345 = _1337;
                            for (;;)
                            {
                                bool _1354;
                                if (_1345 < (_1337 + _1340))
                                {
                                    _1354 = _1345 < 96;
                                }
                                else
                                {
                                    _1354 = false;
                                }
                                if (_1354)
                                {
                                    float _1419;
                                    do
                                    {
                                        vec3 _1362 = capsuleFrom[_1345].xyz - pass_TEXCOORD0;
                                        vec3 _1366 = capsuleTo[_1345].xyz - capsuleFrom[_1345].xyz;
                                        float _1368 = max(dot(_1366, _1366), 9.9999999392252902907785028219223e-09);
                                        float _1369 = dot(_1298, _1366);
                                        float _1371 = dot(_1366, _1362);
                                        float _1373 = _1368 - (_1369 * _1369);
                                        vec3 _1378 = _1362 + (_1366 * clamp((-_1371) / _1368, 0.0, 1.0));
                                        if (dot(_1378, _1378) < ((2.25 * capsuleFrom[_1345].w) * capsuleFrom[_1345].w))
                                        {
                                            _1419 = 1.0;
                                            break;
                                        }
                                        float _1394;
                                        if (_1373 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1394 = clamp(((dot(_1298, _1362) * _1368) - (_1369 * _1371)) / _1373, 0.0, _1296);
                                        }
                                        else
                                        {
                                            _1394 = 0.0;
                                        }
                                        vec3 _1400 = _1362 + (_1366 * clamp(((_1369 * _1394) - _1371) / _1368, 0.0, 1.0));
                                        float _1402 = clamp(dot(_1298, _1400), 0.0, _1296);
                                        float _1403 = max(_1402, capsuleFrom[_1345].w);
                                        float _1407 = length(_1400 - (_1298 * _1402)) / _1403;
                                        float _1408 = capsuleFrom[_1345].w / _1403;
                                        _1419 = 1.0 - clamp((min(_1407 + _1408, _1303) - max(_1407 - _1408, -_1303)) / (2.0 * _1303), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1343 = _1342 * _1419;
                                    _1342 = _1343;
                                    _1345++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1306 = _1342;
                            int _1309 = _1308 + 1;
                            _1305 = _1306;
                            _1308 = _1309;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1421 = _1286 * _1305;
                }
                else
                {
                    _1421 = _1286;
                }
                _1166 = _1165 + _1421;
            }
            else
            {
                _1166 = _1165;
            }
            _1165 = _1166;
            _1168++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1441;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1434 = texture(texture5, pass_TEXCOORD1).xyz;
        _1441 = surfaceGlow.xyz * (_1434 * ((_1434 * ((_1434 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1441 = surfaceGlow.xyz;
    }
    vec3 _1445 = (_1165 + _1441) * exposure;
    vec3 _1518;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1518 = _1445;
            break;
        }
        vec3 _1453 = pass_TEXCOORD0 - viewPos;
        float _1455 = max(length(_1453), 0.001000000047497451305389404296875);
        float _1457 = dot(_1453, sunDirection) / _1455;
        float _1460 = airAhead * airAhead;
        float _1466 = inversesqrt(max((1.0 + _1460) - ((2.0 * airAhead) * _1457), 9.9999997473787516355514526367188e-05));
        float _1495 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1498 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1499 = _1498 - _1495;
        float _1513;
        if (abs(_1499) > 0.001000000047497451305389404296875)
        {
            _1513 = (exp(-_1495) - exp(-_1498)) / _1499;
        }
        else
        {
            _1513 = exp(-_1495);
        }
        _1518 = mix(((airEven * (1.0 + (_1457 * _1457))) + (airForward * ((((1.0 - _1460) * _1466) * _1466) * _1466))) + airAround, _1445, exp((-airHides) * (_1455 * _1513)));
        break;
    } while(false);
    vec3 _1556;
    if (isUnbounded != 0)
    {
        _1556 = _1518;
    }
    else
    {
        vec3 _1555;
        do
        {
            float _1531 = max(_1518.x, max(_1518.y, _1518.z));
            if (_1531 < 0.7599999904632568359375)
            {
                _1555 = _1518;
                break;
            }
            float _1537 = 1.0 - (0.0576000027358531951904296875 / (_1531 + (-0.519999980926513671875)));
            _1555 = mix(mix(vec3(_1537), (_1518 * _1537) / vec3(_1531), vec3(1.0 / ((0.1500000059604644775390625 * (_1531 - _1537)) + 1.0))), mix(_1518, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1518, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1518)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1556 = _1555;
    }
    vec3 _1628;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1628 = _1556;
            break;
        }
        vec3 _1564 = pass_TEXCOORD0 - viewPos;
        float _1569 = sqrt(dot(_1564, _1564) * dot(sunDirection.xz, sunDirection.xz));
        float _1578;
        if (_1569 > 9.9999997473787516355514526367188e-05)
        {
            _1578 = clamp(dot(_1564.xz, sunDirection.xz) / _1569, 0.0, 1.0);
        }
        else
        {
            _1578 = 0.0;
        }
        float _1605 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1608 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1609 = _1608 - _1605;
        float _1623;
        if (abs(_1609) > 0.001000000047497451305389404296875)
        {
            _1623 = (exp(-_1605) - exp(-_1608)) / _1609;
        }
        else
        {
            _1623 = exp(-_1605);
        }
        _1628 = mix(mix(fogColor, fogSunColor, vec3(_1578)) + (fogGlow * pow(clamp(dot(normalize(_1564), sunDirection), 0.0, 1.0), 12.0)), _1556, vec3(exp(((-fogThickness) * length(_1564)) * _1623)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1628, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _225.w);
}
