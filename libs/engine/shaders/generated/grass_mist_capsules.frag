// Made from grass_mist_capsules.frag.hlsl by tools/build_shaders.py; edit that file instead. 1a67c855d599ad00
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
uniform sampler2D mistMap;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _177;
    if (surfaceGlow.w <= 0.0)
    {
        _177 = mix(vec3(1.0), colDiffuse.xyz * texture(texture0, pass_TEXCOORD1).xyz, vec3(pass_TEXCOORD2.w));
    }
    else
    {
        _177 = colDiffuse.xyz;
    }
    vec3 _180 = _177 * clamp(pass_TEXCOORD2.xyz, vec3(0.0), vec3(1.0));
    vec3 _186 = normalize(pass_TEXCOORD3);
    vec3 _187 = _186 * _186;
    float _193 = _187.x;
    float _200 = _187.y;
    float _208 = _187.z;
    vec3 _216 = -_186;
    float _241;
    _241 = 0.0;
    float _242;
    int _244 = 0;
    for (;;)
    {
        bool _254;
        if (_244 < 16)
        {
            _254 = _244 < capsuleCount;
        }
        else
        {
            _254 = false;
        }
        if (_254)
        {
            vec3 _259 = capsuleBodies[_244].xyz - pass_TEXCOORD0;
            if (dot(_259, _259) > (capsuleBodies[_244].w * capsuleBodies[_244].w))
            {
                _242 = _241;
                int _245 = _244 + 1;
                _241 = _242;
                _244 = _245;
                continue;
            }
            int _269 = int(capsuleParts[_244].x);
            int _272 = int(capsuleParts[_244].y);
            float _274;
            _274 = _241;
            float _275;
            int _277 = _269;
            for (;;)
            {
                bool _286;
                if (_277 < (_269 + _272))
                {
                    _286 = _277 < 96;
                }
                else
                {
                    _286 = false;
                }
                if (_286)
                {
                    vec3 _296 = ((capsuleFrom[_277].xyz + capsuleTo[_277].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_296, _296) < (capsuleTo[_277].w * capsuleTo[_277].w))
                    {
                        vec3 _305 = capsuleFrom[_277].xyz - pass_TEXCOORD0;
                        vec3 _306 = capsuleTo[_277].xyz - pass_TEXCOORD0;
                        vec3 _307 = _306 - _305;
                        float _309 = max(dot(_307, _307), 9.9999999392252902907785028219223e-09);
                        float _312 = (-dot(_305, _307)) / _309;
                        vec3 _315 = _305 + (_307 * clamp(_312, 0.0, 1.0));
                        float _317 = max(length(_315), capsuleFrom[_277].w);
                        float _322 = inversesqrt(_309);
                        vec3 _323 = _307 * _322;
                        float _325 = max(length(_305), capsuleFrom[_277].w);
                        float _327 = max(length(_306), capsuleFrom[_277].w);
                        float _353 = capsuleTo[_277].w - ((0.5 * _309) * _322);
                        _275 = _274 + ((clamp((((dot(_186, _305) / _325) + (dot(_186, _306) / _327)) + ((2.0 * dot(_186, _315)) / _317)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _317) * _317) / max(_353 * _353, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_277].w * capsuleFrom[_277].w) / (_317 * _317)) + (((0.6366198062896728515625 * capsuleFrom[_277].w) / max(length(_305 + (_307 * _312)), capsuleFrom[_277].w)) * abs((dot(_306, _323) / _327) - (dot(_305, _323) / _325)))));
                    }
                    else
                    {
                        _275 = _274;
                    }
                    _274 = _275;
                    _277++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _242 = _274;
            int _245 = _244 + 1;
            _241 = _242;
            _244 = _245;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _367 = (((((ambientCube[int(_186.x < 0.0)] * _193) + (ambientCube[(_186.y < 0.0) ? 3 : 2] * _200)) + (ambientCube[(_186.z < 0.0) ? 5 : 4] * _208)).xyz * (1.0 + surfaceMoreSky)) + ((((ambientCube[int(_216.x < 0.0)] * _193) + (ambientCube[(_216.y < 0.0) ? 3 : 2] * _200)) + (ambientCube[(_216.z < 0.0) ? 5 : 4] * _208)).xyz * surfaceGlow.w)) * exp(-_241);
    vec3 _721;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _384;
        bool _387;
        vec3 _376 = normalize(sunDirection);
        float _503;
        do
        {
            _384 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            _387 = shadowsEnabled != 0;
            bool _393;
            if (_387)
            {
                _393 = shadowCount == 0;
            }
            else
            {
                _393 = true;
            }
            bool _399;
            if (!_393)
            {
                _399 = _384.z > 1.0;
            }
            else
            {
                _399 = true;
            }
            if (_399)
            {
                _503 = 0.0;
                break;
            }
            float _405 = 1.0 - (32.0 * shadowTexel);
            vec2 _409 = _384.xy - vec2(0.5);
            vec2 _414 = abs((_409 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _418 = max(_414.x, _414.y) * 2.0;
            bool _425;
            if (_418 >= _405)
            {
                _425 = shadowCount > 1;
            }
            else
            {
                _425 = false;
            }
            int _426 = int(_425);
            bool _427 = false;
            bool _428 = true;
            float _444;
            if (!_425)
            {
                _444 = _418;
            }
            else
            {
                vec2 _439 = abs((_409 * shadowAreas[1].x) + shadowAreas[1].yz);
                _444 = max(_439.x, _439.y) * 2.0;
            }
            if (_444 >= _405)
            {
                _503 = 0.0;
                break;
            }
            float _450 = _376.y;
            float _470 = _384.z - ((shadowTexelDepth / shadowAreas[_426].x) * (2.0 + (2.5 * min(sqrt(max(1.0 - (_450 * _450), 0.0)) / max(_450, 0.001000000047497451305389404296875), 40.0))));
            int _476 = 0;
            int _477 = 0;
            float _488 = 1.0 - textureLod(shadowMap, vec3((vec2(float(_426 - 2 * (_426 / 2)), 0.0) + vec3(((_409 * shadowAreas[_426].x) + vec2(0.5)) + shadowAreas[_426].yz, _470).xy) * shadowSpace, _470), 0.0);
            int _489 = 2;
            int _490 = 1;
            float _502;
            if ((_425 ? 2 : 1) < shadowCount)
            {
                _502 = _488;
            }
            else
            {
                _502 = _488 * clamp((_405 - _444) * 8.3333339691162109375, 0.0, 1.0);
            }
            _503 = _502;
            break;
        } while(false);
        float _504 = 1.0 - _503;
        bool _510;
        if (_387)
        {
            _510 = shadowCount == 0;
        }
        else
        {
            _510 = true;
        }
        bool _516;
        if (!_510)
        {
            _516 = _384.z > 1.0;
        }
        else
        {
            _516 = true;
        }
        bool _541;
        if (!_516)
        {
            int _522 = shadowCount - 1;
            vec2 _531 = abs(((_384.xy - vec2(0.5)) * shadowAreas[_522].x) + shadowAreas[_522].yz);
            _541 = (max(_531.x, _531.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _541 = true;
        }
        float _665;
        if (_541)
        {
            float _547 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _549;
            _549 = 1.0;
            float _550;
            int _552 = 0;
            for (;;)
            {
                bool _562;
                if (_552 < 16)
                {
                    _562 = _552 < capsuleCount;
                }
                else
                {
                    _562 = false;
                }
                if (_562)
                {
                    vec3 _567 = capsuleBodies[_552].xyz - pass_TEXCOORD0;
                    vec3 _571 = _567 - (_376 * clamp(dot(_567, _376), 0.0, 10000.0));
                    if (dot(_571, _571) > (capsuleParts[_552].z * capsuleParts[_552].z))
                    {
                        _550 = _549;
                        int _553 = _552 + 1;
                        _549 = _550;
                        _552 = _553;
                        continue;
                    }
                    int _581 = int(capsuleParts[_552].x);
                    int _584 = int(capsuleParts[_552].y);
                    float _586;
                    _586 = _549;
                    float _587;
                    int _589 = _581;
                    for (;;)
                    {
                        bool _598;
                        if (_589 < (_581 + _584))
                        {
                            _598 = _589 < 96;
                        }
                        else
                        {
                            _598 = false;
                        }
                        if (_598)
                        {
                            float _663;
                            do
                            {
                                vec3 _606 = capsuleFrom[_589].xyz - pass_TEXCOORD0;
                                vec3 _610 = capsuleTo[_589].xyz - capsuleFrom[_589].xyz;
                                float _612 = max(dot(_610, _610), 9.9999999392252902907785028219223e-09);
                                float _613 = dot(_376, _610);
                                float _615 = dot(_610, _606);
                                float _617 = _612 - (_613 * _613);
                                vec3 _622 = _606 + (_610 * clamp((-_615) / _612, 0.0, 1.0));
                                if (dot(_622, _622) < ((2.25 * capsuleFrom[_589].w) * capsuleFrom[_589].w))
                                {
                                    _663 = 1.0;
                                    break;
                                }
                                float _638;
                                if (_617 > 9.9999999392252902907785028219223e-09)
                                {
                                    _638 = clamp(((dot(_376, _606) * _612) - (_613 * _615)) / _617, 0.0, 10000.0);
                                }
                                else
                                {
                                    _638 = 0.0;
                                }
                                vec3 _644 = _606 + (_610 * clamp(((_613 * _638) - _615) / _612, 0.0, 1.0));
                                float _646 = clamp(dot(_376, _644), 0.0, 10000.0);
                                float _647 = max(_646, capsuleFrom[_589].w);
                                float _651 = length(_644 - (_376 * _646)) / _647;
                                float _652 = capsuleFrom[_589].w / _647;
                                _663 = 1.0 - clamp((min(_651 + _652, _547) - max(_651 - _652, -_547)) / (2.0 * _547), 0.0, 1.0);
                                break;
                            } while(false);
                            _587 = _586 * _663;
                            _586 = _587;
                            _589++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _550 = _586;
                    int _553 = _552 + 1;
                    _549 = _550;
                    _552 = _553;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _665 = _504 * _549;
        }
        else
        {
            _665 = _504;
        }
        float _666 = dot(_186, _376);
        float _711;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _711 = 1.0;
                break;
            }
            vec2 _688 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _690 = abs(_688 - vec2(0.5));
            _711 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _688, 0.0).x, clamp((0.5 - max(_690.x, _690.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _721 = _367 + (sunColor * ((_665 * _711) * (clamp(_666, 0.0, 1.0) + (surfaceGlow.w * clamp(-_666, 0.0, 1.0)))));
    }
    else
    {
        _721 = _367;
    }
    vec3 _723;
    _723 = _721;
    vec3 _724;
    int _726 = 0;
    for (;;)
    {
        bool _736;
        if (_726 < 32)
        {
            _736 = _726 < lightCount;
        }
        else
        {
            _736 = false;
        }
        if (_736)
        {
            vec3 _741 = lightPlace[_726].xyz - pass_TEXCOORD0;
            float _742 = dot(_741, _741);
            float _745 = lightPlace[_726].w * lightPlace[_726].w;
            if (_742 < _745)
            {
                int _757 = int(lightColor[_726].w) & 3;
                vec3 _770;
                if (_757 >= 2)
                {
                    _770 = _741 + (lightSide[_726].xyz * clamp((-dot(_741, lightSide[_726].xyz)) / max(dot(lightSide[_726].xyz, lightSide[_726].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _770 = _741;
                }
                float _771 = dot(_770, _770);
                vec3 _774 = _770 * inversesqrt(max(_771, 9.9999999747524270787835121154785e-07));
                float _775 = _742 / _745;
                float _778 = clamp(1.0 - (_775 * _775), 0.0, 1.0);
                float _784 = (_778 * _778) / max(_771, max(lightAim[_726].w * lightAim[_726].w, 0.00999999977648258209228515625));
                float _808;
                if (_757 == 1)
                {
                    float _796 = clamp((dot(-_774, lightAim[_726].xyz) - lightSide[_726].x) * lightSide[_726].y, 0.0, 1.0);
                    _808 = _784 * (_796 * _796);
                }
                else
                {
                    float _807;
                    if (_757 == 2)
                    {
                        _807 = _784 * clamp(-dot(_774, lightAim[_726].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _807 = _784;
                    }
                    _808 = _807;
                }
                float _812 = dot(_186, _774);
                _724 = _723 + (min(lightColor[_726].xyz * _808, vec3(1000.0)) * (clamp(_812, 0.0, 1.0) + (surfaceGlow.w * clamp(-_812, 0.0, 1.0))));
            }
            else
            {
                _724 = _723;
            }
            _723 = _724;
            _726++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _823 = _723 * ((_180 * ((_180 * ((_180 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * exposure);
    vec3 _861;
    if (isUnbounded != 0)
    {
        _861 = _823;
    }
    else
    {
        vec3 _860;
        do
        {
            float _836 = max(_823.x, max(_823.y, _823.z));
            if (_836 < 0.7599999904632568359375)
            {
                _860 = _823;
                break;
            }
            float _842 = 1.0 - (0.0576000027358531951904296875 / (_836 + (-0.519999980926513671875)));
            _860 = mix(mix(vec3(_842), (_823 * _842) / vec3(_836), vec3(1.0 / ((0.1500000059604644775390625 * (_836 - _842)) + 1.0))), mix(_823, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_823, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _823)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _861 = _860;
    }
    bool _869;
    vec3 _886;
    do
    {
        _869 = mistAhead.w <= 0.0;
        if (_869)
        {
            _886 = viewPos;
            break;
        }
        vec3 _874 = pass_TEXCOORD0 - mistEye;
        _886 = mistEye + (_874 * min(1.0 / max(dot(_874, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _959;
    do
    {
        if (fogThickness <= 0.0)
        {
            _959 = _861;
            break;
        }
        vec3 _894 = pass_TEXCOORD0 - _886;
        float _901 = sqrt(dot(_894, _894) * dot(sunDirection.xz, sunDirection.xz));
        float _910;
        if (_901 > 9.9999997473787516355514526367188e-05)
        {
            _910 = clamp(dot(_894.xz, sunDirection.xz) / _901, 0.0, 1.0);
        }
        else
        {
            _910 = 0.0;
        }
        float _936 = max((_886.y - fogFloor) * fogThinning, -4.0);
        float _939 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _940 = _939 - _936;
        float _954;
        if (abs(_940) > 0.001000000047497451305389404296875)
        {
            _954 = (exp(-_936) - exp(-_939)) / _940;
        }
        else
        {
            _954 = exp(-_936);
        }
        _959 = mix(mix(fogColor, fogSunColor, vec3(_910)) + (fogGlow * pow(clamp(dot(normalize(_894), sunDirection), 0.0, 1.0), 12.0)), _861, vec3(exp(((-fogThickness) * length(_894)) * _954)));
        break;
    } while(false);
    vec3 _1092;
    do
    {
        if (_869)
        {
            _1092 = _959;
            break;
        }
        vec3 _966 = pass_TEXCOORD0 - mistEye;
        float _969 = dot(_966, mistAhead.xyz);
        vec2 _983 = vec2(0.5) + ((vec2(dot(_966, mistAcross.xyz), dot(_966, mistUpward.xyz)) * 0.5) / vec2(max(_969, 9.9999997473787516355514526367188e-05)));
        float _991 = sqrt(clamp(_969 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _994 = floor(_991 + (-0.5));
        float _995 = (_991 - 1.0) - _994;
        float _996 = _994 - 1.0;
        vec4 _1021;
        do
        {
            if (_996 < 0.0)
            {
                _1021 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1011 = mistTile.xy * 0.5;
            _1021 = textureLod(mistMap, (vec2(_996 - mistTile.z * trunc(_996 / mistTile.z), floor(_996 / mistTile.z)) + clamp(_983, _1011, vec2(1.0) - _1011)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1022 = 0.5 - _995;
        float _1028 = min(_994 + 1.0, mistUpward.w - 1.0);
        vec4 _1053;
        do
        {
            if (_1028 < 0.0)
            {
                _1053 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1043 = mistTile.xy * 0.5;
            _1053 = textureLod(mistMap, (vec2(_1028 - mistTile.z * trunc(_1028 / mistTile.z), floor(_1028 / mistTile.z)) + clamp(_983, _1043, vec2(1.0) - _1043)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1054 = 0.5 + _995;
        vec4 _1082;
        do
        {
            if (_994 < 0.0)
            {
                _1082 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1072 = mistTile.xy * 0.5;
            _1082 = textureLod(mistMap, (vec2(_994 - mistTile.z * trunc(_994 / mistTile.z), floor(_994 / mistTile.z)) + clamp(_983, _1072, vec2(1.0) - _1072)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1087 = ((_1021 * ((0.5 * _1022) * _1022)) + (_1082 * (0.75 - (_995 * _995)))) + (_1053 * ((0.5 * _1054) * _1054));
        _1092 = (_959 * _1087.w) + _1087.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1092, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
