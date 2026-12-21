// Made from lit_plain_capsules_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 4670ff699523de73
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

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
INSIDE in vec4 pass_TEXCOORD2;
INSIDE in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _219 = texture(texture0, pass_TEXCOORD1);
    vec4 _224 = (_219 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _225 = _224.w;
    if (_225 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _231 = _224.xyz;
    vec3 _236 = _231 * ((_231 * ((_231 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _241 = normalize(pass_TEXCOORD3);
    vec3 _245 = normalize(viewPos - pass_TEXCOORD0);
    float _258;
    if ((surfaceMaps & 1) != 0)
    {
        _258 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _258 = surfaceNumbers.x;
    }
    float _269;
    if ((surfaceMaps & 4) != 0)
    {
        _269 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _269 = surfaceNumbers.y;
    }
    float _279;
    if ((surfaceMaps & 8) != 0)
    {
        _279 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _279 = 1.0;
    }
    vec3 _331;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _294 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _295 = dFdx(pass_TEXCOORD0);
        vec2 _297 = dFdx(pass_TEXCOORD1);
        vec2 _298 = dFdy(pass_TEXCOORD1);
        vec3 _299 = cross(dFdy(pass_TEXCOORD0), _241);
        vec3 _300 = cross(_241, _295);
        vec3 _305 = (_299 * _297.x) + (_300 * _298.x);
        vec3 _310 = (_299 * _297.y) + (_300 * _298.y);
        float _319 = inversesqrt(max(max(dot(_305, _305), dot(_310, _310)), 9.9999996826552253889678874634872e-21)) * ((dot(_295, _299) < 0.0) ? (-1.0) : 1.0);
        _331 = normalize((((_305 * _319) * _294.x) - ((_310 * _319) * _294.y)) + (_241 * _294.z));
    }
    else
    {
        _331 = _241;
    }
    float _332 = clamp(_269, 0.07999999821186065673828125, 1.0);
    vec3 _333 = dFdx(_331);
    vec3 _334 = dFdy(_331);
    float _339 = _332 * _332;
    float _345 = sqrt(sqrt(clamp((_339 * _339) + min(0.25 * (dot(_333, _333) + dot(_334, _334)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _347 = _236 * (1.0 - _258);
    vec3 _349 = mix(vec3(0.039999999105930328369140625), _236, vec3(_258));
    vec3 _354 = normalize(sunDirection);
    float _355 = _345 * _345;
    float _356 = max(_355, 0.02999999932944774627685546875);
    vec3 _357 = _331 * _331;
    vec3 _381 = (((ambientCube[int(_331.x < 0.0)] * _357.x) + (ambientCube[(_331.y < 0.0) ? 3 : 2] * _357.y)) + (ambientCube[(_331.z < 0.0) ? 5 : 4] * _357.z)).xyz;
    float _429;
    vec3 _430;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _390 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _395 = _241 * _241;
        vec3 _423 = ((_390 * _390) * bakedRange) * clamp(_381 / max((((ambientCube[int(_241.x < 0.0)] * _395.x) + (ambientCube[(_241.y < 0.0) ? 3 : 2] * _395.y)) + (ambientCube[(_241.z < 0.0) ? 5 : 4] * _395.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _429 = clamp(dot(_423, vec3(0.333000004291534423828125)) / max(dot(_381, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _430 = _423;
    }
    else
    {
        _429 = 1.0;
        _430 = _381;
    }
    vec3 _432 = reflect(-_245, _331);
    vec4 _434 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _345) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _435 = _434.x;
    vec2 _445 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_435 * _435, exp2((-9.27999973297119140625) * max(dot(_331, _245), 0.001000000047497451305389404296875))) * _435) + _434.y)) + _434.zw;
    float _456;
    _456 = 0.0;
    float _457;
    int _459 = 0;
    for (;;)
    {
        bool _469;
        if (_459 < 16)
        {
            _469 = _459 < capsuleCount;
        }
        else
        {
            _469 = false;
        }
        if (_469)
        {
            vec3 _474 = capsuleBodies[_459].xyz - pass_TEXCOORD0;
            if (dot(_474, _474) > (capsuleBodies[_459].w * capsuleBodies[_459].w))
            {
                _457 = _456;
                int _460 = _459 + 1;
                _456 = _457;
                _459 = _460;
                continue;
            }
            int _484 = int(capsuleParts[_459].x);
            int _487 = int(capsuleParts[_459].y);
            float _489;
            _489 = _456;
            float _490;
            int _492 = _484;
            for (;;)
            {
                bool _501;
                if (_492 < (_484 + _487))
                {
                    _501 = _492 < 96;
                }
                else
                {
                    _501 = false;
                }
                if (_501)
                {
                    vec3 _511 = ((capsuleFrom[_492].xyz + capsuleTo[_492].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_511, _511) < (capsuleTo[_492].w * capsuleTo[_492].w))
                    {
                        vec3 _520 = capsuleFrom[_492].xyz - pass_TEXCOORD0;
                        vec3 _521 = capsuleTo[_492].xyz - pass_TEXCOORD0;
                        vec3 _522 = _521 - _520;
                        float _524 = max(dot(_522, _522), 9.9999999392252902907785028219223e-09);
                        float _527 = (-dot(_520, _522)) / _524;
                        vec3 _530 = _520 + (_522 * clamp(_527, 0.0, 1.0));
                        float _532 = max(length(_530), capsuleFrom[_492].w);
                        float _537 = inversesqrt(_524);
                        vec3 _538 = _522 * _537;
                        float _540 = max(length(_520), capsuleFrom[_492].w);
                        float _542 = max(length(_521), capsuleFrom[_492].w);
                        float _568 = capsuleTo[_492].w - ((0.5 * _524) * _537);
                        _490 = _489 + ((clamp((((dot(_331, _520) / _540) + (dot(_331, _521) / _542)) + ((2.0 * dot(_331, _530)) / _532)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _532) * _532) / max(_568 * _568, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_492].w * capsuleFrom[_492].w) / (_532 * _532)) + (((0.6366198062896728515625 * capsuleFrom[_492].w) / max(length(_520 + (_522 * _527)), capsuleFrom[_492].w)) * abs((dot(_521, _538) / _542) - (dot(_520, _538) / _540)))));
                    }
                    else
                    {
                        _490 = _489;
                    }
                    _489 = _490;
                    _492++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _457 = _489;
            int _460 = _459 + 1;
            _456 = _457;
            _459 = _460;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _632;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _591 = _432 * _432;
            _632 = (((ambientCube[int(_432.x < 0.0)] * _591.x) + (ambientCube[(_432.y < 0.0) ? 3 : 2] * _591.y)) + (ambientCube[(_432.z < 0.0) ? 5 : 4] * _591.z)).xyz;
            break;
        }
        float _620 = _432.y;
        _632 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_620, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _355, 0.0199999995529651641845703125 + _355, _620)));
        break;
    } while(false);
    vec3 _636 = ((_430 * _347) + ((_632 * _429) * ((_349 * _445.x) + vec3(_445.y * clamp(50.0 * _349.y, 0.0, 1.0))))) * (_279 * exp(-_456));
    vec3 _1121;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _651;
        int _655;
        float _882;
        do
        {
            _651 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _652 = dFdx(_651);
            vec3 _653 = dFdy(_651);
            _655 = shadowsEnabled;
            if (_655 == 0)
            {
                _882 = 0.0;
                break;
            }
            float _659 = dot(_241, _354);
            if (_659 <= 0.0)
            {
                _882 = 1.0;
                break;
            }
            if (_651.z > 1.0)
            {
                _882 = 0.0;
                break;
            }
            float _670 = 1.0 - (32.0 * shadowTexel);
            vec2 _674 = _651.xy - vec2(0.5);
            vec2 _679 = abs((_674 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _683 = max(_679.x, _679.y) * 2.0;
            bool _690;
            if (_683 >= _670)
            {
                _690 = shadowCount > 1;
            }
            else
            {
                _690 = false;
            }
            int _691 = int(_690);
            bool _692 = false;
            bool _693 = true;
            float _709;
            if (!_690)
            {
                _709 = _683;
            }
            else
            {
                vec2 _704 = abs((_674 * shadowAreas[1].x) + shadowAreas[1].yz);
                _709 = max(_704.x, _704.y) * 2.0;
            }
            if (_709 >= _670)
            {
                _882 = 0.0;
                break;
            }
            float _718 = _652.x;
            float _719 = _653.y;
            float _721 = _652.y;
            float _722 = _653.x;
            float _725 = _652.z;
            float _727 = _653.z;
            vec3 _757 = vec3(_652.xy * shadowAreas[_691].x, _725);
            vec3 _762 = vec3(_653.xy * shadowAreas[_691].x, _727);
            int _765 = 0;
            int _766 = 0;
            float _772 = shadowTexel * 0.75;
            float _773 = _651.z - ((shadowTexelDepth / shadowAreas[_691].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_659 * _659, 1.0)) / _659, ((length(vec2((_725 * _719) - (_721 * _727), (_718 * _727) - (_725 * _722))) / max(abs((_718 * _719) - (_721 * _722)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _779 = abs(_757.xy) + abs(_762.xy);
            float _783 = max(max(_779.x, _779.y), 1.0000000116860974230803549289703e-07);
            float _786 = min(1.0, (10.0 * shadowTexel) / _783);
            float _787 = 0.560000002384185791015625 * _786;
            vec3 _788 = _757 * _787;
            float _789 = 0.189999997615814208984375 * _786;
            vec3 _790 = _757 * _789;
            vec3 _791 = _762 * _787;
            vec3 _792 = _762 * _789;
            float _794 = shadowTexel * (-0.75);
            vec3 _796 = (_790 + _791) + vec3(_794, _794, 0.0);
            vec2 _800 = vec2(float(_691 - 2 * (_691 / 2)), 0.0) + vec3(((_674 * shadowAreas[_691].x) + vec2(0.5)) + shadowAreas[_691].yz, _773).xy;
            vec3 _813 = (_788 - _792) + vec3(_772, _794, 0.0);
            vec3 _827 = (_792 - _788) + vec3(_794, _772, 0.0);
            vec3 _841 = (vec3(_772, _772, 0.0) - _790) - _791;
            float _854 = 2.5 * shadowTexel;
            float _865 = clamp(((((((textureLod(shadowMap, vec3((_800 + _796.xy) * shadowSpace, _773 + min(_796.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_800 + _813.xy) * shadowSpace, _773 + min(_813.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_800 + _827.xy) * shadowSpace, _773 + min(_827.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_800 + _841.xy) * shadowSpace, _773 + min(_841.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _854 / clamp(1.5 * _783, shadowTexel * 0.3125, _854), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _866 = 2;
            int _867 = 1;
            float _881;
            if ((_690 ? 2 : 1) < shadowCount)
            {
                _881 = 1.0 - _865;
            }
            else
            {
                _881 = (1.0 - _865) * clamp((_670 - _709) * 8.3333339691162109375, 0.0, 1.0);
            }
            _882 = _881;
            break;
        } while(false);
        float _883 = 1.0 - _882;
        bool _890;
        if (_655 != 0)
        {
            _890 = shadowCount == 0;
        }
        else
        {
            _890 = true;
        }
        bool _896;
        if (!_890)
        {
            _896 = _651.z > 1.0;
        }
        else
        {
            _896 = true;
        }
        bool _921;
        if (!_896)
        {
            int _902 = shadowCount - 1;
            vec2 _911 = abs(((_651.xy - vec2(0.5)) * shadowAreas[_902].x) + shadowAreas[_902].yz);
            _921 = (max(_911.x, _911.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _921 = true;
        }
        float _1045;
        if (_921)
        {
            float _927 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _929;
            _929 = 1.0;
            float _930;
            int _932 = 0;
            for (;;)
            {
                bool _942;
                if (_932 < 16)
                {
                    _942 = _932 < capsuleCount;
                }
                else
                {
                    _942 = false;
                }
                if (_942)
                {
                    vec3 _947 = capsuleBodies[_932].xyz - pass_TEXCOORD0;
                    vec3 _951 = _947 - (_354 * clamp(dot(_947, _354), 0.0, 10000.0));
                    if (dot(_951, _951) > (capsuleParts[_932].z * capsuleParts[_932].z))
                    {
                        _930 = _929;
                        int _933 = _932 + 1;
                        _929 = _930;
                        _932 = _933;
                        continue;
                    }
                    int _961 = int(capsuleParts[_932].x);
                    int _964 = int(capsuleParts[_932].y);
                    float _966;
                    _966 = _929;
                    float _967;
                    int _969 = _961;
                    for (;;)
                    {
                        bool _978;
                        if (_969 < (_961 + _964))
                        {
                            _978 = _969 < 96;
                        }
                        else
                        {
                            _978 = false;
                        }
                        if (_978)
                        {
                            float _1043;
                            do
                            {
                                vec3 _986 = capsuleFrom[_969].xyz - pass_TEXCOORD0;
                                vec3 _990 = capsuleTo[_969].xyz - capsuleFrom[_969].xyz;
                                float _992 = max(dot(_990, _990), 9.9999999392252902907785028219223e-09);
                                float _993 = dot(_354, _990);
                                float _995 = dot(_990, _986);
                                float _997 = _992 - (_993 * _993);
                                vec3 _1002 = _986 + (_990 * clamp((-_995) / _992, 0.0, 1.0));
                                if (dot(_1002, _1002) < ((2.25 * capsuleFrom[_969].w) * capsuleFrom[_969].w))
                                {
                                    _1043 = 1.0;
                                    break;
                                }
                                float _1018;
                                if (_997 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1018 = clamp(((dot(_354, _986) * _992) - (_993 * _995)) / _997, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1018 = 0.0;
                                }
                                vec3 _1024 = _986 + (_990 * clamp(((_993 * _1018) - _995) / _992, 0.0, 1.0));
                                float _1026 = clamp(dot(_354, _1024), 0.0, 10000.0);
                                float _1027 = max(_1026, capsuleFrom[_969].w);
                                float _1031 = length(_1024 - (_354 * _1026)) / _1027;
                                float _1032 = capsuleFrom[_969].w / _1027;
                                _1043 = 1.0 - clamp((min(_1031 + _1032, _927) - max(_1031 - _1032, -_927)) / (2.0 * _927), 0.0, 1.0);
                                break;
                            } while(false);
                            _967 = _966 * _1043;
                            _966 = _967;
                            _969++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _930 = _966;
                    int _933 = _932 + 1;
                    _929 = _930;
                    _932 = _933;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1045 = _883 * _929;
        }
        else
        {
            _1045 = _883;
        }
        vec3 _1049 = normalize(_354 + _245);
        vec3 _1050 = cross(_331, _1049);
        float _1052 = clamp(dot(_354, _1049), 0.0, 1.0);
        float _1055 = clamp(dot(_331, _1049), 0.0, 1.0) * _356;
        float _1059 = _356 / (dot(_1050, _1050) + (_1055 * _1055));
        float _1117;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1117 = 1.0;
                break;
            }
            vec2 _1094 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1096 = abs(_1094 - vec2(0.5));
            _1117 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1094, 0.0).x, clamp((0.5 - max(_1096.x, _1096.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1121 = _636 + (((sunColor * clamp(dot(_331, _354), 0.0, 1.0)) * (_347 + (_349 * min((_1059 * _1059) / (max(_1052 * _1052, 0.100000001490116119384765625) * ((_356 * 4.0) + 2.0)), 64.0)))) * (_1045 * _1117));
    }
    else
    {
        _1121 = _636;
    }
    vec3 _1123;
    _1123 = _1121;
    vec3 _1124;
    int _1126 = 0;
    for (;;)
    {
        bool _1136;
        if (_1126 < 32)
        {
            _1136 = _1126 < lightCount;
        }
        else
        {
            _1136 = false;
        }
        if (_1136)
        {
            vec3 _1141 = lightPlace[_1126].xyz - pass_TEXCOORD0;
            float _1142 = dot(_1141, _1141);
            float _1145 = lightPlace[_1126].w * lightPlace[_1126].w;
            if (_1142 < _1145)
            {
                int _1156 = int(lightColor[_1126].w);
                int _1157 = _1156 & 3;
                vec3 _1170;
                if (_1157 >= 2)
                {
                    _1170 = _1141 + (lightSide[_1126].xyz * clamp((-dot(_1141, lightSide[_1126].xyz)) / max(dot(lightSide[_1126].xyz, lightSide[_1126].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1170 = _1141;
                }
                float _1171 = dot(_1170, _1170);
                vec3 _1174 = _1170 * inversesqrt(max(_1171, 9.9999999747524270787835121154785e-07));
                float _1175 = _1142 / _1145;
                float _1178 = clamp(1.0 - (_1175 * _1175), 0.0, 1.0);
                float _1184 = (_1178 * _1178) / max(_1171, max(lightAim[_1126].w * lightAim[_1126].w, 0.00999999977648258209228515625));
                float _1208;
                if (_1157 == 1)
                {
                    float _1196 = clamp((dot(-_1174, lightAim[_1126].xyz) - lightSide[_1126].x) * lightSide[_1126].y, 0.0, 1.0);
                    _1208 = _1184 * (_1196 * _1196);
                }
                else
                {
                    float _1207;
                    if (_1157 == 2)
                    {
                        _1207 = _1184 * clamp(-dot(_1174, lightAim[_1126].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1207 = _1184;
                    }
                    _1208 = _1207;
                }
                bvec3 _1211 = bvec3((_1156 & 64) != 0);
                vec3 _1219 = normalize(_1174 + _245);
                vec3 _1220 = cross(_331, _1219);
                float _1222 = clamp(dot(_1174, _1219), 0.0, 1.0);
                float _1225 = clamp(dot(_331, _1219), 0.0, 1.0) * _356;
                float _1229 = _356 / (dot(_1220, _1220) + (_1225 * _1225));
                vec3 _1241 = (min(lightColor[_1126].xyz * _1208, vec3(1000.0)) * clamp(dot(_331, _1174), 0.0, 1.0)) * (vec3(_1211.x ? vec3(0.0).x : _347.x, _1211.y ? vec3(0.0).y : _347.y, _1211.z ? vec3(0.0).z : _347.z) + (_349 * min((_1229 * _1229) / (max(_1222 * _1222, 0.100000001490116119384765625) * ((_356 * 4.0) + 2.0)), 64.0)));
                bool _1249;
                if (lightColor[_1126].w >= 128.0)
                {
                    _1249 = any(greaterThan(_1241, vec3(0.0)));
                }
                else
                {
                    _1249 = false;
                }
                vec3 _1378;
                if (_1249)
                {
                    float _1253 = max(length(_1141), 0.001000000047497451305389404296875);
                    vec3 _1255 = _1141 / vec3(_1253);
                    float _1260 = max(max(lightAim[_1126].w, 0.0199999995529651641845703125) / _1253, 0.00200000009499490261077880859375);
                    float _1262;
                    _1262 = 1.0;
                    float _1263;
                    int _1265 = 0;
                    for (;;)
                    {
                        bool _1275;
                        if (_1265 < 16)
                        {
                            _1275 = _1265 < capsuleCount;
                        }
                        else
                        {
                            _1275 = false;
                        }
                        if (_1275)
                        {
                            vec3 _1280 = capsuleBodies[_1265].xyz - pass_TEXCOORD0;
                            vec3 _1284 = _1280 - (_1255 * clamp(dot(_1280, _1255), 0.0, _1253));
                            if (dot(_1284, _1284) > (capsuleParts[_1265].z * capsuleParts[_1265].z))
                            {
                                _1263 = _1262;
                                int _1266 = _1265 + 1;
                                _1262 = _1263;
                                _1265 = _1266;
                                continue;
                            }
                            int _1294 = int(capsuleParts[_1265].x);
                            int _1297 = int(capsuleParts[_1265].y);
                            float _1299;
                            _1299 = _1262;
                            float _1300;
                            int _1302 = _1294;
                            for (;;)
                            {
                                bool _1311;
                                if (_1302 < (_1294 + _1297))
                                {
                                    _1311 = _1302 < 96;
                                }
                                else
                                {
                                    _1311 = false;
                                }
                                if (_1311)
                                {
                                    float _1376;
                                    do
                                    {
                                        vec3 _1319 = capsuleFrom[_1302].xyz - pass_TEXCOORD0;
                                        vec3 _1323 = capsuleTo[_1302].xyz - capsuleFrom[_1302].xyz;
                                        float _1325 = max(dot(_1323, _1323), 9.9999999392252902907785028219223e-09);
                                        float _1326 = dot(_1255, _1323);
                                        float _1328 = dot(_1323, _1319);
                                        float _1330 = _1325 - (_1326 * _1326);
                                        vec3 _1335 = _1319 + (_1323 * clamp((-_1328) / _1325, 0.0, 1.0));
                                        if (dot(_1335, _1335) < ((2.25 * capsuleFrom[_1302].w) * capsuleFrom[_1302].w))
                                        {
                                            _1376 = 1.0;
                                            break;
                                        }
                                        float _1351;
                                        if (_1330 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1351 = clamp(((dot(_1255, _1319) * _1325) - (_1326 * _1328)) / _1330, 0.0, _1253);
                                        }
                                        else
                                        {
                                            _1351 = 0.0;
                                        }
                                        vec3 _1357 = _1319 + (_1323 * clamp(((_1326 * _1351) - _1328) / _1325, 0.0, 1.0));
                                        float _1359 = clamp(dot(_1255, _1357), 0.0, _1253);
                                        float _1360 = max(_1359, capsuleFrom[_1302].w);
                                        float _1364 = length(_1357 - (_1255 * _1359)) / _1360;
                                        float _1365 = capsuleFrom[_1302].w / _1360;
                                        _1376 = 1.0 - clamp((min(_1364 + _1365, _1260) - max(_1364 - _1365, -_1260)) / (2.0 * _1260), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1300 = _1299 * _1376;
                                    _1299 = _1300;
                                    _1302++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1263 = _1299;
                            int _1266 = _1265 + 1;
                            _1262 = _1263;
                            _1265 = _1266;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1378 = _1241 * _1262;
                }
                else
                {
                    _1378 = _1241;
                }
                _1124 = _1123 + _1378;
            }
            else
            {
                _1124 = _1123;
            }
            _1123 = _1124;
            _1126++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1398;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1391 = texture(texture5, pass_TEXCOORD1).xyz;
        _1398 = surfaceGlow.xyz * (_1391 * ((_1391 * ((_1391 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1398 = surfaceGlow.xyz;
    }
    vec3 _1402 = (_1123 + _1398) * exposure;
    vec3 _1475;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1475 = _1402;
            break;
        }
        vec3 _1410 = pass_TEXCOORD0 - viewPos;
        float _1412 = max(length(_1410), 0.001000000047497451305389404296875);
        float _1414 = dot(_1410, sunDirection) / _1412;
        float _1417 = airAhead * airAhead;
        float _1423 = inversesqrt(max((1.0 + _1417) - ((2.0 * airAhead) * _1414), 9.9999997473787516355514526367188e-05));
        float _1452 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1455 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1456 = _1455 - _1452;
        float _1470;
        if (abs(_1456) > 0.001000000047497451305389404296875)
        {
            _1470 = (exp(-_1452) - exp(-_1455)) / _1456;
        }
        else
        {
            _1470 = exp(-_1452);
        }
        _1475 = mix(((airEven * (1.0 + (_1414 * _1414))) + (airForward * ((((1.0 - _1417) * _1423) * _1423) * _1423))) + airAround, _1402, exp((-airHides) * (_1412 * _1470)));
        break;
    } while(false);
    vec3 _1513;
    if (isUnbounded != 0)
    {
        _1513 = _1475;
    }
    else
    {
        vec3 _1512;
        do
        {
            float _1488 = max(_1475.x, max(_1475.y, _1475.z));
            if (_1488 < 0.7599999904632568359375)
            {
                _1512 = _1475;
                break;
            }
            float _1494 = 1.0 - (0.0576000027358531951904296875 / (_1488 + (-0.519999980926513671875)));
            _1512 = mix(mix(vec3(_1494), (_1475 * _1494) / vec3(_1488), vec3(1.0 / ((0.1500000059604644775390625 * (_1488 - _1494)) + 1.0))), mix(_1475, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1475, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1475)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1513 = _1512;
    }
    vec3 _1585;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1585 = _1513;
            break;
        }
        vec3 _1521 = pass_TEXCOORD0 - viewPos;
        float _1526 = sqrt(dot(_1521, _1521) * dot(sunDirection.xz, sunDirection.xz));
        float _1535;
        if (_1526 > 9.9999997473787516355514526367188e-05)
        {
            _1535 = clamp(dot(_1521.xz, sunDirection.xz) / _1526, 0.0, 1.0);
        }
        else
        {
            _1535 = 0.0;
        }
        float _1562 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1565 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1566 = _1565 - _1562;
        float _1580;
        if (abs(_1566) > 0.001000000047497451305389404296875)
        {
            _1580 = (exp(-_1562) - exp(-_1565)) / _1566;
        }
        else
        {
            _1580 = exp(-_1562);
        }
        _1585 = mix(mix(fogColor, fogSunColor, vec3(_1535)) + (fogGlow * pow(clamp(dot(normalize(_1521), sunDirection), 0.0, 1.0), 12.0)), _1513, vec3(exp(((-fogThickness) * length(_1521)) * _1580)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1585, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _225);
}
