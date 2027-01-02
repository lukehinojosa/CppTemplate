// Made from grass_capsules.frag.hlsl by tools/build_shaders.py; edit that file instead. e417531cdf267a30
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
    vec3 _167;
    if (surfaceGlow.w <= 0.0)
    {
        _167 = mix(vec3(1.0), colDiffuse.xyz * texture(texture0, pass_TEXCOORD1).xyz, vec3(pass_TEXCOORD2.w));
    }
    else
    {
        _167 = colDiffuse.xyz;
    }
    vec3 _170 = _167 * clamp(pass_TEXCOORD2.xyz, vec3(0.0), vec3(1.0));
    vec3 _175 = _170 * ((_170 * ((_170 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _176 = normalize(pass_TEXCOORD3);
    vec3 _177 = _176 * _176;
    float _183 = _177.x;
    float _190 = _177.y;
    float _198 = _177.z;
    vec3 _206 = -_176;
    float _232;
    _232 = 0.0;
    float _233;
    int _235 = 0;
    for (;;)
    {
        bool _245;
        if (_235 < 16)
        {
            _245 = _235 < capsuleCount;
        }
        else
        {
            _245 = false;
        }
        if (_245)
        {
            vec3 _250 = capsuleBodies[_235].xyz - pass_TEXCOORD0;
            if (dot(_250, _250) > (capsuleBodies[_235].w * capsuleBodies[_235].w))
            {
                _233 = _232;
                int _236 = _235 + 1;
                _232 = _233;
                _235 = _236;
                continue;
            }
            int _260 = int(capsuleParts[_235].x);
            int _263 = int(capsuleParts[_235].y);
            float _265;
            _265 = _232;
            float _266;
            int _268 = _260;
            for (;;)
            {
                bool _277;
                if (_268 < (_260 + _263))
                {
                    _277 = _268 < 96;
                }
                else
                {
                    _277 = false;
                }
                if (_277)
                {
                    vec3 _287 = ((capsuleFrom[_268].xyz + capsuleTo[_268].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_287, _287) < (capsuleTo[_268].w * capsuleTo[_268].w))
                    {
                        vec3 _296 = capsuleFrom[_268].xyz - pass_TEXCOORD0;
                        vec3 _297 = capsuleTo[_268].xyz - pass_TEXCOORD0;
                        vec3 _298 = _297 - _296;
                        float _300 = max(dot(_298, _298), 9.9999999392252902907785028219223e-09);
                        float _303 = (-dot(_296, _298)) / _300;
                        vec3 _306 = _296 + (_298 * clamp(_303, 0.0, 1.0));
                        float _308 = max(length(_306), capsuleFrom[_268].w);
                        float _313 = inversesqrt(_300);
                        vec3 _314 = _298 * _313;
                        float _316 = max(length(_296), capsuleFrom[_268].w);
                        float _318 = max(length(_297), capsuleFrom[_268].w);
                        float _344 = capsuleTo[_268].w - ((0.5 * _300) * _313);
                        _266 = _265 + ((clamp((((dot(_176, _296) / _316) + (dot(_176, _297) / _318)) + ((2.0 * dot(_176, _306)) / _308)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _308) * _308) / max(_344 * _344, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_268].w * capsuleFrom[_268].w) / (_308 * _308)) + (((0.6366198062896728515625 * capsuleFrom[_268].w) / max(length(_296 + (_298 * _303)), capsuleFrom[_268].w)) * abs((dot(_297, _314) / _318) - (dot(_296, _314) / _316)))));
                    }
                    else
                    {
                        _266 = _265;
                    }
                    _265 = _266;
                    _268++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _233 = _265;
            int _236 = _235 + 1;
            _232 = _233;
            _235 = _236;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _358 = (_175 * (((((ambientCube[int(_176.x < 0.0)] * _183) + (ambientCube[(_176.y < 0.0) ? 3 : 2] * _190)) + (ambientCube[(_176.z < 0.0) ? 5 : 4] * _198)).xyz * (1.0 + surfaceMoreSky)) + ((((ambientCube[int(_206.x < 0.0)] * _183) + (ambientCube[(_206.y < 0.0) ? 3 : 2] * _190)) + (ambientCube[(_206.z < 0.0) ? 5 : 4] * _198)).xyz * surfaceGlow.w))) * exp(-_232);
    vec3 _713;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _375;
        bool _378;
        vec3 _367 = normalize(sunDirection);
        float _494;
        do
        {
            _375 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            _378 = shadowsEnabled != 0;
            bool _384;
            if (_378)
            {
                _384 = shadowCount == 0;
            }
            else
            {
                _384 = true;
            }
            bool _390;
            if (!_384)
            {
                _390 = _375.z > 1.0;
            }
            else
            {
                _390 = true;
            }
            if (_390)
            {
                _494 = 0.0;
                break;
            }
            float _396 = 1.0 - (32.0 * shadowTexel);
            vec2 _400 = _375.xy - vec2(0.5);
            vec2 _405 = abs((_400 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _409 = max(_405.x, _405.y) * 2.0;
            bool _416;
            if (_409 >= _396)
            {
                _416 = shadowCount > 1;
            }
            else
            {
                _416 = false;
            }
            int _417 = int(_416);
            bool _418 = false;
            bool _419 = true;
            float _435;
            if (!_416)
            {
                _435 = _409;
            }
            else
            {
                vec2 _430 = abs((_400 * shadowAreas[1].x) + shadowAreas[1].yz);
                _435 = max(_430.x, _430.y) * 2.0;
            }
            if (_435 >= _396)
            {
                _494 = 0.0;
                break;
            }
            float _441 = _367.y;
            float _461 = _375.z - ((shadowTexelDepth / shadowAreas[_417].x) * (2.0 + (2.5 * min(sqrt(max(1.0 - (_441 * _441), 0.0)) / max(_441, 0.001000000047497451305389404296875), 40.0))));
            int _467 = 0;
            int _468 = 0;
            float _479 = 1.0 - textureLod(shadowMap, vec3((vec2(float(_417 - 2 * (_417 / 2)), 0.0) + vec3(((_400 * shadowAreas[_417].x) + vec2(0.5)) + shadowAreas[_417].yz, _461).xy) * shadowSpace, _461), 0.0);
            int _480 = 2;
            int _481 = 1;
            float _493;
            if ((_416 ? 2 : 1) < shadowCount)
            {
                _493 = _479;
            }
            else
            {
                _493 = _479 * clamp((_396 - _435) * 8.3333339691162109375, 0.0, 1.0);
            }
            _494 = _493;
            break;
        } while(false);
        float _495 = 1.0 - _494;
        bool _501;
        if (_378)
        {
            _501 = shadowCount == 0;
        }
        else
        {
            _501 = true;
        }
        bool _507;
        if (!_501)
        {
            _507 = _375.z > 1.0;
        }
        else
        {
            _507 = true;
        }
        bool _532;
        if (!_507)
        {
            int _513 = shadowCount - 1;
            vec2 _522 = abs(((_375.xy - vec2(0.5)) * shadowAreas[_513].x) + shadowAreas[_513].yz);
            _532 = (max(_522.x, _522.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _532 = true;
        }
        float _656;
        if (_532)
        {
            float _538 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _540;
            _540 = 1.0;
            float _541;
            int _543 = 0;
            for (;;)
            {
                bool _553;
                if (_543 < 16)
                {
                    _553 = _543 < capsuleCount;
                }
                else
                {
                    _553 = false;
                }
                if (_553)
                {
                    vec3 _558 = capsuleBodies[_543].xyz - pass_TEXCOORD0;
                    vec3 _562 = _558 - (_367 * clamp(dot(_558, _367), 0.0, 10000.0));
                    if (dot(_562, _562) > (capsuleParts[_543].z * capsuleParts[_543].z))
                    {
                        _541 = _540;
                        int _544 = _543 + 1;
                        _540 = _541;
                        _543 = _544;
                        continue;
                    }
                    int _572 = int(capsuleParts[_543].x);
                    int _575 = int(capsuleParts[_543].y);
                    float _577;
                    _577 = _540;
                    float _578;
                    int _580 = _572;
                    for (;;)
                    {
                        bool _589;
                        if (_580 < (_572 + _575))
                        {
                            _589 = _580 < 96;
                        }
                        else
                        {
                            _589 = false;
                        }
                        if (_589)
                        {
                            float _654;
                            do
                            {
                                vec3 _597 = capsuleFrom[_580].xyz - pass_TEXCOORD0;
                                vec3 _601 = capsuleTo[_580].xyz - capsuleFrom[_580].xyz;
                                float _603 = max(dot(_601, _601), 9.9999999392252902907785028219223e-09);
                                float _604 = dot(_367, _601);
                                float _606 = dot(_601, _597);
                                float _608 = _603 - (_604 * _604);
                                vec3 _613 = _597 + (_601 * clamp((-_606) / _603, 0.0, 1.0));
                                if (dot(_613, _613) < ((2.25 * capsuleFrom[_580].w) * capsuleFrom[_580].w))
                                {
                                    _654 = 1.0;
                                    break;
                                }
                                float _629;
                                if (_608 > 9.9999999392252902907785028219223e-09)
                                {
                                    _629 = clamp(((dot(_367, _597) * _603) - (_604 * _606)) / _608, 0.0, 10000.0);
                                }
                                else
                                {
                                    _629 = 0.0;
                                }
                                vec3 _635 = _597 + (_601 * clamp(((_604 * _629) - _606) / _603, 0.0, 1.0));
                                float _637 = clamp(dot(_367, _635), 0.0, 10000.0);
                                float _638 = max(_637, capsuleFrom[_580].w);
                                float _642 = length(_635 - (_367 * _637)) / _638;
                                float _643 = capsuleFrom[_580].w / _638;
                                _654 = 1.0 - clamp((min(_642 + _643, _538) - max(_642 - _643, -_538)) / (2.0 * _538), 0.0, 1.0);
                                break;
                            } while(false);
                            _578 = _577 * _654;
                            _577 = _578;
                            _580++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _541 = _577;
                    int _544 = _543 + 1;
                    _540 = _541;
                    _543 = _544;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _656 = _495 * _540;
        }
        else
        {
            _656 = _495;
        }
        float _701;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _701 = 1.0;
                break;
            }
            vec2 _678 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _680 = abs(_678 - vec2(0.5));
            _701 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _678, 0.0).x, clamp((0.5 - max(_680.x, _680.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _703 = dot(_176, _367);
        _713 = _358 + ((_175 * sunColor) * ((_656 * _701) * (clamp(_703, 0.0, 1.0) + (surfaceGlow.w * clamp(-_703, 0.0, 1.0)))));
    }
    else
    {
        _713 = _358;
    }
    vec3 _715;
    _715 = _713;
    vec3 _716;
    int _718 = 0;
    for (;;)
    {
        bool _728;
        if (_718 < 32)
        {
            _728 = _718 < lightCount;
        }
        else
        {
            _728 = false;
        }
        if (_728)
        {
            vec3 _733 = lightPlace[_718].xyz - pass_TEXCOORD0;
            float _734 = dot(_733, _733);
            float _737 = lightPlace[_718].w * lightPlace[_718].w;
            if (_734 < _737)
            {
                int _749 = int(lightColor[_718].w) & 3;
                vec3 _762;
                if (_749 >= 2)
                {
                    _762 = _733 + (lightSide[_718].xyz * clamp((-dot(_733, lightSide[_718].xyz)) / max(dot(lightSide[_718].xyz, lightSide[_718].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _762 = _733;
                }
                float _763 = dot(_762, _762);
                vec3 _766 = _762 * inversesqrt(max(_763, 9.9999999747524270787835121154785e-07));
                float _767 = _734 / _737;
                float _770 = clamp(1.0 - (_767 * _767), 0.0, 1.0);
                float _776 = (_770 * _770) / max(_763, max(lightAim[_718].w * lightAim[_718].w, 0.00999999977648258209228515625));
                float _800;
                if (_749 == 1)
                {
                    float _788 = clamp((dot(-_766, lightAim[_718].xyz) - lightSide[_718].x) * lightSide[_718].y, 0.0, 1.0);
                    _800 = _776 * (_788 * _788);
                }
                else
                {
                    float _799;
                    if (_749 == 2)
                    {
                        _799 = _776 * clamp(-dot(_766, lightAim[_718].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _799 = _776;
                    }
                    _800 = _799;
                }
                float _804 = dot(_176, _766);
                _716 = _715 + ((_175 * min(lightColor[_718].xyz * _800, vec3(1000.0))) * (clamp(_804, 0.0, 1.0) + (surfaceGlow.w * clamp(-_804, 0.0, 1.0))));
            }
            else
            {
                _716 = _715;
            }
            _715 = _716;
            _718++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _815 = _715 * exposure;
    vec3 _853;
    if (isUnbounded != 0)
    {
        _853 = _815;
    }
    else
    {
        vec3 _852;
        do
        {
            float _828 = max(_815.x, max(_815.y, _815.z));
            if (_828 < 0.7599999904632568359375)
            {
                _852 = _815;
                break;
            }
            float _834 = 1.0 - (0.0576000027358531951904296875 / (_828 + (-0.519999980926513671875)));
            _852 = mix(mix(vec3(_834), (_815 * _834) / vec3(_828), vec3(1.0 / ((0.1500000059604644775390625 * (_828 - _834)) + 1.0))), mix(_815, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_815, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _815)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _853 = _852;
    }
    vec3 _928;
    do
    {
        if (fogThickness <= 0.0)
        {
            _928 = _853;
            break;
        }
        vec3 _863 = pass_TEXCOORD0 - viewPos;
        float _870 = sqrt(dot(_863, _863) * dot(sunDirection.xz, sunDirection.xz));
        float _879;
        if (_870 > 9.9999997473787516355514526367188e-05)
        {
            _879 = clamp(dot(_863.xz, sunDirection.xz) / _870, 0.0, 1.0);
        }
        else
        {
            _879 = 0.0;
        }
        float _905 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _908 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _909 = _908 - _905;
        float _923;
        if (abs(_909) > 0.001000000047497451305389404296875)
        {
            _923 = (exp(-_905) - exp(-_908)) / _909;
        }
        else
        {
            _923 = exp(-_905);
        }
        _928 = mix(mix(fogColor, fogSunColor, vec3(_879)) + (fogGlow * pow(clamp(dot(normalize(_863), sunDirection), 0.0, 1.0), 12.0)), _853, vec3(exp(((-fogThickness) * length(_863)) * _923)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_928, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
