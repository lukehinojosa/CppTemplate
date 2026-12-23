// Made from grass_capsules.frag.hlsl by tools/build_shaders.py; edit that file instead. c8d1bcaeeaa15069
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
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _166;
    if (surfaceGlow.w <= 0.0)
    {
        _166 = mix(vec3(1.0), colDiffuse.xyz * texture(texture0, pass_TEXCOORD1).xyz, vec3(pass_TEXCOORD2.w));
    }
    else
    {
        _166 = colDiffuse.xyz;
    }
    vec3 _169 = _166 * clamp(pass_TEXCOORD2.xyz, vec3(0.0), vec3(1.0));
    vec3 _175 = normalize(pass_TEXCOORD3);
    vec3 _176 = _175 * _175;
    float _182 = _176.x;
    float _189 = _176.y;
    float _197 = _176.z;
    vec3 _205 = -_175;
    float _230;
    _230 = 0.0;
    float _231;
    int _233 = 0;
    for (;;)
    {
        bool _243;
        if (_233 < 16)
        {
            _243 = _233 < capsuleCount;
        }
        else
        {
            _243 = false;
        }
        if (_243)
        {
            vec3 _248 = capsuleBodies[_233].xyz - pass_TEXCOORD0;
            if (dot(_248, _248) > (capsuleBodies[_233].w * capsuleBodies[_233].w))
            {
                _231 = _230;
                int _234 = _233 + 1;
                _230 = _231;
                _233 = _234;
                continue;
            }
            int _258 = int(capsuleParts[_233].x);
            int _261 = int(capsuleParts[_233].y);
            float _263;
            _263 = _230;
            float _264;
            int _266 = _258;
            for (;;)
            {
                bool _275;
                if (_266 < (_258 + _261))
                {
                    _275 = _266 < 96;
                }
                else
                {
                    _275 = false;
                }
                if (_275)
                {
                    vec3 _285 = ((capsuleFrom[_266].xyz + capsuleTo[_266].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_285, _285) < (capsuleTo[_266].w * capsuleTo[_266].w))
                    {
                        vec3 _294 = capsuleFrom[_266].xyz - pass_TEXCOORD0;
                        vec3 _295 = capsuleTo[_266].xyz - pass_TEXCOORD0;
                        vec3 _296 = _295 - _294;
                        float _298 = max(dot(_296, _296), 9.9999999392252902907785028219223e-09);
                        float _301 = (-dot(_294, _296)) / _298;
                        vec3 _304 = _294 + (_296 * clamp(_301, 0.0, 1.0));
                        float _306 = max(length(_304), capsuleFrom[_266].w);
                        float _311 = inversesqrt(_298);
                        vec3 _312 = _296 * _311;
                        float _314 = max(length(_294), capsuleFrom[_266].w);
                        float _316 = max(length(_295), capsuleFrom[_266].w);
                        float _342 = capsuleTo[_266].w - ((0.5 * _298) * _311);
                        _264 = _263 + ((clamp((((dot(_175, _294) / _314) + (dot(_175, _295) / _316)) + ((2.0 * dot(_175, _304)) / _306)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _306) * _306) / max(_342 * _342, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_266].w * capsuleFrom[_266].w) / (_306 * _306)) + (((0.6366198062896728515625 * capsuleFrom[_266].w) / max(length(_294 + (_296 * _301)), capsuleFrom[_266].w)) * abs((dot(_295, _312) / _316) - (dot(_294, _312) / _314)))));
                    }
                    else
                    {
                        _264 = _263;
                    }
                    _263 = _264;
                    _266++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _231 = _263;
            int _234 = _233 + 1;
            _230 = _231;
            _233 = _234;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _356 = (((((ambientCube[int(_175.x < 0.0)] * _182) + (ambientCube[(_175.y < 0.0) ? 3 : 2] * _189)) + (ambientCube[(_175.z < 0.0) ? 5 : 4] * _197)).xyz * (1.0 + surfaceMoreSky)) + ((((ambientCube[int(_205.x < 0.0)] * _182) + (ambientCube[(_205.y < 0.0) ? 3 : 2] * _189)) + (ambientCube[(_205.z < 0.0) ? 5 : 4] * _197)).xyz * surfaceGlow.w)) * exp(-_230);
    vec3 _710;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _373;
        bool _376;
        vec3 _365 = normalize(sunDirection);
        float _492;
        do
        {
            _373 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            _376 = shadowsEnabled != 0;
            bool _382;
            if (_376)
            {
                _382 = shadowCount == 0;
            }
            else
            {
                _382 = true;
            }
            bool _388;
            if (!_382)
            {
                _388 = _373.z > 1.0;
            }
            else
            {
                _388 = true;
            }
            if (_388)
            {
                _492 = 0.0;
                break;
            }
            float _394 = 1.0 - (32.0 * shadowTexel);
            vec2 _398 = _373.xy - vec2(0.5);
            vec2 _403 = abs((_398 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _407 = max(_403.x, _403.y) * 2.0;
            bool _414;
            if (_407 >= _394)
            {
                _414 = shadowCount > 1;
            }
            else
            {
                _414 = false;
            }
            int _415 = int(_414);
            bool _416 = false;
            bool _417 = true;
            float _433;
            if (!_414)
            {
                _433 = _407;
            }
            else
            {
                vec2 _428 = abs((_398 * shadowAreas[1].x) + shadowAreas[1].yz);
                _433 = max(_428.x, _428.y) * 2.0;
            }
            if (_433 >= _394)
            {
                _492 = 0.0;
                break;
            }
            float _439 = _365.y;
            float _459 = _373.z - ((shadowTexelDepth / shadowAreas[_415].x) * (2.0 + (2.5 * min(sqrt(max(1.0 - (_439 * _439), 0.0)) / max(_439, 0.001000000047497451305389404296875), 40.0))));
            int _465 = 0;
            int _466 = 0;
            float _477 = 1.0 - textureLod(shadowMap, vec3((vec2(float(_415 - 2 * (_415 / 2)), 0.0) + vec3(((_398 * shadowAreas[_415].x) + vec2(0.5)) + shadowAreas[_415].yz, _459).xy) * shadowSpace, _459), 0.0);
            int _478 = 2;
            int _479 = 1;
            float _491;
            if ((_414 ? 2 : 1) < shadowCount)
            {
                _491 = _477;
            }
            else
            {
                _491 = _477 * clamp((_394 - _433) * 8.3333339691162109375, 0.0, 1.0);
            }
            _492 = _491;
            break;
        } while(false);
        float _493 = 1.0 - _492;
        bool _499;
        if (_376)
        {
            _499 = shadowCount == 0;
        }
        else
        {
            _499 = true;
        }
        bool _505;
        if (!_499)
        {
            _505 = _373.z > 1.0;
        }
        else
        {
            _505 = true;
        }
        bool _530;
        if (!_505)
        {
            int _511 = shadowCount - 1;
            vec2 _520 = abs(((_373.xy - vec2(0.5)) * shadowAreas[_511].x) + shadowAreas[_511].yz);
            _530 = (max(_520.x, _520.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _530 = true;
        }
        float _654;
        if (_530)
        {
            float _536 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _538;
            _538 = 1.0;
            float _539;
            int _541 = 0;
            for (;;)
            {
                bool _551;
                if (_541 < 16)
                {
                    _551 = _541 < capsuleCount;
                }
                else
                {
                    _551 = false;
                }
                if (_551)
                {
                    vec3 _556 = capsuleBodies[_541].xyz - pass_TEXCOORD0;
                    vec3 _560 = _556 - (_365 * clamp(dot(_556, _365), 0.0, 10000.0));
                    if (dot(_560, _560) > (capsuleParts[_541].z * capsuleParts[_541].z))
                    {
                        _539 = _538;
                        int _542 = _541 + 1;
                        _538 = _539;
                        _541 = _542;
                        continue;
                    }
                    int _570 = int(capsuleParts[_541].x);
                    int _573 = int(capsuleParts[_541].y);
                    float _575;
                    _575 = _538;
                    float _576;
                    int _578 = _570;
                    for (;;)
                    {
                        bool _587;
                        if (_578 < (_570 + _573))
                        {
                            _587 = _578 < 96;
                        }
                        else
                        {
                            _587 = false;
                        }
                        if (_587)
                        {
                            float _652;
                            do
                            {
                                vec3 _595 = capsuleFrom[_578].xyz - pass_TEXCOORD0;
                                vec3 _599 = capsuleTo[_578].xyz - capsuleFrom[_578].xyz;
                                float _601 = max(dot(_599, _599), 9.9999999392252902907785028219223e-09);
                                float _602 = dot(_365, _599);
                                float _604 = dot(_599, _595);
                                float _606 = _601 - (_602 * _602);
                                vec3 _611 = _595 + (_599 * clamp((-_604) / _601, 0.0, 1.0));
                                if (dot(_611, _611) < ((2.25 * capsuleFrom[_578].w) * capsuleFrom[_578].w))
                                {
                                    _652 = 1.0;
                                    break;
                                }
                                float _627;
                                if (_606 > 9.9999999392252902907785028219223e-09)
                                {
                                    _627 = clamp(((dot(_365, _595) * _601) - (_602 * _604)) / _606, 0.0, 10000.0);
                                }
                                else
                                {
                                    _627 = 0.0;
                                }
                                vec3 _633 = _595 + (_599 * clamp(((_602 * _627) - _604) / _601, 0.0, 1.0));
                                float _635 = clamp(dot(_365, _633), 0.0, 10000.0);
                                float _636 = max(_635, capsuleFrom[_578].w);
                                float _640 = length(_633 - (_365 * _635)) / _636;
                                float _641 = capsuleFrom[_578].w / _636;
                                _652 = 1.0 - clamp((min(_640 + _641, _536) - max(_640 - _641, -_536)) / (2.0 * _536), 0.0, 1.0);
                                break;
                            } while(false);
                            _576 = _575 * _652;
                            _575 = _576;
                            _578++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _539 = _575;
                    int _542 = _541 + 1;
                    _538 = _539;
                    _541 = _542;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _654 = _493 * _538;
        }
        else
        {
            _654 = _493;
        }
        float _655 = dot(_175, _365);
        float _700;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _700 = 1.0;
                break;
            }
            vec2 _677 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _679 = abs(_677 - vec2(0.5));
            _700 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _677, 0.0).x, clamp((0.5 - max(_679.x, _679.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _710 = _356 + (sunColor * ((_654 * _700) * (clamp(_655, 0.0, 1.0) + (surfaceGlow.w * clamp(-_655, 0.0, 1.0)))));
    }
    else
    {
        _710 = _356;
    }
    vec3 _712;
    _712 = _710;
    vec3 _713;
    int _715 = 0;
    for (;;)
    {
        bool _725;
        if (_715 < 32)
        {
            _725 = _715 < lightCount;
        }
        else
        {
            _725 = false;
        }
        if (_725)
        {
            vec3 _730 = lightPlace[_715].xyz - pass_TEXCOORD0;
            float _731 = dot(_730, _730);
            float _734 = lightPlace[_715].w * lightPlace[_715].w;
            if (_731 < _734)
            {
                int _746 = int(lightColor[_715].w) & 3;
                vec3 _759;
                if (_746 >= 2)
                {
                    _759 = _730 + (lightSide[_715].xyz * clamp((-dot(_730, lightSide[_715].xyz)) / max(dot(lightSide[_715].xyz, lightSide[_715].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _759 = _730;
                }
                float _760 = dot(_759, _759);
                vec3 _763 = _759 * inversesqrt(max(_760, 9.9999999747524270787835121154785e-07));
                float _764 = _731 / _734;
                float _767 = clamp(1.0 - (_764 * _764), 0.0, 1.0);
                float _773 = (_767 * _767) / max(_760, max(lightAim[_715].w * lightAim[_715].w, 0.00999999977648258209228515625));
                float _797;
                if (_746 == 1)
                {
                    float _785 = clamp((dot(-_763, lightAim[_715].xyz) - lightSide[_715].x) * lightSide[_715].y, 0.0, 1.0);
                    _797 = _773 * (_785 * _785);
                }
                else
                {
                    float _796;
                    if (_746 == 2)
                    {
                        _796 = _773 * clamp(-dot(_763, lightAim[_715].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _796 = _773;
                    }
                    _797 = _796;
                }
                float _801 = dot(_175, _763);
                _713 = _712 + (min(lightColor[_715].xyz * _797, vec3(1000.0)) * (clamp(_801, 0.0, 1.0) + (surfaceGlow.w * clamp(-_801, 0.0, 1.0))));
            }
            else
            {
                _713 = _712;
            }
            _712 = _713;
            _715++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _812 = _712 * ((_169 * ((_169 * ((_169 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * exposure);
    vec3 _850;
    if (isUnbounded != 0)
    {
        _850 = _812;
    }
    else
    {
        vec3 _849;
        do
        {
            float _825 = max(_812.x, max(_812.y, _812.z));
            if (_825 < 0.7599999904632568359375)
            {
                _849 = _812;
                break;
            }
            float _831 = 1.0 - (0.0576000027358531951904296875 / (_825 + (-0.519999980926513671875)));
            _849 = mix(mix(vec3(_831), (_812 * _831) / vec3(_825), vec3(1.0 / ((0.1500000059604644775390625 * (_825 - _831)) + 1.0))), mix(_812, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_812, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _812)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _850 = _849;
    }
    vec3 _925;
    do
    {
        if (fogThickness <= 0.0)
        {
            _925 = _850;
            break;
        }
        vec3 _860 = pass_TEXCOORD0 - viewPos;
        float _867 = sqrt(dot(_860, _860) * dot(sunDirection.xz, sunDirection.xz));
        float _876;
        if (_867 > 9.9999997473787516355514526367188e-05)
        {
            _876 = clamp(dot(_860.xz, sunDirection.xz) / _867, 0.0, 1.0);
        }
        else
        {
            _876 = 0.0;
        }
        float _902 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _905 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _906 = _905 - _902;
        float _920;
        if (abs(_906) > 0.001000000047497451305389404296875)
        {
            _920 = (exp(-_902) - exp(-_905)) / _906;
        }
        else
        {
            _920 = exp(-_902);
        }
        _925 = mix(mix(fogColor, fogSunColor, vec3(_876)) + (fogGlow * pow(clamp(dot(normalize(_860), sunDirection), 0.0, 1.0), 12.0)), _850, vec3(exp(((-fogThickness) * length(_860)) * _920)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_925, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
