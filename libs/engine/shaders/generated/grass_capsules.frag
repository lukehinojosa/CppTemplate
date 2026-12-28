// Made from grass_capsules.frag.hlsl by tools/build_shaders.py; edit that file instead. 227083a752900491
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
    vec3 _174 = _169 * ((_169 * ((_169 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _175 = normalize(pass_TEXCOORD3);
    vec3 _176 = _175 * _175;
    float _182 = _176.x;
    float _189 = _176.y;
    float _197 = _176.z;
    vec3 _205 = -_175;
    float _231;
    _231 = 0.0;
    float _232;
    int _234 = 0;
    for (;;)
    {
        bool _244;
        if (_234 < 16)
        {
            _244 = _234 < capsuleCount;
        }
        else
        {
            _244 = false;
        }
        if (_244)
        {
            vec3 _249 = capsuleBodies[_234].xyz - pass_TEXCOORD0;
            if (dot(_249, _249) > (capsuleBodies[_234].w * capsuleBodies[_234].w))
            {
                _232 = _231;
                int _235 = _234 + 1;
                _231 = _232;
                _234 = _235;
                continue;
            }
            int _259 = int(capsuleParts[_234].x);
            int _262 = int(capsuleParts[_234].y);
            float _264;
            _264 = _231;
            float _265;
            int _267 = _259;
            for (;;)
            {
                bool _276;
                if (_267 < (_259 + _262))
                {
                    _276 = _267 < 96;
                }
                else
                {
                    _276 = false;
                }
                if (_276)
                {
                    vec3 _286 = ((capsuleFrom[_267].xyz + capsuleTo[_267].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_286, _286) < (capsuleTo[_267].w * capsuleTo[_267].w))
                    {
                        vec3 _295 = capsuleFrom[_267].xyz - pass_TEXCOORD0;
                        vec3 _296 = capsuleTo[_267].xyz - pass_TEXCOORD0;
                        vec3 _297 = _296 - _295;
                        float _299 = max(dot(_297, _297), 9.9999999392252902907785028219223e-09);
                        float _302 = (-dot(_295, _297)) / _299;
                        vec3 _305 = _295 + (_297 * clamp(_302, 0.0, 1.0));
                        float _307 = max(length(_305), capsuleFrom[_267].w);
                        float _312 = inversesqrt(_299);
                        vec3 _313 = _297 * _312;
                        float _315 = max(length(_295), capsuleFrom[_267].w);
                        float _317 = max(length(_296), capsuleFrom[_267].w);
                        float _343 = capsuleTo[_267].w - ((0.5 * _299) * _312);
                        _265 = _264 + ((clamp((((dot(_175, _295) / _315) + (dot(_175, _296) / _317)) + ((2.0 * dot(_175, _305)) / _307)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _307) * _307) / max(_343 * _343, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_267].w * capsuleFrom[_267].w) / (_307 * _307)) + (((0.6366198062896728515625 * capsuleFrom[_267].w) / max(length(_295 + (_297 * _302)), capsuleFrom[_267].w)) * abs((dot(_296, _313) / _317) - (dot(_295, _313) / _315)))));
                    }
                    else
                    {
                        _265 = _264;
                    }
                    _264 = _265;
                    _267++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _232 = _264;
            int _235 = _234 + 1;
            _231 = _232;
            _234 = _235;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _357 = (_174 * (((((ambientCube[int(_175.x < 0.0)] * _182) + (ambientCube[(_175.y < 0.0) ? 3 : 2] * _189)) + (ambientCube[(_175.z < 0.0) ? 5 : 4] * _197)).xyz * (1.0 + surfaceMoreSky)) + ((((ambientCube[int(_205.x < 0.0)] * _182) + (ambientCube[(_205.y < 0.0) ? 3 : 2] * _189)) + (ambientCube[(_205.z < 0.0) ? 5 : 4] * _197)).xyz * surfaceGlow.w))) * exp(-_231);
    vec3 _712;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _374;
        bool _377;
        vec3 _366 = normalize(sunDirection);
        float _493;
        do
        {
            _374 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            _377 = shadowsEnabled != 0;
            bool _383;
            if (_377)
            {
                _383 = shadowCount == 0;
            }
            else
            {
                _383 = true;
            }
            bool _389;
            if (!_383)
            {
                _389 = _374.z > 1.0;
            }
            else
            {
                _389 = true;
            }
            if (_389)
            {
                _493 = 0.0;
                break;
            }
            float _395 = 1.0 - (32.0 * shadowTexel);
            vec2 _399 = _374.xy - vec2(0.5);
            vec2 _404 = abs((_399 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _408 = max(_404.x, _404.y) * 2.0;
            bool _415;
            if (_408 >= _395)
            {
                _415 = shadowCount > 1;
            }
            else
            {
                _415 = false;
            }
            int _416 = int(_415);
            bool _417 = false;
            bool _418 = true;
            float _434;
            if (!_415)
            {
                _434 = _408;
            }
            else
            {
                vec2 _429 = abs((_399 * shadowAreas[1].x) + shadowAreas[1].yz);
                _434 = max(_429.x, _429.y) * 2.0;
            }
            if (_434 >= _395)
            {
                _493 = 0.0;
                break;
            }
            float _440 = _366.y;
            float _460 = _374.z - ((shadowTexelDepth / shadowAreas[_416].x) * (2.0 + (2.5 * min(sqrt(max(1.0 - (_440 * _440), 0.0)) / max(_440, 0.001000000047497451305389404296875), 40.0))));
            int _466 = 0;
            int _467 = 0;
            float _478 = 1.0 - textureLod(shadowMap, vec3((vec2(float(_416 - 2 * (_416 / 2)), 0.0) + vec3(((_399 * shadowAreas[_416].x) + vec2(0.5)) + shadowAreas[_416].yz, _460).xy) * shadowSpace, _460), 0.0);
            int _479 = 2;
            int _480 = 1;
            float _492;
            if ((_415 ? 2 : 1) < shadowCount)
            {
                _492 = _478;
            }
            else
            {
                _492 = _478 * clamp((_395 - _434) * 8.3333339691162109375, 0.0, 1.0);
            }
            _493 = _492;
            break;
        } while(false);
        float _494 = 1.0 - _493;
        bool _500;
        if (_377)
        {
            _500 = shadowCount == 0;
        }
        else
        {
            _500 = true;
        }
        bool _506;
        if (!_500)
        {
            _506 = _374.z > 1.0;
        }
        else
        {
            _506 = true;
        }
        bool _531;
        if (!_506)
        {
            int _512 = shadowCount - 1;
            vec2 _521 = abs(((_374.xy - vec2(0.5)) * shadowAreas[_512].x) + shadowAreas[_512].yz);
            _531 = (max(_521.x, _521.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _531 = true;
        }
        float _655;
        if (_531)
        {
            float _537 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _539;
            _539 = 1.0;
            float _540;
            int _542 = 0;
            for (;;)
            {
                bool _552;
                if (_542 < 16)
                {
                    _552 = _542 < capsuleCount;
                }
                else
                {
                    _552 = false;
                }
                if (_552)
                {
                    vec3 _557 = capsuleBodies[_542].xyz - pass_TEXCOORD0;
                    vec3 _561 = _557 - (_366 * clamp(dot(_557, _366), 0.0, 10000.0));
                    if (dot(_561, _561) > (capsuleParts[_542].z * capsuleParts[_542].z))
                    {
                        _540 = _539;
                        int _543 = _542 + 1;
                        _539 = _540;
                        _542 = _543;
                        continue;
                    }
                    int _571 = int(capsuleParts[_542].x);
                    int _574 = int(capsuleParts[_542].y);
                    float _576;
                    _576 = _539;
                    float _577;
                    int _579 = _571;
                    for (;;)
                    {
                        bool _588;
                        if (_579 < (_571 + _574))
                        {
                            _588 = _579 < 96;
                        }
                        else
                        {
                            _588 = false;
                        }
                        if (_588)
                        {
                            float _653;
                            do
                            {
                                vec3 _596 = capsuleFrom[_579].xyz - pass_TEXCOORD0;
                                vec3 _600 = capsuleTo[_579].xyz - capsuleFrom[_579].xyz;
                                float _602 = max(dot(_600, _600), 9.9999999392252902907785028219223e-09);
                                float _603 = dot(_366, _600);
                                float _605 = dot(_600, _596);
                                float _607 = _602 - (_603 * _603);
                                vec3 _612 = _596 + (_600 * clamp((-_605) / _602, 0.0, 1.0));
                                if (dot(_612, _612) < ((2.25 * capsuleFrom[_579].w) * capsuleFrom[_579].w))
                                {
                                    _653 = 1.0;
                                    break;
                                }
                                float _628;
                                if (_607 > 9.9999999392252902907785028219223e-09)
                                {
                                    _628 = clamp(((dot(_366, _596) * _602) - (_603 * _605)) / _607, 0.0, 10000.0);
                                }
                                else
                                {
                                    _628 = 0.0;
                                }
                                vec3 _634 = _596 + (_600 * clamp(((_603 * _628) - _605) / _602, 0.0, 1.0));
                                float _636 = clamp(dot(_366, _634), 0.0, 10000.0);
                                float _637 = max(_636, capsuleFrom[_579].w);
                                float _641 = length(_634 - (_366 * _636)) / _637;
                                float _642 = capsuleFrom[_579].w / _637;
                                _653 = 1.0 - clamp((min(_641 + _642, _537) - max(_641 - _642, -_537)) / (2.0 * _537), 0.0, 1.0);
                                break;
                            } while(false);
                            _577 = _576 * _653;
                            _576 = _577;
                            _579++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _540 = _576;
                    int _543 = _542 + 1;
                    _539 = _540;
                    _542 = _543;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _655 = _494 * _539;
        }
        else
        {
            _655 = _494;
        }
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
        float _702 = dot(_175, _366);
        _712 = _357 + ((_174 * sunColor) * ((_655 * _700) * (clamp(_702, 0.0, 1.0) + (surfaceGlow.w * clamp(-_702, 0.0, 1.0)))));
    }
    else
    {
        _712 = _357;
    }
    vec3 _714;
    _714 = _712;
    vec3 _715;
    int _717 = 0;
    for (;;)
    {
        bool _727;
        if (_717 < 32)
        {
            _727 = _717 < lightCount;
        }
        else
        {
            _727 = false;
        }
        if (_727)
        {
            vec3 _732 = lightPlace[_717].xyz - pass_TEXCOORD0;
            float _733 = dot(_732, _732);
            float _736 = lightPlace[_717].w * lightPlace[_717].w;
            if (_733 < _736)
            {
                int _748 = int(lightColor[_717].w) & 3;
                vec3 _761;
                if (_748 >= 2)
                {
                    _761 = _732 + (lightSide[_717].xyz * clamp((-dot(_732, lightSide[_717].xyz)) / max(dot(lightSide[_717].xyz, lightSide[_717].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _761 = _732;
                }
                float _762 = dot(_761, _761);
                vec3 _765 = _761 * inversesqrt(max(_762, 9.9999999747524270787835121154785e-07));
                float _766 = _733 / _736;
                float _769 = clamp(1.0 - (_766 * _766), 0.0, 1.0);
                float _775 = (_769 * _769) / max(_762, max(lightAim[_717].w * lightAim[_717].w, 0.00999999977648258209228515625));
                float _799;
                if (_748 == 1)
                {
                    float _787 = clamp((dot(-_765, lightAim[_717].xyz) - lightSide[_717].x) * lightSide[_717].y, 0.0, 1.0);
                    _799 = _775 * (_787 * _787);
                }
                else
                {
                    float _798;
                    if (_748 == 2)
                    {
                        _798 = _775 * clamp(-dot(_765, lightAim[_717].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _798 = _775;
                    }
                    _799 = _798;
                }
                float _803 = dot(_175, _765);
                _715 = _714 + ((_174 * min(lightColor[_717].xyz * _799, vec3(1000.0))) * (clamp(_803, 0.0, 1.0) + (surfaceGlow.w * clamp(-_803, 0.0, 1.0))));
            }
            else
            {
                _715 = _714;
            }
            _714 = _715;
            _717++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _814 = _714 * exposure;
    vec3 _852;
    if (isUnbounded != 0)
    {
        _852 = _814;
    }
    else
    {
        vec3 _851;
        do
        {
            float _827 = max(_814.x, max(_814.y, _814.z));
            if (_827 < 0.7599999904632568359375)
            {
                _851 = _814;
                break;
            }
            float _833 = 1.0 - (0.0576000027358531951904296875 / (_827 + (-0.519999980926513671875)));
            _851 = mix(mix(vec3(_833), (_814 * _833) / vec3(_827), vec3(1.0 / ((0.1500000059604644775390625 * (_827 - _833)) + 1.0))), mix(_814, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_814, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _814)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _852 = _851;
    }
    vec3 _927;
    do
    {
        if (fogThickness <= 0.0)
        {
            _927 = _852;
            break;
        }
        vec3 _862 = pass_TEXCOORD0 - viewPos;
        float _869 = sqrt(dot(_862, _862) * dot(sunDirection.xz, sunDirection.xz));
        float _878;
        if (_869 > 9.9999997473787516355514526367188e-05)
        {
            _878 = clamp(dot(_862.xz, sunDirection.xz) / _869, 0.0, 1.0);
        }
        else
        {
            _878 = 0.0;
        }
        float _904 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _907 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _908 = _907 - _904;
        float _922;
        if (abs(_908) > 0.001000000047497451305389404296875)
        {
            _922 = (exp(-_904) - exp(-_907)) / _908;
        }
        else
        {
            _922 = exp(-_904);
        }
        _927 = mix(mix(fogColor, fogSunColor, vec3(_878)) + (fogGlow * pow(clamp(dot(normalize(_862), sunDirection), 0.0, 1.0), 12.0)), _852, vec3(exp(((-fogThickness) * length(_862)) * _922)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_927, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
