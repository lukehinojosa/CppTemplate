// Made from grass_mist_capsules.frag.hlsl by tools/build_shaders.py; edit that file instead. 9020853a4d7c2181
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
    vec3 _185 = _180 * ((_180 * ((_180 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _186 = normalize(pass_TEXCOORD3);
    vec3 _187 = _186 * _186;
    float _193 = _187.x;
    float _200 = _187.y;
    float _208 = _187.z;
    vec3 _216 = -_186;
    float _242;
    _242 = 0.0;
    float _243;
    int _245 = 0;
    for (;;)
    {
        bool _255;
        if (_245 < 16)
        {
            _255 = _245 < capsuleCount;
        }
        else
        {
            _255 = false;
        }
        if (_255)
        {
            vec3 _260 = capsuleBodies[_245].xyz - pass_TEXCOORD0;
            if (dot(_260, _260) > (capsuleBodies[_245].w * capsuleBodies[_245].w))
            {
                _243 = _242;
                int _246 = _245 + 1;
                _242 = _243;
                _245 = _246;
                continue;
            }
            int _270 = int(capsuleParts[_245].x);
            int _273 = int(capsuleParts[_245].y);
            float _275;
            _275 = _242;
            float _276;
            int _278 = _270;
            for (;;)
            {
                bool _287;
                if (_278 < (_270 + _273))
                {
                    _287 = _278 < 96;
                }
                else
                {
                    _287 = false;
                }
                if (_287)
                {
                    vec3 _297 = ((capsuleFrom[_278].xyz + capsuleTo[_278].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_297, _297) < (capsuleTo[_278].w * capsuleTo[_278].w))
                    {
                        vec3 _306 = capsuleFrom[_278].xyz - pass_TEXCOORD0;
                        vec3 _307 = capsuleTo[_278].xyz - pass_TEXCOORD0;
                        vec3 _308 = _307 - _306;
                        float _310 = max(dot(_308, _308), 9.9999999392252902907785028219223e-09);
                        float _313 = (-dot(_306, _308)) / _310;
                        vec3 _316 = _306 + (_308 * clamp(_313, 0.0, 1.0));
                        float _318 = max(length(_316), capsuleFrom[_278].w);
                        float _323 = inversesqrt(_310);
                        vec3 _324 = _308 * _323;
                        float _326 = max(length(_306), capsuleFrom[_278].w);
                        float _328 = max(length(_307), capsuleFrom[_278].w);
                        float _354 = capsuleTo[_278].w - ((0.5 * _310) * _323);
                        _276 = _275 + ((clamp((((dot(_186, _306) / _326) + (dot(_186, _307) / _328)) + ((2.0 * dot(_186, _316)) / _318)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _318) * _318) / max(_354 * _354, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_278].w * capsuleFrom[_278].w) / (_318 * _318)) + (((0.6366198062896728515625 * capsuleFrom[_278].w) / max(length(_306 + (_308 * _313)), capsuleFrom[_278].w)) * abs((dot(_307, _324) / _328) - (dot(_306, _324) / _326)))));
                    }
                    else
                    {
                        _276 = _275;
                    }
                    _275 = _276;
                    _278++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _243 = _275;
            int _246 = _245 + 1;
            _242 = _243;
            _245 = _246;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _368 = (_185 * (((((ambientCube[int(_186.x < 0.0)] * _193) + (ambientCube[(_186.y < 0.0) ? 3 : 2] * _200)) + (ambientCube[(_186.z < 0.0) ? 5 : 4] * _208)).xyz * (1.0 + surfaceMoreSky)) + ((((ambientCube[int(_216.x < 0.0)] * _193) + (ambientCube[(_216.y < 0.0) ? 3 : 2] * _200)) + (ambientCube[(_216.z < 0.0) ? 5 : 4] * _208)).xyz * surfaceGlow.w))) * exp(-_242);
    vec3 _723;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _385;
        bool _388;
        vec3 _377 = normalize(sunDirection);
        float _504;
        do
        {
            _385 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            _388 = shadowsEnabled != 0;
            bool _394;
            if (_388)
            {
                _394 = shadowCount == 0;
            }
            else
            {
                _394 = true;
            }
            bool _400;
            if (!_394)
            {
                _400 = _385.z > 1.0;
            }
            else
            {
                _400 = true;
            }
            if (_400)
            {
                _504 = 0.0;
                break;
            }
            float _406 = 1.0 - (32.0 * shadowTexel);
            vec2 _410 = _385.xy - vec2(0.5);
            vec2 _415 = abs((_410 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _419 = max(_415.x, _415.y) * 2.0;
            bool _426;
            if (_419 >= _406)
            {
                _426 = shadowCount > 1;
            }
            else
            {
                _426 = false;
            }
            int _427 = int(_426);
            bool _428 = false;
            bool _429 = true;
            float _445;
            if (!_426)
            {
                _445 = _419;
            }
            else
            {
                vec2 _440 = abs((_410 * shadowAreas[1].x) + shadowAreas[1].yz);
                _445 = max(_440.x, _440.y) * 2.0;
            }
            if (_445 >= _406)
            {
                _504 = 0.0;
                break;
            }
            float _451 = _377.y;
            float _471 = _385.z - ((shadowTexelDepth / shadowAreas[_427].x) * (2.0 + (2.5 * min(sqrt(max(1.0 - (_451 * _451), 0.0)) / max(_451, 0.001000000047497451305389404296875), 40.0))));
            int _477 = 0;
            int _478 = 0;
            float _489 = 1.0 - textureLod(shadowMap, vec3((vec2(float(_427 - 2 * (_427 / 2)), 0.0) + vec3(((_410 * shadowAreas[_427].x) + vec2(0.5)) + shadowAreas[_427].yz, _471).xy) * shadowSpace, _471), 0.0);
            int _490 = 2;
            int _491 = 1;
            float _503;
            if ((_426 ? 2 : 1) < shadowCount)
            {
                _503 = _489;
            }
            else
            {
                _503 = _489 * clamp((_406 - _445) * 8.3333339691162109375, 0.0, 1.0);
            }
            _504 = _503;
            break;
        } while(false);
        float _505 = 1.0 - _504;
        bool _511;
        if (_388)
        {
            _511 = shadowCount == 0;
        }
        else
        {
            _511 = true;
        }
        bool _517;
        if (!_511)
        {
            _517 = _385.z > 1.0;
        }
        else
        {
            _517 = true;
        }
        bool _542;
        if (!_517)
        {
            int _523 = shadowCount - 1;
            vec2 _532 = abs(((_385.xy - vec2(0.5)) * shadowAreas[_523].x) + shadowAreas[_523].yz);
            _542 = (max(_532.x, _532.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _542 = true;
        }
        float _666;
        if (_542)
        {
            float _548 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _550;
            _550 = 1.0;
            float _551;
            int _553 = 0;
            for (;;)
            {
                bool _563;
                if (_553 < 16)
                {
                    _563 = _553 < capsuleCount;
                }
                else
                {
                    _563 = false;
                }
                if (_563)
                {
                    vec3 _568 = capsuleBodies[_553].xyz - pass_TEXCOORD0;
                    vec3 _572 = _568 - (_377 * clamp(dot(_568, _377), 0.0, 10000.0));
                    if (dot(_572, _572) > (capsuleParts[_553].z * capsuleParts[_553].z))
                    {
                        _551 = _550;
                        int _554 = _553 + 1;
                        _550 = _551;
                        _553 = _554;
                        continue;
                    }
                    int _582 = int(capsuleParts[_553].x);
                    int _585 = int(capsuleParts[_553].y);
                    float _587;
                    _587 = _550;
                    float _588;
                    int _590 = _582;
                    for (;;)
                    {
                        bool _599;
                        if (_590 < (_582 + _585))
                        {
                            _599 = _590 < 96;
                        }
                        else
                        {
                            _599 = false;
                        }
                        if (_599)
                        {
                            float _664;
                            do
                            {
                                vec3 _607 = capsuleFrom[_590].xyz - pass_TEXCOORD0;
                                vec3 _611 = capsuleTo[_590].xyz - capsuleFrom[_590].xyz;
                                float _613 = max(dot(_611, _611), 9.9999999392252902907785028219223e-09);
                                float _614 = dot(_377, _611);
                                float _616 = dot(_611, _607);
                                float _618 = _613 - (_614 * _614);
                                vec3 _623 = _607 + (_611 * clamp((-_616) / _613, 0.0, 1.0));
                                if (dot(_623, _623) < ((2.25 * capsuleFrom[_590].w) * capsuleFrom[_590].w))
                                {
                                    _664 = 1.0;
                                    break;
                                }
                                float _639;
                                if (_618 > 9.9999999392252902907785028219223e-09)
                                {
                                    _639 = clamp(((dot(_377, _607) * _613) - (_614 * _616)) / _618, 0.0, 10000.0);
                                }
                                else
                                {
                                    _639 = 0.0;
                                }
                                vec3 _645 = _607 + (_611 * clamp(((_614 * _639) - _616) / _613, 0.0, 1.0));
                                float _647 = clamp(dot(_377, _645), 0.0, 10000.0);
                                float _648 = max(_647, capsuleFrom[_590].w);
                                float _652 = length(_645 - (_377 * _647)) / _648;
                                float _653 = capsuleFrom[_590].w / _648;
                                _664 = 1.0 - clamp((min(_652 + _653, _548) - max(_652 - _653, -_548)) / (2.0 * _548), 0.0, 1.0);
                                break;
                            } while(false);
                            _588 = _587 * _664;
                            _587 = _588;
                            _590++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _551 = _587;
                    int _554 = _553 + 1;
                    _550 = _551;
                    _553 = _554;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _666 = _505 * _550;
        }
        else
        {
            _666 = _505;
        }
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
        float _713 = dot(_186, _377);
        _723 = _368 + ((_185 * sunColor) * ((_666 * _711) * (clamp(_713, 0.0, 1.0) + (surfaceGlow.w * clamp(-_713, 0.0, 1.0)))));
    }
    else
    {
        _723 = _368;
    }
    vec3 _725;
    _725 = _723;
    vec3 _726;
    int _728 = 0;
    for (;;)
    {
        bool _738;
        if (_728 < 32)
        {
            _738 = _728 < lightCount;
        }
        else
        {
            _738 = false;
        }
        if (_738)
        {
            vec3 _743 = lightPlace[_728].xyz - pass_TEXCOORD0;
            float _744 = dot(_743, _743);
            float _747 = lightPlace[_728].w * lightPlace[_728].w;
            if (_744 < _747)
            {
                int _759 = int(lightColor[_728].w) & 3;
                vec3 _772;
                if (_759 >= 2)
                {
                    _772 = _743 + (lightSide[_728].xyz * clamp((-dot(_743, lightSide[_728].xyz)) / max(dot(lightSide[_728].xyz, lightSide[_728].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _772 = _743;
                }
                float _773 = dot(_772, _772);
                vec3 _776 = _772 * inversesqrt(max(_773, 9.9999999747524270787835121154785e-07));
                float _777 = _744 / _747;
                float _780 = clamp(1.0 - (_777 * _777), 0.0, 1.0);
                float _786 = (_780 * _780) / max(_773, max(lightAim[_728].w * lightAim[_728].w, 0.00999999977648258209228515625));
                float _810;
                if (_759 == 1)
                {
                    float _798 = clamp((dot(-_776, lightAim[_728].xyz) - lightSide[_728].x) * lightSide[_728].y, 0.0, 1.0);
                    _810 = _786 * (_798 * _798);
                }
                else
                {
                    float _809;
                    if (_759 == 2)
                    {
                        _809 = _786 * clamp(-dot(_776, lightAim[_728].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _809 = _786;
                    }
                    _810 = _809;
                }
                float _814 = dot(_186, _776);
                _726 = _725 + ((_185 * min(lightColor[_728].xyz * _810, vec3(1000.0))) * (clamp(_814, 0.0, 1.0) + (surfaceGlow.w * clamp(-_814, 0.0, 1.0))));
            }
            else
            {
                _726 = _725;
            }
            _725 = _726;
            _728++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _825 = _725 * exposure;
    vec3 _863;
    if (isUnbounded != 0)
    {
        _863 = _825;
    }
    else
    {
        vec3 _862;
        do
        {
            float _838 = max(_825.x, max(_825.y, _825.z));
            if (_838 < 0.7599999904632568359375)
            {
                _862 = _825;
                break;
            }
            float _844 = 1.0 - (0.0576000027358531951904296875 / (_838 + (-0.519999980926513671875)));
            _862 = mix(mix(vec3(_844), (_825 * _844) / vec3(_838), vec3(1.0 / ((0.1500000059604644775390625 * (_838 - _844)) + 1.0))), mix(_825, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_825, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _825)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _863 = _862;
    }
    bool _871;
    vec3 _888;
    do
    {
        _871 = mistAhead.w <= 0.0;
        if (_871)
        {
            _888 = viewPos;
            break;
        }
        vec3 _876 = pass_TEXCOORD0 - mistEye;
        _888 = mistEye + (_876 * min(1.0 / max(dot(_876, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _961;
    do
    {
        if (fogThickness <= 0.0)
        {
            _961 = _863;
            break;
        }
        vec3 _896 = pass_TEXCOORD0 - _888;
        float _903 = sqrt(dot(_896, _896) * dot(sunDirection.xz, sunDirection.xz));
        float _912;
        if (_903 > 9.9999997473787516355514526367188e-05)
        {
            _912 = clamp(dot(_896.xz, sunDirection.xz) / _903, 0.0, 1.0);
        }
        else
        {
            _912 = 0.0;
        }
        float _938 = max((_888.y - fogFloor) * fogThinning, -4.0);
        float _941 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _942 = _941 - _938;
        float _956;
        if (abs(_942) > 0.001000000047497451305389404296875)
        {
            _956 = (exp(-_938) - exp(-_941)) / _942;
        }
        else
        {
            _956 = exp(-_938);
        }
        _961 = mix(mix(fogColor, fogSunColor, vec3(_912)) + (fogGlow * pow(clamp(dot(normalize(_896), sunDirection), 0.0, 1.0), 12.0)), _863, vec3(exp(((-fogThickness) * length(_896)) * _956)));
        break;
    } while(false);
    vec3 _1094;
    do
    {
        if (_871)
        {
            _1094 = _961;
            break;
        }
        vec3 _968 = pass_TEXCOORD0 - mistEye;
        float _971 = dot(_968, mistAhead.xyz);
        vec2 _985 = vec2(0.5) + ((vec2(dot(_968, mistAcross.xyz), dot(_968, mistUpward.xyz)) * 0.5) / vec2(max(_971, 9.9999997473787516355514526367188e-05)));
        float _993 = sqrt(clamp(_971 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _996 = floor(_993 + (-0.5));
        float _997 = (_993 - 1.0) - _996;
        float _998 = _996 - 1.0;
        vec4 _1023;
        do
        {
            if (_998 < 0.0)
            {
                _1023 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1013 = mistTile.xy * 0.5;
            _1023 = textureLod(mistMap, (vec2(_998 - mistTile.z * trunc(_998 / mistTile.z), floor(_998 / mistTile.z)) + clamp(_985, _1013, vec2(1.0) - _1013)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1024 = 0.5 - _997;
        float _1030 = min(_996 + 1.0, mistUpward.w - 1.0);
        vec4 _1055;
        do
        {
            if (_1030 < 0.0)
            {
                _1055 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1045 = mistTile.xy * 0.5;
            _1055 = textureLod(mistMap, (vec2(_1030 - mistTile.z * trunc(_1030 / mistTile.z), floor(_1030 / mistTile.z)) + clamp(_985, _1045, vec2(1.0) - _1045)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1056 = 0.5 + _997;
        vec4 _1084;
        do
        {
            if (_996 < 0.0)
            {
                _1084 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1074 = mistTile.xy * 0.5;
            _1084 = textureLod(mistMap, (vec2(_996 - mistTile.z * trunc(_996 / mistTile.z), floor(_996 / mistTile.z)) + clamp(_985, _1074, vec2(1.0) - _1074)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1089 = ((_1023 * ((0.5 * _1024) * _1024)) + (_1084 * (0.75 - (_997 * _997)))) + (_1055 * ((0.5 * _1056) * _1056));
        _1094 = (_961 * _1089.w) + _1089.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1094, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
