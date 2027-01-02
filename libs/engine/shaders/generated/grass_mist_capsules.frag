// Made from grass_mist_capsules.frag.hlsl by tools/build_shaders.py; edit that file instead. c136a7dbff332c68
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
uniform sampler2D mistMap;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _178;
    if (surfaceGlow.w <= 0.0)
    {
        _178 = mix(vec3(1.0), colDiffuse.xyz * texture(texture0, pass_TEXCOORD1).xyz, vec3(pass_TEXCOORD2.w));
    }
    else
    {
        _178 = colDiffuse.xyz;
    }
    vec3 _181 = _178 * clamp(pass_TEXCOORD2.xyz, vec3(0.0), vec3(1.0));
    vec3 _186 = _181 * ((_181 * ((_181 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _187 = normalize(pass_TEXCOORD3);
    vec3 _188 = _187 * _187;
    float _194 = _188.x;
    float _201 = _188.y;
    float _209 = _188.z;
    vec3 _217 = -_187;
    float _243;
    _243 = 0.0;
    float _244;
    int _246 = 0;
    for (;;)
    {
        bool _256;
        if (_246 < 16)
        {
            _256 = _246 < capsuleCount;
        }
        else
        {
            _256 = false;
        }
        if (_256)
        {
            vec3 _261 = capsuleBodies[_246].xyz - pass_TEXCOORD0;
            if (dot(_261, _261) > (capsuleBodies[_246].w * capsuleBodies[_246].w))
            {
                _244 = _243;
                int _247 = _246 + 1;
                _243 = _244;
                _246 = _247;
                continue;
            }
            int _271 = int(capsuleParts[_246].x);
            int _274 = int(capsuleParts[_246].y);
            float _276;
            _276 = _243;
            float _277;
            int _279 = _271;
            for (;;)
            {
                bool _288;
                if (_279 < (_271 + _274))
                {
                    _288 = _279 < 96;
                }
                else
                {
                    _288 = false;
                }
                if (_288)
                {
                    vec3 _298 = ((capsuleFrom[_279].xyz + capsuleTo[_279].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_298, _298) < (capsuleTo[_279].w * capsuleTo[_279].w))
                    {
                        vec3 _307 = capsuleFrom[_279].xyz - pass_TEXCOORD0;
                        vec3 _308 = capsuleTo[_279].xyz - pass_TEXCOORD0;
                        vec3 _309 = _308 - _307;
                        float _311 = max(dot(_309, _309), 9.9999999392252902907785028219223e-09);
                        float _314 = (-dot(_307, _309)) / _311;
                        vec3 _317 = _307 + (_309 * clamp(_314, 0.0, 1.0));
                        float _319 = max(length(_317), capsuleFrom[_279].w);
                        float _324 = inversesqrt(_311);
                        vec3 _325 = _309 * _324;
                        float _327 = max(length(_307), capsuleFrom[_279].w);
                        float _329 = max(length(_308), capsuleFrom[_279].w);
                        float _355 = capsuleTo[_279].w - ((0.5 * _311) * _324);
                        _277 = _276 + ((clamp((((dot(_187, _307) / _327) + (dot(_187, _308) / _329)) + ((2.0 * dot(_187, _317)) / _319)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _319) * _319) / max(_355 * _355, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_279].w * capsuleFrom[_279].w) / (_319 * _319)) + (((0.6366198062896728515625 * capsuleFrom[_279].w) / max(length(_307 + (_309 * _314)), capsuleFrom[_279].w)) * abs((dot(_308, _325) / _329) - (dot(_307, _325) / _327)))));
                    }
                    else
                    {
                        _277 = _276;
                    }
                    _276 = _277;
                    _279++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _244 = _276;
            int _247 = _246 + 1;
            _243 = _244;
            _246 = _247;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _369 = (_186 * (((((ambientCube[int(_187.x < 0.0)] * _194) + (ambientCube[(_187.y < 0.0) ? 3 : 2] * _201)) + (ambientCube[(_187.z < 0.0) ? 5 : 4] * _209)).xyz * (1.0 + surfaceMoreSky)) + ((((ambientCube[int(_217.x < 0.0)] * _194) + (ambientCube[(_217.y < 0.0) ? 3 : 2] * _201)) + (ambientCube[(_217.z < 0.0) ? 5 : 4] * _209)).xyz * surfaceGlow.w))) * exp(-_243);
    vec3 _724;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _386;
        bool _389;
        vec3 _378 = normalize(sunDirection);
        float _505;
        do
        {
            _386 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            _389 = shadowsEnabled != 0;
            bool _395;
            if (_389)
            {
                _395 = shadowCount == 0;
            }
            else
            {
                _395 = true;
            }
            bool _401;
            if (!_395)
            {
                _401 = _386.z > 1.0;
            }
            else
            {
                _401 = true;
            }
            if (_401)
            {
                _505 = 0.0;
                break;
            }
            float _407 = 1.0 - (32.0 * shadowTexel);
            vec2 _411 = _386.xy - vec2(0.5);
            vec2 _416 = abs((_411 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _420 = max(_416.x, _416.y) * 2.0;
            bool _427;
            if (_420 >= _407)
            {
                _427 = shadowCount > 1;
            }
            else
            {
                _427 = false;
            }
            int _428 = int(_427);
            bool _429 = false;
            bool _430 = true;
            float _446;
            if (!_427)
            {
                _446 = _420;
            }
            else
            {
                vec2 _441 = abs((_411 * shadowAreas[1].x) + shadowAreas[1].yz);
                _446 = max(_441.x, _441.y) * 2.0;
            }
            if (_446 >= _407)
            {
                _505 = 0.0;
                break;
            }
            float _452 = _378.y;
            float _472 = _386.z - ((shadowTexelDepth / shadowAreas[_428].x) * (2.0 + (2.5 * min(sqrt(max(1.0 - (_452 * _452), 0.0)) / max(_452, 0.001000000047497451305389404296875), 40.0))));
            int _478 = 0;
            int _479 = 0;
            float _490 = 1.0 - textureLod(shadowMap, vec3((vec2(float(_428 - 2 * (_428 / 2)), 0.0) + vec3(((_411 * shadowAreas[_428].x) + vec2(0.5)) + shadowAreas[_428].yz, _472).xy) * shadowSpace, _472), 0.0);
            int _491 = 2;
            int _492 = 1;
            float _504;
            if ((_427 ? 2 : 1) < shadowCount)
            {
                _504 = _490;
            }
            else
            {
                _504 = _490 * clamp((_407 - _446) * 8.3333339691162109375, 0.0, 1.0);
            }
            _505 = _504;
            break;
        } while(false);
        float _506 = 1.0 - _505;
        bool _512;
        if (_389)
        {
            _512 = shadowCount == 0;
        }
        else
        {
            _512 = true;
        }
        bool _518;
        if (!_512)
        {
            _518 = _386.z > 1.0;
        }
        else
        {
            _518 = true;
        }
        bool _543;
        if (!_518)
        {
            int _524 = shadowCount - 1;
            vec2 _533 = abs(((_386.xy - vec2(0.5)) * shadowAreas[_524].x) + shadowAreas[_524].yz);
            _543 = (max(_533.x, _533.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _543 = true;
        }
        float _667;
        if (_543)
        {
            float _549 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _551;
            _551 = 1.0;
            float _552;
            int _554 = 0;
            for (;;)
            {
                bool _564;
                if (_554 < 16)
                {
                    _564 = _554 < capsuleCount;
                }
                else
                {
                    _564 = false;
                }
                if (_564)
                {
                    vec3 _569 = capsuleBodies[_554].xyz - pass_TEXCOORD0;
                    vec3 _573 = _569 - (_378 * clamp(dot(_569, _378), 0.0, 10000.0));
                    if (dot(_573, _573) > (capsuleParts[_554].z * capsuleParts[_554].z))
                    {
                        _552 = _551;
                        int _555 = _554 + 1;
                        _551 = _552;
                        _554 = _555;
                        continue;
                    }
                    int _583 = int(capsuleParts[_554].x);
                    int _586 = int(capsuleParts[_554].y);
                    float _588;
                    _588 = _551;
                    float _589;
                    int _591 = _583;
                    for (;;)
                    {
                        bool _600;
                        if (_591 < (_583 + _586))
                        {
                            _600 = _591 < 96;
                        }
                        else
                        {
                            _600 = false;
                        }
                        if (_600)
                        {
                            float _665;
                            do
                            {
                                vec3 _608 = capsuleFrom[_591].xyz - pass_TEXCOORD0;
                                vec3 _612 = capsuleTo[_591].xyz - capsuleFrom[_591].xyz;
                                float _614 = max(dot(_612, _612), 9.9999999392252902907785028219223e-09);
                                float _615 = dot(_378, _612);
                                float _617 = dot(_612, _608);
                                float _619 = _614 - (_615 * _615);
                                vec3 _624 = _608 + (_612 * clamp((-_617) / _614, 0.0, 1.0));
                                if (dot(_624, _624) < ((2.25 * capsuleFrom[_591].w) * capsuleFrom[_591].w))
                                {
                                    _665 = 1.0;
                                    break;
                                }
                                float _640;
                                if (_619 > 9.9999999392252902907785028219223e-09)
                                {
                                    _640 = clamp(((dot(_378, _608) * _614) - (_615 * _617)) / _619, 0.0, 10000.0);
                                }
                                else
                                {
                                    _640 = 0.0;
                                }
                                vec3 _646 = _608 + (_612 * clamp(((_615 * _640) - _617) / _614, 0.0, 1.0));
                                float _648 = clamp(dot(_378, _646), 0.0, 10000.0);
                                float _649 = max(_648, capsuleFrom[_591].w);
                                float _653 = length(_646 - (_378 * _648)) / _649;
                                float _654 = capsuleFrom[_591].w / _649;
                                _665 = 1.0 - clamp((min(_653 + _654, _549) - max(_653 - _654, -_549)) / (2.0 * _549), 0.0, 1.0);
                                break;
                            } while(false);
                            _589 = _588 * _665;
                            _588 = _589;
                            _591++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _552 = _588;
                    int _555 = _554 + 1;
                    _551 = _552;
                    _554 = _555;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _667 = _506 * _551;
        }
        else
        {
            _667 = _506;
        }
        float _712;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _712 = 1.0;
                break;
            }
            vec2 _689 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _691 = abs(_689 - vec2(0.5));
            _712 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _689, 0.0).x, clamp((0.5 - max(_691.x, _691.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _714 = dot(_187, _378);
        _724 = _369 + ((_186 * sunColor) * ((_667 * _712) * (clamp(_714, 0.0, 1.0) + (surfaceGlow.w * clamp(-_714, 0.0, 1.0)))));
    }
    else
    {
        _724 = _369;
    }
    vec3 _726;
    _726 = _724;
    vec3 _727;
    int _729 = 0;
    for (;;)
    {
        bool _739;
        if (_729 < 32)
        {
            _739 = _729 < lightCount;
        }
        else
        {
            _739 = false;
        }
        if (_739)
        {
            vec3 _744 = lightPlace[_729].xyz - pass_TEXCOORD0;
            float _745 = dot(_744, _744);
            float _748 = lightPlace[_729].w * lightPlace[_729].w;
            if (_745 < _748)
            {
                int _760 = int(lightColor[_729].w) & 3;
                vec3 _773;
                if (_760 >= 2)
                {
                    _773 = _744 + (lightSide[_729].xyz * clamp((-dot(_744, lightSide[_729].xyz)) / max(dot(lightSide[_729].xyz, lightSide[_729].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _773 = _744;
                }
                float _774 = dot(_773, _773);
                vec3 _777 = _773 * inversesqrt(max(_774, 9.9999999747524270787835121154785e-07));
                float _778 = _745 / _748;
                float _781 = clamp(1.0 - (_778 * _778), 0.0, 1.0);
                float _787 = (_781 * _781) / max(_774, max(lightAim[_729].w * lightAim[_729].w, 0.00999999977648258209228515625));
                float _811;
                if (_760 == 1)
                {
                    float _799 = clamp((dot(-_777, lightAim[_729].xyz) - lightSide[_729].x) * lightSide[_729].y, 0.0, 1.0);
                    _811 = _787 * (_799 * _799);
                }
                else
                {
                    float _810;
                    if (_760 == 2)
                    {
                        _810 = _787 * clamp(-dot(_777, lightAim[_729].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _810 = _787;
                    }
                    _811 = _810;
                }
                float _815 = dot(_187, _777);
                _727 = _726 + ((_186 * min(lightColor[_729].xyz * _811, vec3(1000.0))) * (clamp(_815, 0.0, 1.0) + (surfaceGlow.w * clamp(-_815, 0.0, 1.0))));
            }
            else
            {
                _727 = _726;
            }
            _726 = _727;
            _729++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _826 = _726 * exposure;
    vec3 _864;
    if (isUnbounded != 0)
    {
        _864 = _826;
    }
    else
    {
        vec3 _863;
        do
        {
            float _839 = max(_826.x, max(_826.y, _826.z));
            if (_839 < 0.7599999904632568359375)
            {
                _863 = _826;
                break;
            }
            float _845 = 1.0 - (0.0576000027358531951904296875 / (_839 + (-0.519999980926513671875)));
            _863 = mix(mix(vec3(_845), (_826 * _845) / vec3(_839), vec3(1.0 / ((0.1500000059604644775390625 * (_839 - _845)) + 1.0))), mix(_826, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_826, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _826)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _864 = _863;
    }
    bool _872;
    vec3 _889;
    do
    {
        _872 = mistAhead.w <= 0.0;
        if (_872)
        {
            _889 = viewPos;
            break;
        }
        vec3 _877 = pass_TEXCOORD0 - mistEye;
        _889 = mistEye + (_877 * min(1.0 / max(dot(_877, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _962;
    do
    {
        if (fogThickness <= 0.0)
        {
            _962 = _864;
            break;
        }
        vec3 _897 = pass_TEXCOORD0 - _889;
        float _904 = sqrt(dot(_897, _897) * dot(sunDirection.xz, sunDirection.xz));
        float _913;
        if (_904 > 9.9999997473787516355514526367188e-05)
        {
            _913 = clamp(dot(_897.xz, sunDirection.xz) / _904, 0.0, 1.0);
        }
        else
        {
            _913 = 0.0;
        }
        float _939 = max((_889.y - fogFloor) * fogThinning, -4.0);
        float _942 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _943 = _942 - _939;
        float _957;
        if (abs(_943) > 0.001000000047497451305389404296875)
        {
            _957 = (exp(-_939) - exp(-_942)) / _943;
        }
        else
        {
            _957 = exp(-_939);
        }
        _962 = mix(mix(fogColor, fogSunColor, vec3(_913)) + (fogGlow * pow(clamp(dot(normalize(_897), sunDirection), 0.0, 1.0), 12.0)), _864, vec3(exp(((-fogThickness) * length(_897)) * _957)));
        break;
    } while(false);
    vec3 _1095;
    do
    {
        if (_872)
        {
            _1095 = _962;
            break;
        }
        vec3 _969 = pass_TEXCOORD0 - mistEye;
        float _972 = dot(_969, mistAhead.xyz);
        vec2 _986 = vec2(0.5) + ((vec2(dot(_969, mistAcross.xyz), dot(_969, mistUpward.xyz)) * 0.5) / vec2(max(_972, 9.9999997473787516355514526367188e-05)));
        float _994 = sqrt(clamp(_972 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _997 = floor(_994 + (-0.5));
        float _998 = (_994 - 1.0) - _997;
        float _999 = _997 - 1.0;
        vec4 _1024;
        do
        {
            if (_999 < 0.0)
            {
                _1024 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1014 = mistTile.xy * 0.5;
            _1024 = textureLod(mistMap, (vec2(_999 - mistTile.z * trunc(_999 / mistTile.z), floor(_999 / mistTile.z)) + clamp(_986, _1014, vec2(1.0) - _1014)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1025 = 0.5 - _998;
        float _1031 = min(_997 + 1.0, mistUpward.w - 1.0);
        vec4 _1056;
        do
        {
            if (_1031 < 0.0)
            {
                _1056 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1046 = mistTile.xy * 0.5;
            _1056 = textureLod(mistMap, (vec2(_1031 - mistTile.z * trunc(_1031 / mistTile.z), floor(_1031 / mistTile.z)) + clamp(_986, _1046, vec2(1.0) - _1046)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1057 = 0.5 + _998;
        vec4 _1085;
        do
        {
            if (_997 < 0.0)
            {
                _1085 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1075 = mistTile.xy * 0.5;
            _1085 = textureLod(mistMap, (vec2(_997 - mistTile.z * trunc(_997 / mistTile.z), floor(_997 / mistTile.z)) + clamp(_986, _1075, vec2(1.0) - _1075)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1090 = ((_1024 * ((0.5 * _1025) * _1025)) + (_1085 * (0.75 - (_998 * _998)))) + (_1056 * ((0.5 * _1057) * _1057));
        _1095 = (_962 * _1090.w) + _1090.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1095, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
