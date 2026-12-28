// Made from lit_shown_solid.frag.hlsl by tools/build_shaders.py; edit that file instead. b02625b6d7b5ef56
const vec3 _151[8] = vec3[](vec3(0.20000000298023223876953125, 0.4199999868869781494140625, 0.949999988079071044921875), vec3(0.1500000059604644775390625, 0.75, 0.89999997615814208984375), vec3(0.1500000059604644775390625, 0.7200000286102294921875, 0.4199999868869781494140625), vec3(0.62000000476837158203125, 0.800000011920928955078125, 0.20000000298023223876953125), vec3(0.959999978542327880859375, 0.819999992847442626953125, 0.180000007152557373046875), vec3(0.959999978542327880859375, 0.550000011920928955078125, 0.14000000059604644775390625), vec3(0.89999997615814208984375, 0.23999999463558197021484375, 0.20000000298023223876953125), vec3(0.800000011920928955078125, 0.25, 0.699999988079071044921875));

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
uniform int shownPart;
uniform vec3 shownPad;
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
uniform sampler2D texture2;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _164 = texture(texture0, pass_TEXCOORD1);
    vec3 _181 = vec4(mix(vec3(1.0), (_164 * colDiffuse).xyz, vec3(clamp(pass_TEXCOORD2.w, 0.0, 1.0))) * clamp(pass_TEXCOORD2.xyz, vec3(0.0), vec3(1.0)), 1.0).xyz;
    vec3 _186 = _181 * ((_181 * ((_181 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _191 = normalize(pass_TEXCOORD3);
    vec3 _195 = normalize(viewPos - pass_TEXCOORD0);
    float _208;
    if ((surfaceMaps & 1) != 0)
    {
        _208 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _208 = surfaceNumbers.x;
    }
    float _219;
    if ((surfaceMaps & 4) != 0)
    {
        _219 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _219 = surfaceNumbers.y;
    }
    vec3 _271;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _234 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _235 = dFdx(pass_TEXCOORD1);
        vec2 _236 = dFdy(pass_TEXCOORD1);
        vec3 _237 = dFdx(pass_TEXCOORD0);
        vec3 _239 = cross(dFdy(pass_TEXCOORD0), _191);
        vec3 _240 = cross(_191, _237);
        vec3 _245 = (_239 * _235.x) + (_240 * _236.x);
        vec3 _250 = (_239 * _235.y) + (_240 * _236.y);
        float _259 = inversesqrt(max(max(dot(_245, _245), dot(_250, _250)), 9.9999996826552253889678874634872e-21)) * ((dot(_237, _239) < 0.0) ? (-1.0) : 1.0);
        _271 = normalize((((_245 * _259) * _234.x) - ((_250 * _259) * _234.y)) + (_191 * _234.z));
    }
    else
    {
        _271 = _191;
    }
    float _272 = clamp(_219, 0.07999999821186065673828125, 1.0);
    vec3 _273 = dFdx(_271);
    vec3 _274 = dFdy(_271);
    float _279 = _272 * _272;
    float _285 = sqrt(sqrt(clamp((_279 * _279) + min(0.25 * (dot(_273, _273) + dot(_274, _274)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _287 = _186 * (1.0 - _208);
    vec3 _293 = vec3(_208);
    vec3 _294 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _186, _293);
    float _296 = max(dot(_271, _195), 0.001000000047497451305389404296875);
    float _298 = 0.550000011920928955078125 + (0.449999988079071044921875 * _296);
    vec3 _936;
    switch (shownPart)
    {
        case 1:
        {
            _936 = (_271 * 0.5) + vec3(0.5);
            break;
        }
        case 2:
        {
            _936 = _181;
            break;
        }
        case 3:
        {
            _936 = vec3(_285);
            break;
        }
        case 4:
        {
            _936 = _293;
            break;
        }
        case 5:
        {
            vec3 _930;
            do
            {
                bool _870;
                if (dot(_271, normalize(sunDirection)) > 0.0)
                {
                    _870 = !any(greaterThan(sunColor, vec3(0.0)));
                }
                else
                {
                    _870 = true;
                }
                if (_870)
                {
                    _930 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                if (shadowsEnabled == 0)
                {
                    _930 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                vec3 _884 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
                float _888 = 1.0 - (32.0 * shadowTexel);
                int _890;
                _890 = -1;
                int _891;
                for (int _893 = 3; _893 >= 0; _890 = _891, _893--)
                {
                    bool _917;
                    if (_893 < shadowCount)
                    {
                        vec2 _911 = abs(((_884.xy - vec2(0.5)) * shadowAreas[_893].x) + shadowAreas[_893].yz);
                        _917 = (max(_911.x, _911.y) * 2.0) < _888;
                    }
                    else
                    {
                        _917 = false;
                    }
                    _891 = _917 ? _893 : _890;
                }
                int _920 = (_884.z > 1.0) ? (-1) : _890;
                vec3 _929;
                if (_920 < 0)
                {
                    _929 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                }
                else
                {
                    _929 = _151[(_920 * 2) & 7];
                }
                _930 = _929;
                break;
            } while(false);
            _936 = _930 * _298;
            break;
        }
        case 6:
        {
            vec3 _854;
            do
            {
                int _315;
                _315 = -1;
                float _313;
                int _316;
                float _312 = 9.9999997473787516355514526367188e-05;
                int _317 = 0;
                for (;;)
                {
                    bool _327;
                    if (_317 < 32)
                    {
                        _327 = _317 < lightCount;
                    }
                    else
                    {
                        _327 = false;
                    }
                    if (_327)
                    {
                        int _339 = int(lightColor[_317].w);
                        int _340 = _339 & 3;
                        float _840;
                        if ((((_339 >> 2) & 15) - 1) >= 0)
                        {
                            vec3 _838;
                            do
                            {
                                if (_340 == 2)
                                {
                                    vec3 _613;
                                    do
                                    {
                                        vec3 _362 = lightPlace[_317].xyz - pass_TEXCOORD0;
                                        float _363 = dot(_362, lightAim[_317].xyz);
                                        float _365 = dot(_362, _362);
                                        bool _371;
                                        if ((-_363) > 0.0)
                                        {
                                            _371 = _365 > (lightPlace[_317].w * lightPlace[_317].w);
                                        }
                                        else
                                        {
                                            _371 = true;
                                        }
                                        if (_371)
                                        {
                                            _613 = vec3(0.0);
                                            break;
                                        }
                                        vec3 _378 = normalize(cross(lightAim[_317].xyz, lightSide[_317].xyz)) * lightSide[_317].w;
                                        vec3 _379 = lightPlace[_317].xyz - lightSide[_317].xyz;
                                        vec3 _382 = normalize((_379 - _378) - pass_TEXCOORD0);
                                        vec3 _383 = lightPlace[_317].xyz + lightSide[_317].xyz;
                                        vec3 _386 = normalize((_383 - _378) - pass_TEXCOORD0);
                                        vec3 _389 = normalize((_383 + _378) - pass_TEXCOORD0);
                                        vec3 _392 = normalize((_379 + _378) - pass_TEXCOORD0);
                                        float _394 = dot(_382, _386);
                                        float _395 = abs(_394);
                                        float _403 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _395)) * _395)) / (3.41759395599365234375 + ((4.1616725921630859375 + _395) * _395));
                                        float _414;
                                        if (_394 > 0.0)
                                        {
                                            _414 = _403;
                                        }
                                        else
                                        {
                                            _414 = (0.5 * inversesqrt(max(1.0 - (_394 * _394), 1.0000000116860974230803549289703e-07))) - _403;
                                        }
                                        float _417 = dot(_386, _389);
                                        float _418 = abs(_417);
                                        float _426 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _418)) * _418)) / (3.41759395599365234375 + ((4.1616725921630859375 + _418) * _418));
                                        float _437;
                                        if (_417 > 0.0)
                                        {
                                            _437 = _426;
                                        }
                                        else
                                        {
                                            _437 = (0.5 * inversesqrt(max(1.0 - (_417 * _417), 1.0000000116860974230803549289703e-07))) - _426;
                                        }
                                        float _441 = dot(_389, _392);
                                        float _442 = abs(_441);
                                        float _450 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _442)) * _442)) / (3.41759395599365234375 + ((4.1616725921630859375 + _442) * _442));
                                        float _461;
                                        if (_441 > 0.0)
                                        {
                                            _461 = _450;
                                        }
                                        else
                                        {
                                            _461 = (0.5 * inversesqrt(max(1.0 - (_441 * _441), 1.0000000116860974230803549289703e-07))) - _450;
                                        }
                                        float _465 = dot(_392, _382);
                                        float _466 = abs(_465);
                                        float _474 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _466)) * _466)) / (3.41759395599365234375 + ((4.1616725921630859375 + _466) * _466));
                                        float _485;
                                        if (_465 > 0.0)
                                        {
                                            _485 = _474;
                                        }
                                        else
                                        {
                                            _485 = (0.5 * inversesqrt(max(1.0 - (_465 * _465), 1.0000000116860974230803549289703e-07))) - _474;
                                        }
                                        vec3 _487 = (((cross(_382, _386) * _414) + (cross(_386, _389) * _437)) + (cross(_389, _392) * _461)) + (cross(_392, _382) * _485);
                                        vec3 _494;
                                        if (dot(_487, _362) < 0.0)
                                        {
                                            _494 = -_487;
                                        }
                                        else
                                        {
                                            _494 = _487;
                                        }
                                        float _495 = length(_494);
                                        float _503 = _365 / (lightPlace[_317].w * lightPlace[_317].w);
                                        float _506 = clamp(1.0 - (_503 * _503), 0.0, 1.0);
                                        float _509 = (4.0 * length(lightSide[_317].xyz)) * lightSide[_317].w;
                                        vec3 _517 = reflect(-_195, _271);
                                        float _518 = dot(_517, lightAim[_317].xyz);
                                        float _525;
                                        if (_518 < (-0.001000000047497451305389404296875))
                                        {
                                            _525 = _363 / _518;
                                        }
                                        else
                                        {
                                            _525 = sqrt(_365);
                                        }
                                        vec3 _528 = (pass_TEXCOORD0 + (_517 * _525)) - lightPlace[_317].xyz;
                                        vec3 _543 = ((lightPlace[_317].xyz + (lightSide[_317].xyz * clamp(dot(_528, lightSide[_317].xyz) / max(dot(lightSide[_317].xyz, lightSide[_317].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_378 * clamp(dot(_528, _378) / max(dot(_378, _378), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                                        float _545 = max(length(_543), 0.001000000047497451305389404296875);
                                        vec3 _547 = vec3(_545);
                                        vec3 _555 = _543 / _547;
                                        float _562 = clamp(dot(_271, _555), 0.0, 1.0);
                                        vec3 _564 = normalize(_555 + _195);
                                        float _566 = clamp(dot(_271, _564), 0.0, 1.0);
                                        float _569 = _285 * _285;
                                        float _570 = _569 * _569;
                                        float _574 = (((_566 * _570) - _566) * _566) + 1.0;
                                        float _577 = _569 / clamp(_569 + clamp((sqrt(_509) * 0.25) / _545, 0.0, 1.0), 0.0, 1.0);
                                        float _583 = 1.0 - _570;
                                        vec3 _611 = (((((_287 * lightColor[_317].xyz) * max(((_495 * _495) + dot(_271, _494)) / (_495 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_509, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_317].xyz * clamp(dot((-_543) / _547, lightAim[_317].xyz), 0.0, 1.0)) / vec3(max(_545 * _545, 0.00999999977648258209228515625))) * _562) * ((_294 + ((vec3(clamp(50.0 * _294.y, 0.0, 1.0)) - _294) * pow(1.0 - clamp(dot(_195, _564), 0.0, 1.0), 5.0))) * min((((_570 / (_574 * _574)) * _577) * _577) * (0.5 / max((_562 * sqrt(((_296 * _296) * _583) + _570)) + (_296 * sqrt(((_562 * _562) * _583) + _570)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _506;
                                        _613 = _611 * _506;
                                        break;
                                    } while(false);
                                    _838 = _613;
                                    break;
                                }
                                vec3 _614 = lightPlace[_317].xyz - pass_TEXCOORD0;
                                float _615 = dot(_614, _614);
                                bool _616 = _340 == 3;
                                float _623;
                                if (_616)
                                {
                                    _623 = max(length(lightSide[_317].xyz), 0.001000000047497451305389404296875);
                                }
                                else
                                {
                                    _623 = 0.0;
                                }
                                float _624 = lightPlace[_317].w + _623;
                                if (_615 > (_624 * _624))
                                {
                                    _838 = vec3(0.0);
                                    break;
                                }
                                vec3 _630 = reflect(-_195, _271);
                                vec3 _677;
                                float _678;
                                vec3 _679;
                                if (_616)
                                {
                                    vec3 _635 = lightSide[_317].xyz / vec3(_623);
                                    float _636 = dot(_614, _635);
                                    float _643 = max(sqrt(max(_615 - (_636 * _636), 0.0)), max(lightAim[_317].w, 0.0500000007450580596923828125));
                                    vec3 _647 = lightPlace[_317].xyz + (_635 * clamp(-_636, -_623, _623));
                                    vec3 _648 = _647 - pass_TEXCOORD0;
                                    float _664 = dot(lightSide[_317].xyz, _630);
                                    _677 = lightPlace[_317].xyz + (lightSide[_317].xyz * clamp(((dot(_630, _614) * _664) - dot(_614, lightSide[_317].xyz)) / max(dot(lightSide[_317].xyz, lightSide[_317].xyz) - (_664 * _664), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                                    _678 = ((atan((_623 + _636) / _643) + atan((_623 - _636) / _643)) / ((2.0 * _623) * _643)) * max(dot(_648, _648), max(lightAim[_317].w * lightAim[_317].w, 0.00999999977648258209228515625));
                                    _679 = _647;
                                }
                                else
                                {
                                    _677 = lightPlace[_317].xyz;
                                    _678 = 1.0;
                                    _679 = lightPlace[_317].xyz;
                                }
                                vec3 _680 = _679 - pass_TEXCOORD0;
                                float _681 = dot(_680, _680);
                                float _683 = _681 / (lightPlace[_317].w * lightPlace[_317].w);
                                float _686 = clamp(1.0 - (_683 * _683), 0.0, 1.0);
                                vec3 _693 = (lightColor[_317].xyz * ((_686 * _686) / max(_681, max(lightAim[_317].w * lightAim[_317].w, 0.00999999977648258209228515625)))) * _678;
                                vec3 _696 = _680 * inversesqrt(max(_681, 9.9999999747524270787835121154785e-07));
                                vec3 _709;
                                if (_340 == 1)
                                {
                                    float _706 = clamp((dot(-_696, lightAim[_317].xyz) - lightSide[_317].x) * lightSide[_317].y, 0.0, 1.0);
                                    _709 = _693 * (_706 * _706);
                                }
                                else
                                {
                                    _709 = _693;
                                }
                                bool _714;
                                if (lightAim[_317].w <= 0.0)
                                {
                                    _714 = _340 != 3;
                                }
                                else
                                {
                                    _714 = false;
                                }
                                if (_714)
                                {
                                    float _718 = clamp(dot(_271, _696), 0.0, 1.0);
                                    vec3 _720 = normalize(_696 + _195);
                                    float _722 = clamp(dot(_271, _720), 0.0, 1.0);
                                    float _725 = _285 * _285;
                                    float _726 = _725 * _725;
                                    float _730 = (((_722 * _726) - _722) * _722) + 1.0;
                                    float _732 = _725 / clamp(_725, 0.0, 1.0);
                                    float _738 = 1.0 - _726;
                                    _838 = (_709 * _718) * (_287 + ((_294 + ((vec3(clamp(50.0 * _294.y, 0.0, 1.0)) - _294) * pow(1.0 - clamp(dot(_195, _720), 0.0, 1.0), 5.0))) * min((((_726 / (_730 * _730)) * _732) * _732) * (0.5 / max((_718 * sqrt(((_296 * _296) * _738) + _726)) + (_296 * sqrt(((_718 * _718) * _738) + _726)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                    break;
                                }
                                vec3 _766 = _677 - pass_TEXCOORD0;
                                vec3 _769 = (_630 * dot(_766, _630)) - _766;
                                vec3 _776 = _766 + (_769 * clamp(lightAim[_317].w * inversesqrt(max(dot(_769, _769), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                                float _778 = max(length(_776), 0.001000000047497451305389404296875);
                                vec3 _784 = _776 / vec3(_778);
                                float _789 = clamp(dot(_271, _784), 0.0, 1.0);
                                vec3 _791 = normalize(_784 + _195);
                                float _793 = clamp(dot(_271, _791), 0.0, 1.0);
                                float _796 = _285 * _285;
                                float _797 = _796 * _796;
                                float _801 = (((_793 * _797) - _793) * _793) + 1.0;
                                float _804 = _796 / clamp(_796 + clamp((lightAim[_317].w * 0.5) / _778, 0.0, 1.0), 0.0, 1.0);
                                float _810 = 1.0 - _797;
                                _838 = ((_709 * clamp(dot(_271, _696), 0.0, 1.0)) * _287) + ((_709 * _789) * ((_294 + ((vec3(clamp(50.0 * _294.y, 0.0, 1.0)) - _294) * pow(1.0 - clamp(dot(_195, _791), 0.0, 1.0), 5.0))) * min((((_797 / (_801 * _801)) * _804) * _804) * (0.5 / max((_789 * sqrt(((_296 * _296) * _810) + _797)) + (_296 * sqrt(((_789 * _789) * _810) + _797)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                break;
                            } while(false);
                            _840 = dot(_838, vec3(0.333000004291534423828125));
                        }
                        else
                        {
                            _840 = 0.0;
                        }
                        _316 = (_840 > _312) ? _317 : _315;
                        _313 = max(_312, _840);
                        _312 = _313;
                        _315 = _316;
                        _317++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                if (_315 < 0)
                {
                    _854 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                _854 = _151[(((int(lightColor[_315].w) >> 2) & 15) - 1) & 7];
                break;
            } while(false);
            _936 = _854 * _298;
            break;
        }
        default:
        {
            _936 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875) * _298;
            break;
        }
    }
    finalColor = vec4(_936, 1.0);
}
