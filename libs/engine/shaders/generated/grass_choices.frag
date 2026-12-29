// Made from grass_choices.frag.hlsl by tools/build_shaders.py; edit that file instead. 27e6c392f6e127fc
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
    vec3 _259;
    if (surfaceGlow.w <= 0.0)
    {
        _259 = mix(vec3(1.0), colDiffuse.xyz * texture(texture0, pass_TEXCOORD1).xyz, vec3(pass_TEXCOORD2.w));
    }
    else
    {
        _259 = colDiffuse.xyz;
    }
    vec3 _262 = _259 * clamp(pass_TEXCOORD2.xyz, vec3(0.0), vec3(1.0));
    vec3 _267 = _262 * ((_262 * ((_262 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _268 = normalize(pass_TEXCOORD3);
    vec3 _269 = _268 * _268;
    float _275 = _269.x;
    float _282 = _269.y;
    float _290 = _269.z;
    vec3 _298 = -_268;
    vec3 _322 = _267 * (((((ambientCube[int(_268.x < 0.0)] * _275) + (ambientCube[(_268.y < 0.0) ? 3 : 2] * _282)) + (ambientCube[(_268.z < 0.0) ? 5 : 4] * _290)).xyz * (1.0 + surfaceMoreSky)) + ((((ambientCube[int(_298.x < 0.0)] * _275) + (ambientCube[(_298.y < 0.0) ? 3 : 2] * _282)) + (ambientCube[(_298.z < 0.0) ? 5 : 4] * _290)).xyz * surfaceGlow.w));
    vec3 _326 = normalize(viewPos - pass_TEXCOORD0);
    float _329 = clamp(surfaceNumbers.y, 0.07999999821186065673828125, 1.0);
    vec3 _330 = dFdx(_268);
    vec3 _331 = dFdy(_268);
    float _336 = _329 * _329;
    float _342 = sqrt(sqrt(clamp((_336 * _336) + min(0.25 * (dot(_330, _330) + dot(_331, _331)), 0.180000007152557373046875), 0.0, 1.0)));
    float _345 = 1.0 - surfaceDullness;
    vec3 _347 = vec3(0.039999999105930328369140625 * _345);
    float _349 = max(dot(_268, _326), 0.001000000047497451305389404296875);
    bool _352 = grassShines != 0;
    vec3 _537;
    if (_352)
    {
        vec3 _356 = reflect(-_326, _268);
        bool _365;
        if (skyRow >= 0)
        {
            _365 = bakedRange <= 0.0;
        }
        else
        {
            _365 = false;
        }
        vec3 _513;
        if (_365)
        {
            float _372 = clamp((_342 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
            float _374 = min(floor(_372), 4.0);
            float _376 = exp2(-_374);
            vec2 _379 = vec2(2.0, reflectionRows);
            float _382 = reflectionSize * _376;
            vec3 _392 = _356 / vec3((abs(_356.x) + abs(_356.y)) + abs(_356.z));
            vec2 _399 = vec2((_392.x < 0.0) ? (-1.0) : 1.0, (_392.z < 0.0) ? (-1.0) : 1.0);
            bool _401 = _392.y >= 0.0;
            vec2 _410;
            if (_401)
            {
                _410 = _392.xz;
            }
            else
            {
                _410 = (vec2(1.0) - abs(_392.zx)) * _399;
            }
            float _420 = float(skyRow);
            float _431 = exp2((-1.0) - _374);
            float _432 = reflectionSize * _431;
            vec2 _441;
            if (_401)
            {
                _441 = _392.xz;
            }
            else
            {
                _441 = (vec2(1.0) - abs(_392.zx)) * _399;
            }
            _513 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _376), _420) + ((((((_410 * 0.5) + vec2(0.5)) * (_382 - 2.0)) + vec2(1.0)) / vec2(_382)) * _376)) / _379, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _431), _420) + ((((((_441 * 0.5) + vec2(0.5)) * (_432 - 2.0)) + vec2(1.0)) / vec2(_432)) * _431)) / _379, 0.0).xyz, vec3(_372 - _374));
        }
        else
        {
            vec3 _512;
            do
            {
                if (bakedRange > 0.0)
                {
                    vec3 _470 = _356 * _356;
                    _512 = (((ambientCube[int(_356.x < 0.0)] * _470.x) + (ambientCube[(_356.y < 0.0) ? 3 : 2] * _470.y)) + (ambientCube[(_356.z < 0.0) ? 5 : 4] * _470.z)).xyz;
                    break;
                }
                float _499 = _356.y;
                float _504 = _342 * _342;
                _512 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_499, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _504, 0.0199999995529651641845703125 + _504, _499)));
                break;
            } while(false);
            _513 = _512;
        }
        vec4 _515 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _342) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
        float _516 = _515.x;
        vec2 _526 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_516 * _516, exp2((-9.27999973297119140625) * _349)) * _516) + _515.y)) + _515.zw;
        _537 = _322 + (_513 * ((_347 * _526.x) + vec3(_526.y * clamp(_345 * 2.0, 0.0, 1.0))));
    }
    else
    {
        _537 = _322;
    }
    vec3 _606;
    if (grassHasNooks != 0)
    {
        float _547 = dot(pass_TEXCOORD0 - viewPos, viewForward);
        float _604;
        do
        {
            if (nookPlace.z <= 0.0)
            {
                _604 = 1.0;
                break;
            }
            vec2 _561 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
            vec2 _562 = floor(_561);
            vec2 _563 = _561 - _562;
            float _565;
            float _568;
            _565 = 0.0;
            _568 = 0.0;
            for (int _570 = 0; _570 < 4; )
            {
                vec2 _578 = vec2(float(_570 - 2 * (_570 / 2)), float(_570 / 2));
                vec4 _587 = textureLod(nookMap, ((_562 + _578) + vec2(0.5)) * nookTexel, 0.0);
                vec2 _589 = mix(vec2(1.0) - _563, _563, _578);
                float _600 = ((_589.x * _589.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_587.y - _547) / max(_547, 0.100000001490116119384765625)));
                _565 += _600;
                _568 += (_587.x * _600);
                _570++;
                continue;
            }
            _604 = _568 / _565;
            break;
        } while(false);
        _606 = _537 * _604;
    }
    else
    {
        _606 = _537;
    }
    float _608;
    _608 = 0.0;
    float _609;
    int _611 = 0;
    for (;;)
    {
        bool _621;
        if (_611 < 16)
        {
            _621 = _611 < capsuleCount;
        }
        else
        {
            _621 = false;
        }
        if (_621)
        {
            vec3 _626 = capsuleBodies[_611].xyz - pass_TEXCOORD0;
            if (dot(_626, _626) > (capsuleBodies[_611].w * capsuleBodies[_611].w))
            {
                _609 = _608;
                int _612 = _611 + 1;
                _608 = _609;
                _611 = _612;
                continue;
            }
            int _636 = int(capsuleParts[_611].x);
            int _639 = int(capsuleParts[_611].y);
            float _641;
            _641 = _608;
            float _642;
            int _644 = _636;
            for (;;)
            {
                bool _653;
                if (_644 < (_636 + _639))
                {
                    _653 = _644 < 96;
                }
                else
                {
                    _653 = false;
                }
                if (_653)
                {
                    vec3 _663 = ((capsuleFrom[_644].xyz + capsuleTo[_644].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_663, _663) < (capsuleTo[_644].w * capsuleTo[_644].w))
                    {
                        vec3 _672 = capsuleFrom[_644].xyz - pass_TEXCOORD0;
                        vec3 _673 = capsuleTo[_644].xyz - pass_TEXCOORD0;
                        vec3 _674 = _673 - _672;
                        float _676 = max(dot(_674, _674), 9.9999999392252902907785028219223e-09);
                        float _679 = (-dot(_672, _674)) / _676;
                        vec3 _682 = _672 + (_674 * clamp(_679, 0.0, 1.0));
                        float _684 = max(length(_682), capsuleFrom[_644].w);
                        float _689 = inversesqrt(_676);
                        vec3 _690 = _674 * _689;
                        float _692 = max(length(_672), capsuleFrom[_644].w);
                        float _694 = max(length(_673), capsuleFrom[_644].w);
                        float _720 = capsuleTo[_644].w - ((0.5 * _676) * _689);
                        _642 = _641 + ((clamp((((dot(_268, _672) / _692) + (dot(_268, _673) / _694)) + ((2.0 * dot(_268, _682)) / _684)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _684) * _684) / max(_720 * _720, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_644].w * capsuleFrom[_644].w) / (_684 * _684)) + (((0.6366198062896728515625 * capsuleFrom[_644].w) / max(length(_672 + (_674 * _679)), capsuleFrom[_644].w)) * abs((dot(_673, _690) / _694) - (dot(_672, _690) / _692)))));
                    }
                    else
                    {
                        _642 = _641;
                    }
                    _641 = _642;
                    _644++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _609 = _641;
            int _612 = _611 + 1;
            _608 = _609;
            _611 = _612;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _734 = _606 * exp(-_608);
    vec3 _1236;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _753;
        bool _756;
        vec3 _743 = normalize(sunDirection);
        float _957;
        do
        {
            _753 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            _756 = shadowsEnabled != 0;
            bool _762;
            if (_756)
            {
                _762 = shadowCount == 0;
            }
            else
            {
                _762 = true;
            }
            bool _768;
            if (!_762)
            {
                _768 = _753.z > 1.0;
            }
            else
            {
                _768 = true;
            }
            if (_768)
            {
                _957 = 0.0;
                break;
            }
            float _774 = 1.0 - (32.0 * shadowTexel);
            vec2 _778 = _753.xy - vec2(0.5);
            vec2 _783 = abs((_778 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _787 = max(_783.x, _783.y) * 2.0;
            bool _794;
            if (_787 >= _774)
            {
                _794 = shadowCount > 1;
            }
            else
            {
                _794 = false;
            }
            bool _796 = false;
            bool _797 = true;
            float _813;
            if (!_794)
            {
                _813 = _787;
            }
            else
            {
                vec2 _808 = abs((_778 * shadowAreas[1].x) + shadowAreas[1].yz);
                _813 = max(_808.x, _808.y) * 2.0;
            }
            bool _820;
            if (_813 >= _774)
            {
                _820 = shadowCount > 2;
            }
            else
            {
                _820 = false;
            }
            float _834;
            if (_820)
            {
                vec2 _829 = abs((_778 * shadowAreas[2].x) + shadowAreas[2].yz);
                _834 = max(_829.x, _829.y) * 2.0;
            }
            else
            {
                _834 = _813;
            }
            bool _842;
            if (_834 >= _774)
            {
                _842 = shadowCount > 3;
            }
            else
            {
                _842 = false;
            }
            float _856;
            if (_842)
            {
                vec2 _851 = abs((_778 * shadowAreas[3].x) + shadowAreas[3].yz);
                _856 = max(_851.x, _851.y) * 2.0;
            }
            else
            {
                _856 = _834;
            }
            int _857 = _842 ? 3 : (_820 ? 2 : int(_794));
            if (_856 >= _774)
            {
                _957 = 0.0;
                break;
            }
            float _863 = _743.y;
            float _883 = _753.z - ((shadowTexelDepth / shadowAreas[_857].x) * (2.0 + (2.5 * min(sqrt(max(1.0 - (_863 * _863), 0.0)) / max(_863, 0.001000000047497451305389404296875), 40.0))));
            vec3 _886 = vec3(((_778 * shadowAreas[_857].x) + vec2(0.5)) + shadowAreas[_857].yz, _883);
            vec2 _891 = vec2(float(_857 - 2 * (_857 / 2)), float(_857 / 2));
            float _944;
            if (grassHasSoftShadows != 0)
            {
                float _901 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                float _903;
                _903 = 0.0;
                for (int _906 = 0; _906 < 3; )
                {
                    float _912 = (float(_906) + _901) * 2.094395160675048828125;
                    _903 += ((1.0 - textureLod(shadowMap, vec3(((_891 + _886.xy) + vec3((vec2(cos(_912), sin(_912)) * 0.75) * shadowTexel, 0.0).xy) * shadowSpace, _883), 0.0)) * 0.3333333432674407958984375);
                    _906++;
                    continue;
                }
                _944 = _903;
            }
            else
            {
                _944 = 1.0 - textureLod(shadowMap, vec3((_891 + _886.xy) * shadowSpace, _883), 0.0);
            }
            float _956;
            if ((_857 + 1) < shadowCount)
            {
                _956 = _944;
            }
            else
            {
                _956 = _944 * clamp((_774 - _856) * 8.3333339691162109375, 0.0, 1.0);
            }
            _957 = _956;
            break;
        } while(false);
        float _958 = 1.0 - _957;
        bool _964;
        if (_756)
        {
            _964 = shadowCount == 0;
        }
        else
        {
            _964 = true;
        }
        bool _970;
        if (!_964)
        {
            _970 = _753.z > 1.0;
        }
        else
        {
            _970 = true;
        }
        bool _995;
        if (!_970)
        {
            int _976 = shadowCount - 1;
            vec2 _985 = abs(((_753.xy - vec2(0.5)) * shadowAreas[_976].x) + shadowAreas[_976].yz);
            _995 = (max(_985.x, _985.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _995 = true;
        }
        float _1119;
        if (_995)
        {
            float _1001 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1003;
            _1003 = 1.0;
            float _1004;
            int _1006 = 0;
            for (;;)
            {
                bool _1016;
                if (_1006 < 16)
                {
                    _1016 = _1006 < capsuleCount;
                }
                else
                {
                    _1016 = false;
                }
                if (_1016)
                {
                    vec3 _1021 = capsuleBodies[_1006].xyz - pass_TEXCOORD0;
                    vec3 _1025 = _1021 - (_743 * clamp(dot(_1021, _743), 0.0, 10000.0));
                    if (dot(_1025, _1025) > (capsuleParts[_1006].z * capsuleParts[_1006].z))
                    {
                        _1004 = _1003;
                        int _1007 = _1006 + 1;
                        _1003 = _1004;
                        _1006 = _1007;
                        continue;
                    }
                    int _1035 = int(capsuleParts[_1006].x);
                    int _1038 = int(capsuleParts[_1006].y);
                    float _1040;
                    _1040 = _1003;
                    float _1041;
                    int _1043 = _1035;
                    for (;;)
                    {
                        bool _1052;
                        if (_1043 < (_1035 + _1038))
                        {
                            _1052 = _1043 < 96;
                        }
                        else
                        {
                            _1052 = false;
                        }
                        if (_1052)
                        {
                            float _1117;
                            do
                            {
                                vec3 _1060 = capsuleFrom[_1043].xyz - pass_TEXCOORD0;
                                vec3 _1064 = capsuleTo[_1043].xyz - capsuleFrom[_1043].xyz;
                                float _1066 = max(dot(_1064, _1064), 9.9999999392252902907785028219223e-09);
                                float _1067 = dot(_743, _1064);
                                float _1069 = dot(_1064, _1060);
                                float _1071 = _1066 - (_1067 * _1067);
                                vec3 _1076 = _1060 + (_1064 * clamp((-_1069) / _1066, 0.0, 1.0));
                                if (dot(_1076, _1076) < ((2.25 * capsuleFrom[_1043].w) * capsuleFrom[_1043].w))
                                {
                                    _1117 = 1.0;
                                    break;
                                }
                                float _1092;
                                if (_1071 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1092 = clamp(((dot(_743, _1060) * _1066) - (_1067 * _1069)) / _1071, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1092 = 0.0;
                                }
                                vec3 _1098 = _1060 + (_1064 * clamp(((_1067 * _1092) - _1069) / _1066, 0.0, 1.0));
                                float _1100 = clamp(dot(_743, _1098), 0.0, 10000.0);
                                float _1101 = max(_1100, capsuleFrom[_1043].w);
                                float _1105 = length(_1098 - (_743 * _1100)) / _1101;
                                float _1106 = capsuleFrom[_1043].w / _1101;
                                _1117 = 1.0 - clamp((min(_1105 + _1106, _1001) - max(_1105 - _1106, -_1001)) / (2.0 * _1001), 0.0, 1.0);
                                break;
                            } while(false);
                            _1041 = _1040 * _1117;
                            _1040 = _1041;
                            _1043++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1004 = _1040;
                    int _1007 = _1006 + 1;
                    _1003 = _1004;
                    _1006 = _1007;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1119 = _958 * _1003;
        }
        else
        {
            _1119 = _958;
        }
        float _1165;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1165 = 1.0;
                break;
            }
            vec2 _1142 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1144 = abs(_1142 - vec2(0.5));
            _1165 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1142, 0.0).x, clamp((0.5 - max(_1144.x, _1144.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _1166 = _1119 * _1165;
        float _1167 = dot(_268, _743);
        vec3 _1235;
        if (_352)
        {
            float _1171 = clamp(_1167, 0.0, 1.0);
            vec3 _1173 = normalize(_743 + _326);
            float _1175 = clamp(dot(_268, _1173), 0.0, 1.0);
            float _1178 = _342 * _342;
            float _1179 = _1178 * _1178;
            float _1183 = (((_1175 * _1179) - _1175) * _1175) + 1.0;
            float _1185 = _1178 / clamp(_1178, 0.0, 1.0);
            float _1191 = 1.0 - _1179;
            _1235 = _734 + ((((sunColor * _1171) * (_267 + ((_347 + ((vec3(clamp(_345 * 2.0, 0.0, 1.0)) - _347) * pow(1.0 - clamp(dot(_326, _1173), 0.0, 1.0), 5.0))) * min((((_1179 / (_1183 * _1183)) * _1185) * _1185) * (0.5 / max((_1171 * sqrt(((_349 * _349) * _1191) + _1179)) + (_349 * sqrt(((_1171 * _1171) * _1191) + _1179)), 9.9999997473787516355514526367188e-05)), 64.0)))) + ((sunColor * _267) * (surfaceGlow.w * clamp(-_1167, 0.0, 1.0)))) * _1166);
        }
        else
        {
            _1235 = _734 + ((_267 * sunColor) * (_1166 * (clamp(_1167, 0.0, 1.0) + (surfaceGlow.w * clamp(-_1167, 0.0, 1.0)))));
        }
        _1236 = _1235;
    }
    else
    {
        _1236 = _734;
    }
    vec3 _1238;
    _1238 = _1236;
    vec3 _1239;
    int _1241 = 0;
    for (;;)
    {
        bool _1251;
        if (_1241 < 32)
        {
            _1251 = _1241 < lightCount;
        }
        else
        {
            _1251 = false;
        }
        if (_1251)
        {
            vec3 _1256 = lightPlace[_1241].xyz - pass_TEXCOORD0;
            float _1257 = dot(_1256, _1256);
            float _1260 = lightPlace[_1241].w * lightPlace[_1241].w;
            if (_1257 < _1260)
            {
                int _1272 = int(lightColor[_1241].w) & 3;
                vec3 _1285;
                if (_1272 >= 2)
                {
                    _1285 = _1256 + (lightSide[_1241].xyz * clamp((-dot(_1256, lightSide[_1241].xyz)) / max(dot(lightSide[_1241].xyz, lightSide[_1241].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1285 = _1256;
                }
                float _1286 = dot(_1285, _1285);
                vec3 _1289 = _1285 * inversesqrt(max(_1286, 9.9999999747524270787835121154785e-07));
                float _1290 = _1257 / _1260;
                float _1293 = clamp(1.0 - (_1290 * _1290), 0.0, 1.0);
                float _1299 = (_1293 * _1293) / max(_1286, max(lightAim[_1241].w * lightAim[_1241].w, 0.00999999977648258209228515625));
                float _1323;
                if (_1272 == 1)
                {
                    float _1311 = clamp((dot(-_1289, lightAim[_1241].xyz) - lightSide[_1241].x) * lightSide[_1241].y, 0.0, 1.0);
                    _1323 = _1299 * (_1311 * _1311);
                }
                else
                {
                    float _1322;
                    if (_1272 == 2)
                    {
                        _1322 = _1299 * clamp(-dot(_1289, lightAim[_1241].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1322 = _1299;
                    }
                    _1323 = _1322;
                }
                float _1327 = dot(_268, _1289);
                int _1337 = int(lightColor[_1241].w);
                int _1338 = _1337 & 3;
                int _1341 = ((_1337 >> 2) & 15) - 1;
                vec3 _1817;
                if (_352)
                {
                    vec3 _1816;
                    do
                    {
                        if (_1338 == 2)
                        {
                            vec3 _1596;
                            do
                            {
                                float _1354 = dot(_1256, lightAim[_1241].xyz);
                                bool _1360;
                                if ((-_1354) > 0.0)
                                {
                                    _1360 = _1257 > _1260;
                                }
                                else
                                {
                                    _1360 = true;
                                }
                                if (_1360)
                                {
                                    _1596 = vec3(0.0);
                                    break;
                                }
                                vec3 _1367 = normalize(cross(lightAim[_1241].xyz, lightSide[_1241].xyz)) * lightSide[_1241].w;
                                vec3 _1368 = lightPlace[_1241].xyz - lightSide[_1241].xyz;
                                vec3 _1371 = normalize((_1368 - _1367) - pass_TEXCOORD0);
                                vec3 _1372 = lightPlace[_1241].xyz + lightSide[_1241].xyz;
                                vec3 _1375 = normalize((_1372 - _1367) - pass_TEXCOORD0);
                                vec3 _1378 = normalize((_1372 + _1367) - pass_TEXCOORD0);
                                vec3 _1381 = normalize((_1368 + _1367) - pass_TEXCOORD0);
                                float _1383 = dot(_1371, _1375);
                                float _1384 = abs(_1383);
                                float _1392 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1384)) * _1384)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1384) * _1384));
                                float _1403;
                                if (_1383 > 0.0)
                                {
                                    _1403 = _1392;
                                }
                                else
                                {
                                    _1403 = (0.5 * inversesqrt(max(1.0 - (_1383 * _1383), 1.0000000116860974230803549289703e-07))) - _1392;
                                }
                                float _1406 = dot(_1375, _1378);
                                float _1407 = abs(_1406);
                                float _1415 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1407)) * _1407)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1407) * _1407));
                                float _1426;
                                if (_1406 > 0.0)
                                {
                                    _1426 = _1415;
                                }
                                else
                                {
                                    _1426 = (0.5 * inversesqrt(max(1.0 - (_1406 * _1406), 1.0000000116860974230803549289703e-07))) - _1415;
                                }
                                float _1430 = dot(_1378, _1381);
                                float _1431 = abs(_1430);
                                float _1439 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1431)) * _1431)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1431) * _1431));
                                float _1450;
                                if (_1430 > 0.0)
                                {
                                    _1450 = _1439;
                                }
                                else
                                {
                                    _1450 = (0.5 * inversesqrt(max(1.0 - (_1430 * _1430), 1.0000000116860974230803549289703e-07))) - _1439;
                                }
                                float _1454 = dot(_1381, _1371);
                                float _1455 = abs(_1454);
                                float _1463 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1455)) * _1455)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1455) * _1455));
                                float _1474;
                                if (_1454 > 0.0)
                                {
                                    _1474 = _1463;
                                }
                                else
                                {
                                    _1474 = (0.5 * inversesqrt(max(1.0 - (_1454 * _1454), 1.0000000116860974230803549289703e-07))) - _1463;
                                }
                                vec3 _1476 = (((cross(_1371, _1375) * _1403) + (cross(_1375, _1378) * _1426)) + (cross(_1378, _1381) * _1450)) + (cross(_1381, _1371) * _1474);
                                vec3 _1483;
                                if (dot(_1476, _1256) < 0.0)
                                {
                                    _1483 = -_1476;
                                }
                                else
                                {
                                    _1483 = _1476;
                                }
                                float _1484 = length(_1483);
                                float _1493 = (4.0 * length(lightSide[_1241].xyz)) * lightSide[_1241].w;
                                vec3 _1501 = reflect(-_326, _268);
                                float _1502 = dot(_1501, lightAim[_1241].xyz);
                                float _1509;
                                if (_1502 < (-0.001000000047497451305389404296875))
                                {
                                    _1509 = _1354 / _1502;
                                }
                                else
                                {
                                    _1509 = sqrt(_1257);
                                }
                                vec3 _1512 = (pass_TEXCOORD0 + (_1501 * _1509)) - lightPlace[_1241].xyz;
                                vec3 _1527 = ((lightPlace[_1241].xyz + (lightSide[_1241].xyz * clamp(dot(_1512, lightSide[_1241].xyz) / max(dot(lightSide[_1241].xyz, lightSide[_1241].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_1367 * clamp(dot(_1512, _1367) / max(dot(_1367, _1367), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                                float _1529 = max(length(_1527), 0.001000000047497451305389404296875);
                                vec3 _1531 = vec3(_1529);
                                vec3 _1539 = _1527 / _1531;
                                float _1546 = clamp(dot(_268, _1539), 0.0, 1.0);
                                vec3 _1548 = normalize(_1539 + _326);
                                float _1550 = clamp(dot(_268, _1548), 0.0, 1.0);
                                float _1553 = _342 * _342;
                                float _1554 = _1553 * _1553;
                                float _1558 = (((_1550 * _1554) - _1550) * _1550) + 1.0;
                                float _1561 = _1553 / clamp(_1553 + clamp((sqrt(_1493) * 0.25) / _1529, 0.0, 1.0), 0.0, 1.0);
                                float _1567 = 1.0 - _1554;
                                vec3 _1594 = (((((_267 * lightColor[_1241].xyz) * max(((_1484 * _1484) + dot(_268, _1483)) / (_1484 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_1493, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_1241].xyz * clamp(dot((-_1527) / _1531, lightAim[_1241].xyz), 0.0, 1.0)) / vec3(max(_1529 * _1529, 0.00999999977648258209228515625))) * _1546) * ((_347 + ((vec3(clamp(_345 * 2.0, 0.0, 1.0)) - _347) * pow(1.0 - clamp(dot(_326, _1548), 0.0, 1.0), 5.0))) * min((((_1554 / (_1558 * _1558)) * _1561) * _1561) * (0.5 / max((_1546 * sqrt(((_349 * _349) * _1567) + _1554)) + (_349 * sqrt(((_1546 * _1546) * _1567) + _1554)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _1293;
                                _1596 = _1594 * _1293;
                                break;
                            } while(false);
                            _1816 = _1596;
                            break;
                        }
                        bool _1597 = _1338 == 3;
                        float _1604;
                        if (_1597)
                        {
                            _1604 = max(length(lightSide[_1241].xyz), 0.001000000047497451305389404296875);
                        }
                        else
                        {
                            _1604 = 0.0;
                        }
                        float _1605 = lightPlace[_1241].w + _1604;
                        if (_1257 > (_1605 * _1605))
                        {
                            _1816 = vec3(0.0);
                            break;
                        }
                        vec3 _1611 = reflect(-_326, _268);
                        vec3 _1658;
                        float _1659;
                        vec3 _1660;
                        if (_1597)
                        {
                            vec3 _1616 = lightSide[_1241].xyz / vec3(_1604);
                            float _1617 = dot(_1256, _1616);
                            float _1624 = max(sqrt(max(_1257 - (_1617 * _1617), 0.0)), max(lightAim[_1241].w, 0.0500000007450580596923828125));
                            vec3 _1628 = lightPlace[_1241].xyz + (_1616 * clamp(-_1617, -_1604, _1604));
                            vec3 _1629 = _1628 - pass_TEXCOORD0;
                            float _1645 = dot(lightSide[_1241].xyz, _1611);
                            _1658 = lightPlace[_1241].xyz + (lightSide[_1241].xyz * clamp(((dot(_1611, _1256) * _1645) - dot(_1256, lightSide[_1241].xyz)) / max(dot(lightSide[_1241].xyz, lightSide[_1241].xyz) - (_1645 * _1645), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                            _1659 = ((atan((_1604 + _1617) / _1624) + atan((_1604 - _1617) / _1624)) / ((2.0 * _1604) * _1624)) * max(dot(_1629, _1629), max(lightAim[_1241].w * lightAim[_1241].w, 0.00999999977648258209228515625));
                            _1660 = _1628;
                        }
                        else
                        {
                            _1658 = lightPlace[_1241].xyz;
                            _1659 = 1.0;
                            _1660 = lightPlace[_1241].xyz;
                        }
                        vec3 _1661 = _1660 - pass_TEXCOORD0;
                        float _1662 = dot(_1661, _1661);
                        float _1663 = _1662 / _1260;
                        float _1666 = clamp(1.0 - (_1663 * _1663), 0.0, 1.0);
                        vec3 _1673 = (lightColor[_1241].xyz * ((_1666 * _1666) / max(_1662, max(lightAim[_1241].w * lightAim[_1241].w, 0.00999999977648258209228515625)))) * _1659;
                        vec3 _1676 = _1661 * inversesqrt(max(_1662, 9.9999999747524270787835121154785e-07));
                        vec3 _1689;
                        if (_1338 == 1)
                        {
                            float _1686 = clamp((dot(-_1676, lightAim[_1241].xyz) - lightSide[_1241].x) * lightSide[_1241].y, 0.0, 1.0);
                            _1689 = _1673 * (_1686 * _1686);
                        }
                        else
                        {
                            _1689 = _1673;
                        }
                        bool _1694;
                        if (lightAim[_1241].w <= 0.0)
                        {
                            _1694 = _1338 != 3;
                        }
                        else
                        {
                            _1694 = false;
                        }
                        if (_1694)
                        {
                            float _1698 = clamp(dot(_268, _1676), 0.0, 1.0);
                            vec3 _1700 = normalize(_1676 + _326);
                            float _1702 = clamp(dot(_268, _1700), 0.0, 1.0);
                            float _1705 = _342 * _342;
                            float _1706 = _1705 * _1705;
                            float _1710 = (((_1702 * _1706) - _1702) * _1702) + 1.0;
                            float _1712 = _1705 / clamp(_1705, 0.0, 1.0);
                            float _1718 = 1.0 - _1706;
                            _1816 = (_1689 * _1698) * (_267 + ((_347 + ((vec3(clamp(_345 * 2.0, 0.0, 1.0)) - _347) * pow(1.0 - clamp(dot(_326, _1700), 0.0, 1.0), 5.0))) * min((((_1706 / (_1710 * _1710)) * _1712) * _1712) * (0.5 / max((_1698 * sqrt(((_349 * _349) * _1718) + _1706)) + (_349 * sqrt(((_1698 * _1698) * _1718) + _1706)), 9.9999997473787516355514526367188e-05)), 64.0)));
                            break;
                        }
                        vec3 _1745 = _1658 - pass_TEXCOORD0;
                        vec3 _1748 = (_1611 * dot(_1745, _1611)) - _1745;
                        vec3 _1755 = _1745 + (_1748 * clamp(lightAim[_1241].w * inversesqrt(max(dot(_1748, _1748), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                        float _1757 = max(length(_1755), 0.001000000047497451305389404296875);
                        vec3 _1763 = _1755 / vec3(_1757);
                        float _1768 = clamp(dot(_268, _1763), 0.0, 1.0);
                        vec3 _1770 = normalize(_1763 + _326);
                        float _1772 = clamp(dot(_268, _1770), 0.0, 1.0);
                        float _1775 = _342 * _342;
                        float _1776 = _1775 * _1775;
                        float _1780 = (((_1772 * _1776) - _1772) * _1772) + 1.0;
                        float _1783 = _1775 / clamp(_1775 + clamp((lightAim[_1241].w * 0.5) / _1757, 0.0, 1.0), 0.0, 1.0);
                        float _1789 = 1.0 - _1776;
                        _1816 = ((_1689 * clamp(dot(_268, _1676), 0.0, 1.0)) * _267) + ((_1689 * _1768) * ((_347 + ((vec3(clamp(_345 * 2.0, 0.0, 1.0)) - _347) * pow(1.0 - clamp(dot(_326, _1770), 0.0, 1.0), 5.0))) * min((((_1776 / (_1780 * _1780)) * _1783) * _1783) * (0.5 / max((_1768 * sqrt(((_349 * _349) * _1789) + _1776)) + (_349 * sqrt(((_1768 * _1768) * _1789) + _1776)), 9.9999997473787516355514526367188e-05)), 64.0)));
                        break;
                    } while(false);
                    _1817 = _1816;
                }
                else
                {
                    _1817 = (_267 * min(lightColor[_1241].xyz * _1323, vec3(1000.0))) * (clamp(_1327, 0.0, 1.0) + (surfaceGlow.w * clamp(-_1327, 0.0, 1.0)));
                }
                bool _1824;
                if (grassHasLampShadows != 0)
                {
                    _1824 = _1341 >= 0;
                }
                else
                {
                    _1824 = false;
                }
                bool _1829;
                if (_1824)
                {
                    _1829 = any(greaterThan(_1817, vec3(0.0)));
                }
                else
                {
                    _1829 = false;
                }
                vec3 _2011;
                if (_1829)
                {
                    float _2009;
                    do
                    {
                        vec3 _1836 = pass_TEXCOORD0 - lightPlace[_1241].xyz;
                        float _1845 = ((2.0 * lightShadowPlace[_1341].w) * length(_1836)) / (lightShadowPlace[_1341].z / lightShadowTexel);
                        vec3 _1855 = _1836 + ((_268 * _1845) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_268, -normalize(_1836)), 0.0, 1.0)))));
                        bool _1861;
                        if (_1338 != 0)
                        {
                            _1861 = _1338 == 3;
                        }
                        else
                        {
                            _1861 = true;
                        }
                        vec3 _1939;
                        vec2 _1940;
                        if (_1861)
                        {
                            int _1918;
                            vec3 _1919;
                            do
                            {
                                vec3 _1867 = abs(_1855);
                                float _1868 = _1867.x;
                                float _1869 = _1867.y;
                                bool _1875;
                                if (_1868 >= _1869)
                                {
                                    _1875 = _1868 >= _1867.z;
                                }
                                else
                                {
                                    _1875 = false;
                                }
                                if (_1875)
                                {
                                    bool _1879 = _1855.x > 0.0;
                                    float _1887;
                                    if (_1879)
                                    {
                                        _1887 = _1855.z;
                                    }
                                    else
                                    {
                                        _1887 = -_1855.z;
                                    }
                                    _1918 = _1879 ? 0 : 1;
                                    _1919 = vec3(_1887, _1855.y, _1868);
                                    break;
                                }
                                float _1890 = _1867.z;
                                if (_1869 >= _1890)
                                {
                                    bool _1895 = _1855.y > 0.0;
                                    float _1903;
                                    if (_1895)
                                    {
                                        _1903 = _1855.x;
                                    }
                                    else
                                    {
                                        _1903 = -_1855.x;
                                    }
                                    _1918 = _1895 ? 2 : 3;
                                    _1919 = vec3(_1903, _1855.z, _1869);
                                    break;
                                }
                                bool _1907 = _1855.z > 0.0;
                                float _1915;
                                if (_1907)
                                {
                                    _1915 = -_1855.x;
                                }
                                else
                                {
                                    _1915 = _1855.x;
                                }
                                _1918 = _1907 ? 4 : 5;
                                _1919 = vec3(_1915, _1855.y, _1890);
                                break;
                            } while(false);
                            _1939 = _1919;
                            _1940 = lightShadowPlace[_1341].xy + (vec2(float(_1918 - 3 * (_1918 / 3)), float(_1918 / 3)) * lightShadowPlace[_1341].z);
                        }
                        else
                        {
                            bvec3 _1930 = bvec3(abs(lightAim[_1241].y) > 0.9900000095367431640625);
                            vec3 _1933 = normalize(cross(lightAim[_1241].xyz, vec3(_1930.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1930.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1930.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                            _1939 = vec3(dot(_1855, _1933), dot(_1855, cross(_1933, lightAim[_1241].xyz)), dot(_1855, lightAim[_1241].xyz));
                            _1940 = lightShadowPlace[_1341].xy;
                        }
                        if (_1939.z <= 0.0500000007450580596923828125)
                        {
                            _2009 = 1.0;
                            break;
                        }
                        vec2 _1950 = ((_1939.xy / vec2(_1939.z * lightShadowPlace[_1341].w)) * 0.5) + vec2(0.5);
                        bool _1958;
                        if (!any(lessThan(_1950, vec2(0.0))))
                        {
                            _1958 = any(greaterThan(_1950, vec2(1.0)));
                        }
                        else
                        {
                            _1958 = true;
                        }
                        if (_1958)
                        {
                            _2009 = 1.0;
                            break;
                        }
                        float _1968 = (lightPlace[_1241].w / (lightPlace[_1241].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_1939.z - (_1845 * 1.5), 0.0500000007450580596923828125)));
                        vec2 _1969 = vec2(lightShadowTexel);
                        vec2 _1970 = _1940 + _1969;
                        vec2 _1973 = (_1940 + vec2(lightShadowPlace[_1341].z)) - _1969;
                        vec2 _1975 = _1940 + (_1950 * lightShadowPlace[_1341].z);
                        float _1976 = lightShadowTexel * 1.7000000476837158203125;
                        float _1984;
                        _1984 = textureLod(lightShadowMap, vec3(clamp(_1975, _1970, _1973), _1968), 0.0) * 1.5;
                        for (int _1987 = 0; _1987 < 8; )
                        {
                            float _1993 = (float(_1987) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                            _1984 += textureLod(lightShadowMap, vec3(clamp(_1975 + ((vec2(cos(_1993), sin(_1993)) * (((_1987 - 2 * (_1987 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _1976), _1970, _1973), _1968), 0.0);
                            _1987++;
                            continue;
                        }
                        _2009 = _1984 * 0.10526315867900848388671875;
                        break;
                    } while(false);
                    _2011 = _1817 * _2009;
                }
                else
                {
                    _2011 = _1817;
                }
                _1239 = _1238 + _2011;
            }
            else
            {
                _1239 = _1238;
            }
            _1238 = _1239;
            _1241++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2015 = _1238 * exposure;
    vec3 _2090;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2090 = _2015;
            break;
        }
        vec3 _2023 = pass_TEXCOORD0 - viewPos;
        float _2025 = max(length(_2023), 0.001000000047497451305389404296875);
        float _2029 = dot(_2023, sunDirection) / _2025;
        float _2032 = airAhead * airAhead;
        float _2038 = inversesqrt(max((1.0 + _2032) - ((2.0 * airAhead) * _2029), 9.9999997473787516355514526367188e-05));
        float _2067 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2070 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2071 = _2070 - _2067;
        float _2085;
        if (abs(_2071) > 0.001000000047497451305389404296875)
        {
            _2085 = (exp(-_2067) - exp(-_2070)) / _2071;
        }
        else
        {
            _2085 = exp(-_2067);
        }
        _2090 = mix(((airEven * (1.0 + (_2029 * _2029))) + (airForward * ((((1.0 - _2032) * _2038) * _2038) * _2038))) + airAround, _2015, exp((-airHides) * (_2025 * _2085)));
        break;
    } while(false);
    vec3 _2128;
    if (isUnbounded != 0)
    {
        _2128 = _2090;
    }
    else
    {
        vec3 _2127;
        do
        {
            float _2103 = max(_2090.x, max(_2090.y, _2090.z));
            if (_2103 < 0.7599999904632568359375)
            {
                _2127 = _2090;
                break;
            }
            float _2109 = 1.0 - (0.0576000027358531951904296875 / (_2103 + (-0.519999980926513671875)));
            _2127 = mix(mix(vec3(_2109), (_2090 * _2109) / vec3(_2103), vec3(1.0 / ((0.1500000059604644775390625 * (_2103 - _2109)) + 1.0))), mix(_2090, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2090, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2090)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2128 = _2127;
    }
    bool _2133;
    vec3 _2151;
    do
    {
        _2133 = mistAhead.w <= 0.0;
        if (_2133)
        {
            _2151 = viewPos;
            break;
        }
        vec3 _2138 = pass_TEXCOORD0 - mistEye;
        _2151 = mistEye + (_2138 * min(1.0 / max(dot(_2138, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2225;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2225 = _2128;
            break;
        }
        vec3 _2159 = pass_TEXCOORD0 - _2151;
        float _2166 = sqrt(dot(_2159, _2159) * dot(sunDirection.xz, sunDirection.xz));
        float _2175;
        if (_2166 > 9.9999997473787516355514526367188e-05)
        {
            _2175 = clamp(dot(_2159.xz, sunDirection.xz) / _2166, 0.0, 1.0);
        }
        else
        {
            _2175 = 0.0;
        }
        float _2202 = max((_2151.y - fogFloor) * fogThinning, -4.0);
        float _2205 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2206 = _2205 - _2202;
        float _2220;
        if (abs(_2206) > 0.001000000047497451305389404296875)
        {
            _2220 = (exp(-_2202) - exp(-_2205)) / _2206;
        }
        else
        {
            _2220 = exp(-_2202);
        }
        _2225 = mix(mix(fogColor, fogSunColor, vec3(_2175)) + (fogGlow * pow(clamp(dot(normalize(_2159), sunDirection), 0.0, 1.0), 12.0)), _2128, vec3(exp(((-fogThickness) * length(_2159)) * _2220)));
        break;
    } while(false);
    vec3 _2359;
    do
    {
        if (_2133)
        {
            _2359 = _2225;
            break;
        }
        vec3 _2232 = pass_TEXCOORD0 - mistEye;
        float _2236 = dot(_2232, mistAhead.xyz);
        vec2 _2250 = vec2(0.5) + ((vec2(dot(_2232, mistAcross.xyz), dot(_2232, mistUpward.xyz)) * 0.5) / vec2(max(_2236, 9.9999997473787516355514526367188e-05)));
        float _2258 = sqrt(clamp(_2236 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2261 = floor(_2258 + (-0.5));
        float _2262 = (_2258 - 1.0) - _2261;
        float _2263 = _2261 - 1.0;
        vec4 _2288;
        do
        {
            if (_2263 < 0.0)
            {
                _2288 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2278 = mistTile.xy * 0.5;
            _2288 = textureLod(mistMap, (vec2(_2263 - mistTile.z * trunc(_2263 / mistTile.z), floor(_2263 / mistTile.z)) + clamp(_2250, _2278, vec2(1.0) - _2278)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2289 = 0.5 - _2262;
        float _2295 = min(_2261 + 1.0, mistUpward.w - 1.0);
        vec4 _2320;
        do
        {
            if (_2295 < 0.0)
            {
                _2320 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2310 = mistTile.xy * 0.5;
            _2320 = textureLod(mistMap, (vec2(_2295 - mistTile.z * trunc(_2295 / mistTile.z), floor(_2295 / mistTile.z)) + clamp(_2250, _2310, vec2(1.0) - _2310)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2321 = 0.5 + _2262;
        vec4 _2349;
        do
        {
            if (_2261 < 0.0)
            {
                _2349 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2339 = mistTile.xy * 0.5;
            _2349 = textureLod(mistMap, (vec2(_2261 - mistTile.z * trunc(_2261 / mistTile.z), floor(_2261 / mistTile.z)) + clamp(_2250, _2339, vec2(1.0) - _2339)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2354 = ((_2288 * ((0.5 * _2289) * _2289)) + (_2349 * (0.75 - (_2262 * _2262)))) + (_2320 * ((0.5 * _2321) * _2321));
        _2359 = (_2225 * _2354.w) + _2354.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2359, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
