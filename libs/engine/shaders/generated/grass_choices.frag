// Made from grass_choices.frag.hlsl by tools/build_shaders.py; edit that file instead. 6af144dcd650d644
uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec4 surfaceGlow;
uniform int grassShines;
uniform int grassHasNooks;
uniform int grassHasLampShadows;
uniform int grassHasSoftShadows;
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
uniform vec4 waterLightPlaces[4];
uniform vec4 waterTiles[4];
uniform vec4 waterTakes[4];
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
uniform sampler2D reflectionMap;
uniform sampler2D nookMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2DShadow lightShadowMap;
uniform sampler2D mistMap;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _258;
    if (surfaceGlow.w <= 0.0)
    {
        _258 = mix(vec3(1.0), colDiffuse.xyz * texture(texture0, pass_TEXCOORD1).xyz, vec3(pass_TEXCOORD2.w));
    }
    else
    {
        _258 = colDiffuse.xyz;
    }
    vec3 _261 = _258 * clamp(pass_TEXCOORD2.xyz, vec3(0.0), vec3(1.0));
    vec3 _266 = _261 * ((_261 * ((_261 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _267 = normalize(pass_TEXCOORD3);
    vec3 _268 = _267 * _267;
    float _274 = _268.x;
    float _281 = _268.y;
    float _289 = _268.z;
    vec3 _297 = -_267;
    vec3 _321 = _266 * (((((ambientCube[int(_267.x < 0.0)] * _274) + (ambientCube[(_267.y < 0.0) ? 3 : 2] * _281)) + (ambientCube[(_267.z < 0.0) ? 5 : 4] * _289)).xyz * (1.0 + surfaceMoreSky)) + ((((ambientCube[int(_297.x < 0.0)] * _274) + (ambientCube[(_297.y < 0.0) ? 3 : 2] * _281)) + (ambientCube[(_297.z < 0.0) ? 5 : 4] * _289)).xyz * surfaceGlow.w));
    vec3 _325 = normalize(viewPos - pass_TEXCOORD0);
    float _328 = clamp(surfaceNumbers.y, 0.07999999821186065673828125, 1.0);
    vec3 _329 = dFdx(_267);
    vec3 _330 = dFdy(_267);
    float _335 = _328 * _328;
    float _341 = sqrt(sqrt(clamp((_335 * _335) + min(0.25 * (dot(_329, _329) + dot(_330, _330)), 0.180000007152557373046875), 0.0, 1.0)));
    float _344 = 1.0 - surfaceDullness;
    vec3 _346 = vec3(0.039999999105930328369140625 * _344);
    float _348 = max(dot(_267, _325), 0.001000000047497451305389404296875);
    bool _351 = grassShines != 0;
    vec3 _536;
    if (_351)
    {
        vec3 _355 = reflect(-_325, _267);
        bool _364;
        if (skyRow >= 0)
        {
            _364 = bakedRange <= 0.0;
        }
        else
        {
            _364 = false;
        }
        vec3 _512;
        if (_364)
        {
            float _371 = clamp((_341 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
            float _373 = min(floor(_371), 4.0);
            float _375 = exp2(-_373);
            vec2 _378 = vec2(2.0, reflectionRows);
            float _381 = reflectionSize * _375;
            vec3 _391 = _355 / vec3((abs(_355.x) + abs(_355.y)) + abs(_355.z));
            vec2 _398 = vec2((_391.x < 0.0) ? (-1.0) : 1.0, (_391.z < 0.0) ? (-1.0) : 1.0);
            bool _400 = _391.y >= 0.0;
            vec2 _409;
            if (_400)
            {
                _409 = _391.xz;
            }
            else
            {
                _409 = (vec2(1.0) - abs(_391.zx)) * _398;
            }
            float _419 = float(skyRow);
            float _430 = exp2((-1.0) - _373);
            float _431 = reflectionSize * _430;
            vec2 _440;
            if (_400)
            {
                _440 = _391.xz;
            }
            else
            {
                _440 = (vec2(1.0) - abs(_391.zx)) * _398;
            }
            _512 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _375), _419) + ((((((_409 * 0.5) + vec2(0.5)) * (_381 - 2.0)) + vec2(1.0)) / vec2(_381)) * _375)) / _378, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _430), _419) + ((((((_440 * 0.5) + vec2(0.5)) * (_431 - 2.0)) + vec2(1.0)) / vec2(_431)) * _430)) / _378, 0.0).xyz, vec3(_371 - _373));
        }
        else
        {
            vec3 _511;
            do
            {
                if (bakedRange > 0.0)
                {
                    vec3 _469 = _355 * _355;
                    _511 = (((ambientCube[int(_355.x < 0.0)] * _469.x) + (ambientCube[(_355.y < 0.0) ? 3 : 2] * _469.y)) + (ambientCube[(_355.z < 0.0) ? 5 : 4] * _469.z)).xyz;
                    break;
                }
                float _498 = _355.y;
                float _503 = _341 * _341;
                _511 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_498, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _503, 0.0199999995529651641845703125 + _503, _498)));
                break;
            } while(false);
            _512 = _511;
        }
        vec4 _514 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _341) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
        float _515 = _514.x;
        vec2 _525 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_515 * _515, exp2((-9.27999973297119140625) * _348)) * _515) + _514.y)) + _514.zw;
        _536 = _321 + (_512 * ((_346 * _525.x) + vec3(_525.y * clamp(_344 * 2.0, 0.0, 1.0))));
    }
    else
    {
        _536 = _321;
    }
    vec3 _605;
    if (grassHasNooks != 0)
    {
        float _546 = dot(pass_TEXCOORD0 - viewPos, viewForward);
        float _603;
        do
        {
            if (nookPlace.z <= 0.0)
            {
                _603 = 1.0;
                break;
            }
            vec2 _560 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
            vec2 _561 = floor(_560);
            vec2 _562 = _560 - _561;
            float _564;
            float _567;
            _564 = 0.0;
            _567 = 0.0;
            for (int _569 = 0; _569 < 4; )
            {
                vec2 _577 = vec2(float(_569 - 2 * (_569 / 2)), float(_569 / 2));
                vec4 _586 = textureLod(nookMap, ((_561 + _577) + vec2(0.5)) * nookTexel, 0.0);
                vec2 _588 = mix(vec2(1.0) - _562, _562, _577);
                float _599 = ((_588.x * _588.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_586.y - _546) / max(_546, 0.100000001490116119384765625)));
                _564 += _599;
                _567 += (_586.x * _599);
                _569++;
                continue;
            }
            _603 = _567 / _564;
            break;
        } while(false);
        _605 = _536 * _603;
    }
    else
    {
        _605 = _536;
    }
    float _607;
    _607 = 0.0;
    float _608;
    int _610 = 0;
    for (;;)
    {
        bool _620;
        if (_610 < 16)
        {
            _620 = _610 < capsuleCount;
        }
        else
        {
            _620 = false;
        }
        if (_620)
        {
            vec3 _625 = capsuleBodies[_610].xyz - pass_TEXCOORD0;
            if (dot(_625, _625) > (capsuleBodies[_610].w * capsuleBodies[_610].w))
            {
                _608 = _607;
                int _611 = _610 + 1;
                _607 = _608;
                _610 = _611;
                continue;
            }
            int _635 = int(capsuleParts[_610].x);
            int _638 = int(capsuleParts[_610].y);
            float _640;
            _640 = _607;
            float _641;
            int _643 = _635;
            for (;;)
            {
                bool _652;
                if (_643 < (_635 + _638))
                {
                    _652 = _643 < 96;
                }
                else
                {
                    _652 = false;
                }
                if (_652)
                {
                    vec3 _662 = ((capsuleFrom[_643].xyz + capsuleTo[_643].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_662, _662) < (capsuleTo[_643].w * capsuleTo[_643].w))
                    {
                        vec3 _671 = capsuleFrom[_643].xyz - pass_TEXCOORD0;
                        vec3 _672 = capsuleTo[_643].xyz - pass_TEXCOORD0;
                        vec3 _673 = _672 - _671;
                        float _675 = max(dot(_673, _673), 9.9999999392252902907785028219223e-09);
                        float _678 = (-dot(_671, _673)) / _675;
                        vec3 _681 = _671 + (_673 * clamp(_678, 0.0, 1.0));
                        float _683 = max(length(_681), capsuleFrom[_643].w);
                        float _688 = inversesqrt(_675);
                        vec3 _689 = _673 * _688;
                        float _691 = max(length(_671), capsuleFrom[_643].w);
                        float _693 = max(length(_672), capsuleFrom[_643].w);
                        float _719 = capsuleTo[_643].w - ((0.5 * _675) * _688);
                        _641 = _640 + ((clamp((((dot(_267, _671) / _691) + (dot(_267, _672) / _693)) + ((2.0 * dot(_267, _681)) / _683)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _683) * _683) / max(_719 * _719, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_643].w * capsuleFrom[_643].w) / (_683 * _683)) + (((0.6366198062896728515625 * capsuleFrom[_643].w) / max(length(_671 + (_673 * _678)), capsuleFrom[_643].w)) * abs((dot(_672, _689) / _693) - (dot(_671, _689) / _691)))));
                    }
                    else
                    {
                        _641 = _640;
                    }
                    _640 = _641;
                    _643++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _608 = _640;
            int _611 = _610 + 1;
            _607 = _608;
            _610 = _611;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _733 = _605 * exp(-_607);
    vec3 _1235;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _752;
        bool _755;
        vec3 _742 = normalize(sunDirection);
        float _956;
        do
        {
            _752 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            _755 = shadowsEnabled != 0;
            bool _761;
            if (_755)
            {
                _761 = shadowCount == 0;
            }
            else
            {
                _761 = true;
            }
            bool _767;
            if (!_761)
            {
                _767 = _752.z > 1.0;
            }
            else
            {
                _767 = true;
            }
            if (_767)
            {
                _956 = 0.0;
                break;
            }
            float _773 = 1.0 - (32.0 * shadowTexel);
            vec2 _777 = _752.xy - vec2(0.5);
            vec2 _782 = abs((_777 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _786 = max(_782.x, _782.y) * 2.0;
            bool _793;
            if (_786 >= _773)
            {
                _793 = shadowCount > 1;
            }
            else
            {
                _793 = false;
            }
            bool _795 = false;
            bool _796 = true;
            float _812;
            if (!_793)
            {
                _812 = _786;
            }
            else
            {
                vec2 _807 = abs((_777 * shadowAreas[1].x) + shadowAreas[1].yz);
                _812 = max(_807.x, _807.y) * 2.0;
            }
            bool _819;
            if (_812 >= _773)
            {
                _819 = shadowCount > 2;
            }
            else
            {
                _819 = false;
            }
            float _833;
            if (_819)
            {
                vec2 _828 = abs((_777 * shadowAreas[2].x) + shadowAreas[2].yz);
                _833 = max(_828.x, _828.y) * 2.0;
            }
            else
            {
                _833 = _812;
            }
            bool _841;
            if (_833 >= _773)
            {
                _841 = shadowCount > 3;
            }
            else
            {
                _841 = false;
            }
            float _855;
            if (_841)
            {
                vec2 _850 = abs((_777 * shadowAreas[3].x) + shadowAreas[3].yz);
                _855 = max(_850.x, _850.y) * 2.0;
            }
            else
            {
                _855 = _833;
            }
            int _856 = _841 ? 3 : (_819 ? 2 : int(_793));
            if (_855 >= _773)
            {
                _956 = 0.0;
                break;
            }
            float _862 = _742.y;
            float _882 = _752.z - ((shadowTexelDepth / shadowAreas[_856].x) * (2.0 + (2.5 * min(sqrt(max(1.0 - (_862 * _862), 0.0)) / max(_862, 0.001000000047497451305389404296875), 40.0))));
            vec3 _885 = vec3(((_777 * shadowAreas[_856].x) + vec2(0.5)) + shadowAreas[_856].yz, _882);
            vec2 _890 = vec2(float(_856 - 2 * (_856 / 2)), float(_856 / 2));
            float _943;
            if (grassHasSoftShadows != 0)
            {
                float _900 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                float _902;
                _902 = 0.0;
                for (int _905 = 0; _905 < 3; )
                {
                    float _911 = (float(_905) + _900) * 2.094395160675048828125;
                    _902 += ((1.0 - textureLod(shadowMap, vec3(((_890 + _885.xy) + vec3((vec2(cos(_911), sin(_911)) * 0.75) * shadowTexel, 0.0).xy) * shadowSpace, _882), 0.0)) * 0.3333333432674407958984375);
                    _905++;
                    continue;
                }
                _943 = _902;
            }
            else
            {
                _943 = 1.0 - textureLod(shadowMap, vec3((_890 + _885.xy) * shadowSpace, _882), 0.0);
            }
            float _955;
            if ((_856 + 1) < shadowCount)
            {
                _955 = _943;
            }
            else
            {
                _955 = _943 * clamp((_773 - _855) * 8.3333339691162109375, 0.0, 1.0);
            }
            _956 = _955;
            break;
        } while(false);
        float _957 = 1.0 - _956;
        bool _963;
        if (_755)
        {
            _963 = shadowCount == 0;
        }
        else
        {
            _963 = true;
        }
        bool _969;
        if (!_963)
        {
            _969 = _752.z > 1.0;
        }
        else
        {
            _969 = true;
        }
        bool _994;
        if (!_969)
        {
            int _975 = shadowCount - 1;
            vec2 _984 = abs(((_752.xy - vec2(0.5)) * shadowAreas[_975].x) + shadowAreas[_975].yz);
            _994 = (max(_984.x, _984.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _994 = true;
        }
        float _1118;
        if (_994)
        {
            float _1000 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1002;
            _1002 = 1.0;
            float _1003;
            int _1005 = 0;
            for (;;)
            {
                bool _1015;
                if (_1005 < 16)
                {
                    _1015 = _1005 < capsuleCount;
                }
                else
                {
                    _1015 = false;
                }
                if (_1015)
                {
                    vec3 _1020 = capsuleBodies[_1005].xyz - pass_TEXCOORD0;
                    vec3 _1024 = _1020 - (_742 * clamp(dot(_1020, _742), 0.0, 10000.0));
                    if (dot(_1024, _1024) > (capsuleParts[_1005].z * capsuleParts[_1005].z))
                    {
                        _1003 = _1002;
                        int _1006 = _1005 + 1;
                        _1002 = _1003;
                        _1005 = _1006;
                        continue;
                    }
                    int _1034 = int(capsuleParts[_1005].x);
                    int _1037 = int(capsuleParts[_1005].y);
                    float _1039;
                    _1039 = _1002;
                    float _1040;
                    int _1042 = _1034;
                    for (;;)
                    {
                        bool _1051;
                        if (_1042 < (_1034 + _1037))
                        {
                            _1051 = _1042 < 96;
                        }
                        else
                        {
                            _1051 = false;
                        }
                        if (_1051)
                        {
                            float _1116;
                            do
                            {
                                vec3 _1059 = capsuleFrom[_1042].xyz - pass_TEXCOORD0;
                                vec3 _1063 = capsuleTo[_1042].xyz - capsuleFrom[_1042].xyz;
                                float _1065 = max(dot(_1063, _1063), 9.9999999392252902907785028219223e-09);
                                float _1066 = dot(_742, _1063);
                                float _1068 = dot(_1063, _1059);
                                float _1070 = _1065 - (_1066 * _1066);
                                vec3 _1075 = _1059 + (_1063 * clamp((-_1068) / _1065, 0.0, 1.0));
                                if (dot(_1075, _1075) < ((2.25 * capsuleFrom[_1042].w) * capsuleFrom[_1042].w))
                                {
                                    _1116 = 1.0;
                                    break;
                                }
                                float _1091;
                                if (_1070 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1091 = clamp(((dot(_742, _1059) * _1065) - (_1066 * _1068)) / _1070, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1091 = 0.0;
                                }
                                vec3 _1097 = _1059 + (_1063 * clamp(((_1066 * _1091) - _1068) / _1065, 0.0, 1.0));
                                float _1099 = clamp(dot(_742, _1097), 0.0, 10000.0);
                                float _1100 = max(_1099, capsuleFrom[_1042].w);
                                float _1104 = length(_1097 - (_742 * _1099)) / _1100;
                                float _1105 = capsuleFrom[_1042].w / _1100;
                                _1116 = 1.0 - clamp((min(_1104 + _1105, _1000) - max(_1104 - _1105, -_1000)) / (2.0 * _1000), 0.0, 1.0);
                                break;
                            } while(false);
                            _1040 = _1039 * _1116;
                            _1039 = _1040;
                            _1042++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1003 = _1039;
                    int _1006 = _1005 + 1;
                    _1002 = _1003;
                    _1005 = _1006;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1118 = _957 * _1002;
        }
        else
        {
            _1118 = _957;
        }
        float _1164;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1164 = 1.0;
                break;
            }
            vec2 _1141 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1143 = abs(_1141 - vec2(0.5));
            _1164 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1141, 0.0).x, clamp((0.5 - max(_1143.x, _1143.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _1165 = _1118 * _1164;
        float _1166 = dot(_267, _742);
        vec3 _1234;
        if (_351)
        {
            float _1170 = clamp(_1166, 0.0, 1.0);
            vec3 _1172 = normalize(_742 + _325);
            float _1174 = clamp(dot(_267, _1172), 0.0, 1.0);
            float _1177 = _341 * _341;
            float _1178 = _1177 * _1177;
            float _1182 = (((_1174 * _1178) - _1174) * _1174) + 1.0;
            float _1184 = _1177 / clamp(_1177, 0.0, 1.0);
            float _1190 = 1.0 - _1178;
            _1234 = _733 + ((((sunColor * _1170) * (_266 + ((_346 + ((vec3(clamp(_344 * 2.0, 0.0, 1.0)) - _346) * pow(1.0 - clamp(dot(_325, _1172), 0.0, 1.0), 5.0))) * min((((_1178 / (_1182 * _1182)) * _1184) * _1184) * (0.5 / max((_1170 * sqrt(((_348 * _348) * _1190) + _1178)) + (_348 * sqrt(((_1170 * _1170) * _1190) + _1178)), 9.9999997473787516355514526367188e-05)), 64.0)))) + ((sunColor * _266) * (surfaceGlow.w * clamp(-_1166, 0.0, 1.0)))) * _1165);
        }
        else
        {
            _1234 = _733 + ((_266 * sunColor) * (_1165 * (clamp(_1166, 0.0, 1.0) + (surfaceGlow.w * clamp(-_1166, 0.0, 1.0)))));
        }
        _1235 = _1234;
    }
    else
    {
        _1235 = _733;
    }
    vec3 _1237;
    _1237 = _1235;
    vec3 _1238;
    int _1240 = 0;
    for (;;)
    {
        bool _1250;
        if (_1240 < 32)
        {
            _1250 = _1240 < lightCount;
        }
        else
        {
            _1250 = false;
        }
        if (_1250)
        {
            vec3 _1255 = lightPlace[_1240].xyz - pass_TEXCOORD0;
            float _1256 = dot(_1255, _1255);
            float _1259 = lightPlace[_1240].w * lightPlace[_1240].w;
            if (_1256 < _1259)
            {
                int _1271 = int(lightColor[_1240].w) & 3;
                vec3 _1284;
                if (_1271 >= 2)
                {
                    _1284 = _1255 + (lightSide[_1240].xyz * clamp((-dot(_1255, lightSide[_1240].xyz)) / max(dot(lightSide[_1240].xyz, lightSide[_1240].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1284 = _1255;
                }
                float _1285 = dot(_1284, _1284);
                vec3 _1288 = _1284 * inversesqrt(max(_1285, 9.9999999747524270787835121154785e-07));
                float _1289 = _1256 / _1259;
                float _1292 = clamp(1.0 - (_1289 * _1289), 0.0, 1.0);
                float _1298 = (_1292 * _1292) / max(_1285, max(lightAim[_1240].w * lightAim[_1240].w, 0.00999999977648258209228515625));
                float _1322;
                if (_1271 == 1)
                {
                    float _1310 = clamp((dot(-_1288, lightAim[_1240].xyz) - lightSide[_1240].x) * lightSide[_1240].y, 0.0, 1.0);
                    _1322 = _1298 * (_1310 * _1310);
                }
                else
                {
                    float _1321;
                    if (_1271 == 2)
                    {
                        _1321 = _1298 * clamp(-dot(_1288, lightAim[_1240].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1321 = _1298;
                    }
                    _1322 = _1321;
                }
                float _1326 = dot(_267, _1288);
                int _1336 = int(lightColor[_1240].w);
                int _1337 = _1336 & 3;
                int _1340 = ((_1336 >> 2) & 15) - 1;
                vec3 _1816;
                if (_351)
                {
                    vec3 _1815;
                    do
                    {
                        if (_1337 == 2)
                        {
                            vec3 _1595;
                            do
                            {
                                float _1353 = dot(_1255, lightAim[_1240].xyz);
                                bool _1359;
                                if ((-_1353) > 0.0)
                                {
                                    _1359 = _1256 > _1259;
                                }
                                else
                                {
                                    _1359 = true;
                                }
                                if (_1359)
                                {
                                    _1595 = vec3(0.0);
                                    break;
                                }
                                vec3 _1366 = normalize(cross(lightAim[_1240].xyz, lightSide[_1240].xyz)) * lightSide[_1240].w;
                                vec3 _1367 = lightPlace[_1240].xyz - lightSide[_1240].xyz;
                                vec3 _1370 = normalize((_1367 - _1366) - pass_TEXCOORD0);
                                vec3 _1371 = lightPlace[_1240].xyz + lightSide[_1240].xyz;
                                vec3 _1374 = normalize((_1371 - _1366) - pass_TEXCOORD0);
                                vec3 _1377 = normalize((_1371 + _1366) - pass_TEXCOORD0);
                                vec3 _1380 = normalize((_1367 + _1366) - pass_TEXCOORD0);
                                float _1382 = dot(_1370, _1374);
                                float _1383 = abs(_1382);
                                float _1391 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1383)) * _1383)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1383) * _1383));
                                float _1402;
                                if (_1382 > 0.0)
                                {
                                    _1402 = _1391;
                                }
                                else
                                {
                                    _1402 = (0.5 * inversesqrt(max(1.0 - (_1382 * _1382), 1.0000000116860974230803549289703e-07))) - _1391;
                                }
                                float _1405 = dot(_1374, _1377);
                                float _1406 = abs(_1405);
                                float _1414 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1406)) * _1406)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1406) * _1406));
                                float _1425;
                                if (_1405 > 0.0)
                                {
                                    _1425 = _1414;
                                }
                                else
                                {
                                    _1425 = (0.5 * inversesqrt(max(1.0 - (_1405 * _1405), 1.0000000116860974230803549289703e-07))) - _1414;
                                }
                                float _1429 = dot(_1377, _1380);
                                float _1430 = abs(_1429);
                                float _1438 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1430)) * _1430)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1430) * _1430));
                                float _1449;
                                if (_1429 > 0.0)
                                {
                                    _1449 = _1438;
                                }
                                else
                                {
                                    _1449 = (0.5 * inversesqrt(max(1.0 - (_1429 * _1429), 1.0000000116860974230803549289703e-07))) - _1438;
                                }
                                float _1453 = dot(_1380, _1370);
                                float _1454 = abs(_1453);
                                float _1462 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1454)) * _1454)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1454) * _1454));
                                float _1473;
                                if (_1453 > 0.0)
                                {
                                    _1473 = _1462;
                                }
                                else
                                {
                                    _1473 = (0.5 * inversesqrt(max(1.0 - (_1453 * _1453), 1.0000000116860974230803549289703e-07))) - _1462;
                                }
                                vec3 _1475 = (((cross(_1370, _1374) * _1402) + (cross(_1374, _1377) * _1425)) + (cross(_1377, _1380) * _1449)) + (cross(_1380, _1370) * _1473);
                                vec3 _1482;
                                if (dot(_1475, _1255) < 0.0)
                                {
                                    _1482 = -_1475;
                                }
                                else
                                {
                                    _1482 = _1475;
                                }
                                float _1483 = length(_1482);
                                float _1492 = (4.0 * length(lightSide[_1240].xyz)) * lightSide[_1240].w;
                                vec3 _1500 = reflect(-_325, _267);
                                float _1501 = dot(_1500, lightAim[_1240].xyz);
                                float _1508;
                                if (_1501 < (-0.001000000047497451305389404296875))
                                {
                                    _1508 = _1353 / _1501;
                                }
                                else
                                {
                                    _1508 = sqrt(_1256);
                                }
                                vec3 _1511 = (pass_TEXCOORD0 + (_1500 * _1508)) - lightPlace[_1240].xyz;
                                vec3 _1526 = ((lightPlace[_1240].xyz + (lightSide[_1240].xyz * clamp(dot(_1511, lightSide[_1240].xyz) / max(dot(lightSide[_1240].xyz, lightSide[_1240].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_1366 * clamp(dot(_1511, _1366) / max(dot(_1366, _1366), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                                float _1528 = max(length(_1526), 0.001000000047497451305389404296875);
                                vec3 _1530 = vec3(_1528);
                                vec3 _1538 = _1526 / _1530;
                                float _1545 = clamp(dot(_267, _1538), 0.0, 1.0);
                                vec3 _1547 = normalize(_1538 + _325);
                                float _1549 = clamp(dot(_267, _1547), 0.0, 1.0);
                                float _1552 = _341 * _341;
                                float _1553 = _1552 * _1552;
                                float _1557 = (((_1549 * _1553) - _1549) * _1549) + 1.0;
                                float _1560 = _1552 / clamp(_1552 + clamp((sqrt(_1492) * 0.25) / _1528, 0.0, 1.0), 0.0, 1.0);
                                float _1566 = 1.0 - _1553;
                                vec3 _1593 = (((((_266 * lightColor[_1240].xyz) * max(((_1483 * _1483) + dot(_267, _1482)) / (_1483 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_1492, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_1240].xyz * clamp(dot((-_1526) / _1530, lightAim[_1240].xyz), 0.0, 1.0)) / vec3(max(_1528 * _1528, 0.00999999977648258209228515625))) * _1545) * ((_346 + ((vec3(clamp(_344 * 2.0, 0.0, 1.0)) - _346) * pow(1.0 - clamp(dot(_325, _1547), 0.0, 1.0), 5.0))) * min((((_1553 / (_1557 * _1557)) * _1560) * _1560) * (0.5 / max((_1545 * sqrt(((_348 * _348) * _1566) + _1553)) + (_348 * sqrt(((_1545 * _1545) * _1566) + _1553)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _1292;
                                _1595 = _1593 * _1292;
                                break;
                            } while(false);
                            _1815 = _1595;
                            break;
                        }
                        bool _1596 = _1337 == 3;
                        float _1603;
                        if (_1596)
                        {
                            _1603 = max(length(lightSide[_1240].xyz), 0.001000000047497451305389404296875);
                        }
                        else
                        {
                            _1603 = 0.0;
                        }
                        float _1604 = lightPlace[_1240].w + _1603;
                        if (_1256 > (_1604 * _1604))
                        {
                            _1815 = vec3(0.0);
                            break;
                        }
                        vec3 _1610 = reflect(-_325, _267);
                        vec3 _1657;
                        float _1658;
                        vec3 _1659;
                        if (_1596)
                        {
                            vec3 _1615 = lightSide[_1240].xyz / vec3(_1603);
                            float _1616 = dot(_1255, _1615);
                            float _1623 = max(sqrt(max(_1256 - (_1616 * _1616), 0.0)), max(lightAim[_1240].w, 0.0500000007450580596923828125));
                            vec3 _1627 = lightPlace[_1240].xyz + (_1615 * clamp(-_1616, -_1603, _1603));
                            vec3 _1628 = _1627 - pass_TEXCOORD0;
                            float _1644 = dot(lightSide[_1240].xyz, _1610);
                            _1657 = lightPlace[_1240].xyz + (lightSide[_1240].xyz * clamp(((dot(_1610, _1255) * _1644) - dot(_1255, lightSide[_1240].xyz)) / max(dot(lightSide[_1240].xyz, lightSide[_1240].xyz) - (_1644 * _1644), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                            _1658 = ((atan((_1603 + _1616) / _1623) + atan((_1603 - _1616) / _1623)) / ((2.0 * _1603) * _1623)) * max(dot(_1628, _1628), max(lightAim[_1240].w * lightAim[_1240].w, 0.00999999977648258209228515625));
                            _1659 = _1627;
                        }
                        else
                        {
                            _1657 = lightPlace[_1240].xyz;
                            _1658 = 1.0;
                            _1659 = lightPlace[_1240].xyz;
                        }
                        vec3 _1660 = _1659 - pass_TEXCOORD0;
                        float _1661 = dot(_1660, _1660);
                        float _1662 = _1661 / _1259;
                        float _1665 = clamp(1.0 - (_1662 * _1662), 0.0, 1.0);
                        vec3 _1672 = (lightColor[_1240].xyz * ((_1665 * _1665) / max(_1661, max(lightAim[_1240].w * lightAim[_1240].w, 0.00999999977648258209228515625)))) * _1658;
                        vec3 _1675 = _1660 * inversesqrt(max(_1661, 9.9999999747524270787835121154785e-07));
                        vec3 _1688;
                        if (_1337 == 1)
                        {
                            float _1685 = clamp((dot(-_1675, lightAim[_1240].xyz) - lightSide[_1240].x) * lightSide[_1240].y, 0.0, 1.0);
                            _1688 = _1672 * (_1685 * _1685);
                        }
                        else
                        {
                            _1688 = _1672;
                        }
                        bool _1693;
                        if (lightAim[_1240].w <= 0.0)
                        {
                            _1693 = _1337 != 3;
                        }
                        else
                        {
                            _1693 = false;
                        }
                        if (_1693)
                        {
                            float _1697 = clamp(dot(_267, _1675), 0.0, 1.0);
                            vec3 _1699 = normalize(_1675 + _325);
                            float _1701 = clamp(dot(_267, _1699), 0.0, 1.0);
                            float _1704 = _341 * _341;
                            float _1705 = _1704 * _1704;
                            float _1709 = (((_1701 * _1705) - _1701) * _1701) + 1.0;
                            float _1711 = _1704 / clamp(_1704, 0.0, 1.0);
                            float _1717 = 1.0 - _1705;
                            _1815 = (_1688 * _1697) * (_266 + ((_346 + ((vec3(clamp(_344 * 2.0, 0.0, 1.0)) - _346) * pow(1.0 - clamp(dot(_325, _1699), 0.0, 1.0), 5.0))) * min((((_1705 / (_1709 * _1709)) * _1711) * _1711) * (0.5 / max((_1697 * sqrt(((_348 * _348) * _1717) + _1705)) + (_348 * sqrt(((_1697 * _1697) * _1717) + _1705)), 9.9999997473787516355514526367188e-05)), 64.0)));
                            break;
                        }
                        vec3 _1744 = _1657 - pass_TEXCOORD0;
                        vec3 _1747 = (_1610 * dot(_1744, _1610)) - _1744;
                        vec3 _1754 = _1744 + (_1747 * clamp(lightAim[_1240].w * inversesqrt(max(dot(_1747, _1747), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                        float _1756 = max(length(_1754), 0.001000000047497451305389404296875);
                        vec3 _1762 = _1754 / vec3(_1756);
                        float _1767 = clamp(dot(_267, _1762), 0.0, 1.0);
                        vec3 _1769 = normalize(_1762 + _325);
                        float _1771 = clamp(dot(_267, _1769), 0.0, 1.0);
                        float _1774 = _341 * _341;
                        float _1775 = _1774 * _1774;
                        float _1779 = (((_1771 * _1775) - _1771) * _1771) + 1.0;
                        float _1782 = _1774 / clamp(_1774 + clamp((lightAim[_1240].w * 0.5) / _1756, 0.0, 1.0), 0.0, 1.0);
                        float _1788 = 1.0 - _1775;
                        _1815 = ((_1688 * clamp(dot(_267, _1675), 0.0, 1.0)) * _266) + ((_1688 * _1767) * ((_346 + ((vec3(clamp(_344 * 2.0, 0.0, 1.0)) - _346) * pow(1.0 - clamp(dot(_325, _1769), 0.0, 1.0), 5.0))) * min((((_1775 / (_1779 * _1779)) * _1782) * _1782) * (0.5 / max((_1767 * sqrt(((_348 * _348) * _1788) + _1775)) + (_348 * sqrt(((_1767 * _1767) * _1788) + _1775)), 9.9999997473787516355514526367188e-05)), 64.0)));
                        break;
                    } while(false);
                    _1816 = _1815;
                }
                else
                {
                    _1816 = (_266 * min(lightColor[_1240].xyz * _1322, vec3(1000.0))) * (clamp(_1326, 0.0, 1.0) + (surfaceGlow.w * clamp(-_1326, 0.0, 1.0)));
                }
                bool _1823;
                if (grassHasLampShadows != 0)
                {
                    _1823 = _1340 >= 0;
                }
                else
                {
                    _1823 = false;
                }
                bool _1828;
                if (_1823)
                {
                    _1828 = any(greaterThan(_1816, vec3(0.0)));
                }
                else
                {
                    _1828 = false;
                }
                vec3 _2010;
                if (_1828)
                {
                    float _2008;
                    do
                    {
                        vec3 _1835 = pass_TEXCOORD0 - lightPlace[_1240].xyz;
                        float _1844 = ((2.0 * lightShadowPlace[_1340].w) * length(_1835)) / (lightShadowPlace[_1340].z / lightShadowTexel);
                        vec3 _1854 = _1835 + ((_267 * _1844) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_267, -normalize(_1835)), 0.0, 1.0)))));
                        bool _1860;
                        if (_1337 != 0)
                        {
                            _1860 = _1337 == 3;
                        }
                        else
                        {
                            _1860 = true;
                        }
                        vec3 _1938;
                        vec2 _1939;
                        if (_1860)
                        {
                            int _1917;
                            vec3 _1918;
                            do
                            {
                                vec3 _1866 = abs(_1854);
                                float _1867 = _1866.x;
                                float _1868 = _1866.y;
                                bool _1874;
                                if (_1867 >= _1868)
                                {
                                    _1874 = _1867 >= _1866.z;
                                }
                                else
                                {
                                    _1874 = false;
                                }
                                if (_1874)
                                {
                                    bool _1878 = _1854.x > 0.0;
                                    float _1886;
                                    if (_1878)
                                    {
                                        _1886 = _1854.z;
                                    }
                                    else
                                    {
                                        _1886 = -_1854.z;
                                    }
                                    _1917 = _1878 ? 0 : 1;
                                    _1918 = vec3(_1886, _1854.y, _1867);
                                    break;
                                }
                                float _1889 = _1866.z;
                                if (_1868 >= _1889)
                                {
                                    bool _1894 = _1854.y > 0.0;
                                    float _1902;
                                    if (_1894)
                                    {
                                        _1902 = _1854.x;
                                    }
                                    else
                                    {
                                        _1902 = -_1854.x;
                                    }
                                    _1917 = _1894 ? 2 : 3;
                                    _1918 = vec3(_1902, _1854.z, _1868);
                                    break;
                                }
                                bool _1906 = _1854.z > 0.0;
                                float _1914;
                                if (_1906)
                                {
                                    _1914 = -_1854.x;
                                }
                                else
                                {
                                    _1914 = _1854.x;
                                }
                                _1917 = _1906 ? 4 : 5;
                                _1918 = vec3(_1914, _1854.y, _1889);
                                break;
                            } while(false);
                            _1938 = _1918;
                            _1939 = lightShadowPlace[_1340].xy + (vec2(float(_1917 - 3 * (_1917 / 3)), float(_1917 / 3)) * lightShadowPlace[_1340].z);
                        }
                        else
                        {
                            bvec3 _1929 = bvec3(abs(lightAim[_1240].y) > 0.9900000095367431640625);
                            vec3 _1932 = normalize(cross(lightAim[_1240].xyz, vec3(_1929.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1929.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1929.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                            _1938 = vec3(dot(_1854, _1932), dot(_1854, cross(_1932, lightAim[_1240].xyz)), dot(_1854, lightAim[_1240].xyz));
                            _1939 = lightShadowPlace[_1340].xy;
                        }
                        if (_1938.z <= 0.0500000007450580596923828125)
                        {
                            _2008 = 1.0;
                            break;
                        }
                        vec2 _1949 = ((_1938.xy / vec2(_1938.z * lightShadowPlace[_1340].w)) * 0.5) + vec2(0.5);
                        bool _1957;
                        if (!any(lessThan(_1949, vec2(0.0))))
                        {
                            _1957 = any(greaterThan(_1949, vec2(1.0)));
                        }
                        else
                        {
                            _1957 = true;
                        }
                        if (_1957)
                        {
                            _2008 = 1.0;
                            break;
                        }
                        float _1967 = (lightPlace[_1240].w / (lightPlace[_1240].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_1938.z - (_1844 * 1.5), 0.0500000007450580596923828125)));
                        vec2 _1968 = vec2(lightShadowTexel);
                        vec2 _1969 = _1939 + _1968;
                        vec2 _1972 = (_1939 + vec2(lightShadowPlace[_1340].z)) - _1968;
                        vec2 _1974 = _1939 + (_1949 * lightShadowPlace[_1340].z);
                        float _1975 = lightShadowTexel * 1.7000000476837158203125;
                        float _1983;
                        _1983 = textureLod(lightShadowMap, vec3(clamp(_1974, _1969, _1972), _1967), 0.0) * 1.5;
                        for (int _1986 = 0; _1986 < 8; )
                        {
                            float _1992 = (float(_1986) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                            _1983 += textureLod(lightShadowMap, vec3(clamp(_1974 + ((vec2(cos(_1992), sin(_1992)) * (((_1986 - 2 * (_1986 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _1975), _1969, _1972), _1967), 0.0);
                            _1986++;
                            continue;
                        }
                        _2008 = _1983 * 0.10526315867900848388671875;
                        break;
                    } while(false);
                    _2010 = _1816 * _2008;
                }
                else
                {
                    _2010 = _1816;
                }
                _1238 = _1237 + _2010;
            }
            else
            {
                _1238 = _1237;
            }
            _1237 = _1238;
            _1240++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2014 = _1237 * exposure;
    vec3 _2089;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2089 = _2014;
            break;
        }
        vec3 _2022 = pass_TEXCOORD0 - viewPos;
        float _2024 = max(length(_2022), 0.001000000047497451305389404296875);
        float _2028 = dot(_2022, sunDirection) / _2024;
        float _2031 = airAhead * airAhead;
        float _2037 = inversesqrt(max((1.0 + _2031) - ((2.0 * airAhead) * _2028), 9.9999997473787516355514526367188e-05));
        float _2066 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2069 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2070 = _2069 - _2066;
        float _2084;
        if (abs(_2070) > 0.001000000047497451305389404296875)
        {
            _2084 = (exp(-_2066) - exp(-_2069)) / _2070;
        }
        else
        {
            _2084 = exp(-_2066);
        }
        _2089 = mix(((airEven * (1.0 + (_2028 * _2028))) + (airForward * ((((1.0 - _2031) * _2037) * _2037) * _2037))) + airAround, _2014, exp((-airHides) * (_2024 * _2084)));
        break;
    } while(false);
    vec3 _2127;
    if (isUnbounded != 0)
    {
        _2127 = _2089;
    }
    else
    {
        vec3 _2126;
        do
        {
            float _2102 = max(_2089.x, max(_2089.y, _2089.z));
            if (_2102 < 0.7599999904632568359375)
            {
                _2126 = _2089;
                break;
            }
            float _2108 = 1.0 - (0.0576000027358531951904296875 / (_2102 + (-0.519999980926513671875)));
            _2126 = mix(mix(vec3(_2108), (_2089 * _2108) / vec3(_2102), vec3(1.0 / ((0.1500000059604644775390625 * (_2102 - _2108)) + 1.0))), mix(_2089, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2089, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2089)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2127 = _2126;
    }
    bool _2132;
    vec3 _2150;
    do
    {
        _2132 = mistAhead.w <= 0.0;
        if (_2132)
        {
            _2150 = viewPos;
            break;
        }
        vec3 _2137 = pass_TEXCOORD0 - mistEye;
        _2150 = mistEye + (_2137 * min(1.0 / max(dot(_2137, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2224;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2224 = _2127;
            break;
        }
        vec3 _2158 = pass_TEXCOORD0 - _2150;
        float _2165 = sqrt(dot(_2158, _2158) * dot(sunDirection.xz, sunDirection.xz));
        float _2174;
        if (_2165 > 9.9999997473787516355514526367188e-05)
        {
            _2174 = clamp(dot(_2158.xz, sunDirection.xz) / _2165, 0.0, 1.0);
        }
        else
        {
            _2174 = 0.0;
        }
        float _2201 = max((_2150.y - fogFloor) * fogThinning, -4.0);
        float _2204 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2205 = _2204 - _2201;
        float _2219;
        if (abs(_2205) > 0.001000000047497451305389404296875)
        {
            _2219 = (exp(-_2201) - exp(-_2204)) / _2205;
        }
        else
        {
            _2219 = exp(-_2201);
        }
        _2224 = mix(mix(fogColor, fogSunColor, vec3(_2174)) + (fogGlow * pow(clamp(dot(normalize(_2158), sunDirection), 0.0, 1.0), 12.0)), _2127, vec3(exp(((-fogThickness) * length(_2158)) * _2219)));
        break;
    } while(false);
    vec3 _2358;
    do
    {
        if (_2132)
        {
            _2358 = _2224;
            break;
        }
        vec3 _2231 = pass_TEXCOORD0 - mistEye;
        float _2235 = dot(_2231, mistAhead.xyz);
        vec2 _2249 = vec2(0.5) + ((vec2(dot(_2231, mistAcross.xyz), dot(_2231, mistUpward.xyz)) * 0.5) / vec2(max(_2235, 9.9999997473787516355514526367188e-05)));
        float _2257 = sqrt(clamp(_2235 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2260 = floor(_2257 + (-0.5));
        float _2261 = (_2257 - 1.0) - _2260;
        float _2262 = _2260 - 1.0;
        vec4 _2287;
        do
        {
            if (_2262 < 0.0)
            {
                _2287 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2277 = mistTile.xy * 0.5;
            _2287 = textureLod(mistMap, (vec2(_2262 - mistTile.z * trunc(_2262 / mistTile.z), floor(_2262 / mistTile.z)) + clamp(_2249, _2277, vec2(1.0) - _2277)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2288 = 0.5 - _2261;
        float _2294 = min(_2260 + 1.0, mistUpward.w - 1.0);
        vec4 _2319;
        do
        {
            if (_2294 < 0.0)
            {
                _2319 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2309 = mistTile.xy * 0.5;
            _2319 = textureLod(mistMap, (vec2(_2294 - mistTile.z * trunc(_2294 / mistTile.z), floor(_2294 / mistTile.z)) + clamp(_2249, _2309, vec2(1.0) - _2309)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2320 = 0.5 + _2261;
        vec4 _2348;
        do
        {
            if (_2260 < 0.0)
            {
                _2348 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2338 = mistTile.xy * 0.5;
            _2348 = textureLod(mistMap, (vec2(_2260 - mistTile.z * trunc(_2260 / mistTile.z), floor(_2260 / mistTile.z)) + clamp(_2249, _2338, vec2(1.0) - _2338)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2353 = ((_2287 * ((0.5 * _2288) * _2288)) + (_2348 * (0.75 - (_2261 * _2261)))) + (_2319 * ((0.5 * _2320) * _2320));
        _2358 = (_2224 * _2353.w) + _2353.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2358, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
