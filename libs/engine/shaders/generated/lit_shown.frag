// Made from lit_shown.frag.hlsl by tools/build_shaders.py; edit that file instead. 6bb16d7734455a43
const vec3 _163[8] = vec3[](vec3(0.20000000298023223876953125, 0.4199999868869781494140625, 0.949999988079071044921875), vec3(0.1500000059604644775390625, 0.75, 0.89999997615814208984375), vec3(0.1500000059604644775390625, 0.7200000286102294921875, 0.4199999868869781494140625), vec3(0.62000000476837158203125, 0.800000011920928955078125, 0.20000000298023223876953125), vec3(0.959999978542327880859375, 0.819999992847442626953125, 0.180000007152557373046875), vec3(0.959999978542327880859375, 0.550000011920928955078125, 0.14000000059604644775390625), vec3(0.89999997615814208984375, 0.23999999463558197021484375, 0.20000000298023223876953125), vec3(0.800000011920928955078125, 0.25, 0.699999988079071044921875));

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
    vec4 _176 = texture(texture0, pass_TEXCOORD1);
    vec4 _181 = (_176 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    if (_181.w < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _188 = _181.xyz;
    vec3 _193 = _188 * ((_188 * ((_188 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _198 = normalize(pass_TEXCOORD3);
    vec3 _202 = normalize(viewPos - pass_TEXCOORD0);
    float _215;
    if ((surfaceMaps & 1) != 0)
    {
        _215 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _215 = surfaceNumbers.x;
    }
    float _226;
    if ((surfaceMaps & 4) != 0)
    {
        _226 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _226 = surfaceNumbers.y;
    }
    vec3 _278;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _241 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _242 = dFdx(pass_TEXCOORD1);
        vec2 _243 = dFdy(pass_TEXCOORD1);
        vec3 _244 = dFdx(pass_TEXCOORD0);
        vec3 _246 = cross(dFdy(pass_TEXCOORD0), _198);
        vec3 _247 = cross(_198, _244);
        vec3 _252 = (_246 * _242.x) + (_247 * _243.x);
        vec3 _257 = (_246 * _242.y) + (_247 * _243.y);
        float _266 = inversesqrt(max(max(dot(_252, _252), dot(_257, _257)), 9.9999996826552253889678874634872e-21)) * ((dot(_244, _246) < 0.0) ? (-1.0) : 1.0);
        _278 = normalize((((_252 * _266) * _241.x) - ((_257 * _266) * _241.y)) + (_198 * _241.z));
    }
    else
    {
        _278 = _198;
    }
    vec3 _326;
    float _327;
    if (surfaceWetness > 0.0)
    {
        vec3 _284 = pass_TEXCOORD0 * 9.0;
        float _285 = _284.x;
        float _286 = _284.z;
        float _294 = _284.y;
        float _319 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_285 + (2.099999904632568359375 * sin(_286 * 0.699999988079071044921875))) + sin((_286 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_285 * 0.800000011920928955078125) + _294)))) + (0.5 * sin(((_285 + _286) * 2.900000095367431640625) + (_294 * 2.0)))) * 0.01200000010430812835693359375)));
        _326 = _193 * mix(1.0, 0.5, _319 * (1.0 - _215));
        _327 = mix(_226, min(_226, 0.180000007152557373046875), _319);
    }
    else
    {
        _326 = _193;
        _327 = _226;
    }
    float _328 = clamp(_327, 0.07999999821186065673828125, 1.0);
    vec3 _329 = dFdx(_278);
    vec3 _330 = dFdy(_278);
    float _335 = _328 * _328;
    float _341 = sqrt(sqrt(clamp((_335 * _335) + min(0.25 * (dot(_329, _329) + dot(_330, _330)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _343 = _326 * (1.0 - _215);
    vec3 _349 = vec3(_215);
    vec3 _350 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _326, _349);
    float _352 = max(dot(_278, _202), 0.001000000047497451305389404296875);
    float _354 = 0.550000011920928955078125 + (0.449999988079071044921875 * _352);
    vec3 _992;
    switch (shownPart)
    {
        case 1:
        {
            _992 = (_278 * 0.5) + vec3(0.5);
            break;
        }
        case 2:
        {
            _992 = _188;
            break;
        }
        case 3:
        {
            _992 = vec3(_341);
            break;
        }
        case 4:
        {
            _992 = _349;
            break;
        }
        case 5:
        {
            vec3 _986;
            do
            {
                bool _926;
                if (dot(_278, normalize(sunDirection)) > 0.0)
                {
                    _926 = !any(greaterThan(sunColor, vec3(0.0)));
                }
                else
                {
                    _926 = true;
                }
                if (_926)
                {
                    _986 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                if (shadowsEnabled == 0)
                {
                    _986 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                vec3 _940 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
                float _944 = 1.0 - (32.0 * shadowTexel);
                int _946;
                _946 = -1;
                int _947;
                for (int _949 = 3; _949 >= 0; _946 = _947, _949--)
                {
                    bool _973;
                    if (_949 < shadowCount)
                    {
                        vec2 _967 = abs(((_940.xy - vec2(0.5)) * shadowAreas[_949].x) + shadowAreas[_949].yz);
                        _973 = (max(_967.x, _967.y) * 2.0) < _944;
                    }
                    else
                    {
                        _973 = false;
                    }
                    _947 = _973 ? _949 : _946;
                }
                int _976 = (_940.z > 1.0) ? (-1) : _946;
                vec3 _985;
                if (_976 < 0)
                {
                    _985 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                }
                else
                {
                    _985 = _163[(_976 * 2) & 7];
                }
                _986 = _985;
                break;
            } while(false);
            _992 = _986 * _354;
            break;
        }
        case 6:
        {
            vec3 _910;
            do
            {
                int _371;
                _371 = -1;
                float _369;
                int _372;
                float _368 = 9.9999997473787516355514526367188e-05;
                int _373 = 0;
                for (;;)
                {
                    bool _383;
                    if (_373 < 32)
                    {
                        _383 = _373 < lightCount;
                    }
                    else
                    {
                        _383 = false;
                    }
                    if (_383)
                    {
                        int _395 = int(lightColor[_373].w);
                        int _396 = _395 & 3;
                        float _896;
                        if ((((_395 >> 2) & 15) - 1) >= 0)
                        {
                            vec3 _894;
                            do
                            {
                                if (_396 == 2)
                                {
                                    vec3 _669;
                                    do
                                    {
                                        vec3 _418 = lightPlace[_373].xyz - pass_TEXCOORD0;
                                        float _419 = dot(_418, lightAim[_373].xyz);
                                        float _421 = dot(_418, _418);
                                        bool _427;
                                        if ((-_419) > 0.0)
                                        {
                                            _427 = _421 > (lightPlace[_373].w * lightPlace[_373].w);
                                        }
                                        else
                                        {
                                            _427 = true;
                                        }
                                        if (_427)
                                        {
                                            _669 = vec3(0.0);
                                            break;
                                        }
                                        vec3 _434 = normalize(cross(lightAim[_373].xyz, lightSide[_373].xyz)) * lightSide[_373].w;
                                        vec3 _435 = lightPlace[_373].xyz - lightSide[_373].xyz;
                                        vec3 _438 = normalize((_435 - _434) - pass_TEXCOORD0);
                                        vec3 _439 = lightPlace[_373].xyz + lightSide[_373].xyz;
                                        vec3 _442 = normalize((_439 - _434) - pass_TEXCOORD0);
                                        vec3 _445 = normalize((_439 + _434) - pass_TEXCOORD0);
                                        vec3 _448 = normalize((_435 + _434) - pass_TEXCOORD0);
                                        float _450 = dot(_438, _442);
                                        float _451 = abs(_450);
                                        float _459 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _451)) * _451)) / (3.41759395599365234375 + ((4.1616725921630859375 + _451) * _451));
                                        float _470;
                                        if (_450 > 0.0)
                                        {
                                            _470 = _459;
                                        }
                                        else
                                        {
                                            _470 = (0.5 * inversesqrt(max(1.0 - (_450 * _450), 1.0000000116860974230803549289703e-07))) - _459;
                                        }
                                        float _473 = dot(_442, _445);
                                        float _474 = abs(_473);
                                        float _482 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _474)) * _474)) / (3.41759395599365234375 + ((4.1616725921630859375 + _474) * _474));
                                        float _493;
                                        if (_473 > 0.0)
                                        {
                                            _493 = _482;
                                        }
                                        else
                                        {
                                            _493 = (0.5 * inversesqrt(max(1.0 - (_473 * _473), 1.0000000116860974230803549289703e-07))) - _482;
                                        }
                                        float _497 = dot(_445, _448);
                                        float _498 = abs(_497);
                                        float _506 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _498)) * _498)) / (3.41759395599365234375 + ((4.1616725921630859375 + _498) * _498));
                                        float _517;
                                        if (_497 > 0.0)
                                        {
                                            _517 = _506;
                                        }
                                        else
                                        {
                                            _517 = (0.5 * inversesqrt(max(1.0 - (_497 * _497), 1.0000000116860974230803549289703e-07))) - _506;
                                        }
                                        float _521 = dot(_448, _438);
                                        float _522 = abs(_521);
                                        float _530 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _522)) * _522)) / (3.41759395599365234375 + ((4.1616725921630859375 + _522) * _522));
                                        float _541;
                                        if (_521 > 0.0)
                                        {
                                            _541 = _530;
                                        }
                                        else
                                        {
                                            _541 = (0.5 * inversesqrt(max(1.0 - (_521 * _521), 1.0000000116860974230803549289703e-07))) - _530;
                                        }
                                        vec3 _543 = (((cross(_438, _442) * _470) + (cross(_442, _445) * _493)) + (cross(_445, _448) * _517)) + (cross(_448, _438) * _541);
                                        vec3 _550;
                                        if (dot(_543, _418) < 0.0)
                                        {
                                            _550 = -_543;
                                        }
                                        else
                                        {
                                            _550 = _543;
                                        }
                                        float _551 = length(_550);
                                        float _559 = _421 / (lightPlace[_373].w * lightPlace[_373].w);
                                        float _562 = clamp(1.0 - (_559 * _559), 0.0, 1.0);
                                        float _565 = (4.0 * length(lightSide[_373].xyz)) * lightSide[_373].w;
                                        vec3 _573 = reflect(-_202, _278);
                                        float _574 = dot(_573, lightAim[_373].xyz);
                                        float _581;
                                        if (_574 < (-0.001000000047497451305389404296875))
                                        {
                                            _581 = _419 / _574;
                                        }
                                        else
                                        {
                                            _581 = sqrt(_421);
                                        }
                                        vec3 _584 = (pass_TEXCOORD0 + (_573 * _581)) - lightPlace[_373].xyz;
                                        vec3 _599 = ((lightPlace[_373].xyz + (lightSide[_373].xyz * clamp(dot(_584, lightSide[_373].xyz) / max(dot(lightSide[_373].xyz, lightSide[_373].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_434 * clamp(dot(_584, _434) / max(dot(_434, _434), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                                        float _601 = max(length(_599), 0.001000000047497451305389404296875);
                                        vec3 _603 = vec3(_601);
                                        vec3 _611 = _599 / _603;
                                        float _618 = clamp(dot(_278, _611), 0.0, 1.0);
                                        vec3 _620 = normalize(_611 + _202);
                                        float _622 = clamp(dot(_278, _620), 0.0, 1.0);
                                        float _625 = _341 * _341;
                                        float _626 = _625 * _625;
                                        float _630 = (((_622 * _626) - _622) * _622) + 1.0;
                                        float _633 = _625 / clamp(_625 + clamp((sqrt(_565) * 0.25) / _601, 0.0, 1.0), 0.0, 1.0);
                                        float _639 = 1.0 - _626;
                                        vec3 _667 = (((((_343 * lightColor[_373].xyz) * max(((_551 * _551) + dot(_278, _550)) / (_551 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_565, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_373].xyz * clamp(dot((-_599) / _603, lightAim[_373].xyz), 0.0, 1.0)) / vec3(max(_601 * _601, 0.00999999977648258209228515625))) * _618) * ((_350 + ((vec3(clamp(50.0 * _350.y, 0.0, 1.0)) - _350) * pow(1.0 - clamp(dot(_202, _620), 0.0, 1.0), 5.0))) * min((((_626 / (_630 * _630)) * _633) * _633) * (0.5 / max((_618 * sqrt(((_352 * _352) * _639) + _626)) + (_352 * sqrt(((_618 * _618) * _639) + _626)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _562;
                                        _669 = _667 * _562;
                                        break;
                                    } while(false);
                                    _894 = _669;
                                    break;
                                }
                                vec3 _670 = lightPlace[_373].xyz - pass_TEXCOORD0;
                                float _671 = dot(_670, _670);
                                bool _672 = _396 == 3;
                                float _679;
                                if (_672)
                                {
                                    _679 = max(length(lightSide[_373].xyz), 0.001000000047497451305389404296875);
                                }
                                else
                                {
                                    _679 = 0.0;
                                }
                                float _680 = lightPlace[_373].w + _679;
                                if (_671 > (_680 * _680))
                                {
                                    _894 = vec3(0.0);
                                    break;
                                }
                                vec3 _686 = reflect(-_202, _278);
                                vec3 _733;
                                float _734;
                                vec3 _735;
                                if (_672)
                                {
                                    vec3 _691 = lightSide[_373].xyz / vec3(_679);
                                    float _692 = dot(_670, _691);
                                    float _699 = max(sqrt(max(_671 - (_692 * _692), 0.0)), max(lightAim[_373].w, 0.0500000007450580596923828125));
                                    vec3 _703 = lightPlace[_373].xyz + (_691 * clamp(-_692, -_679, _679));
                                    vec3 _704 = _703 - pass_TEXCOORD0;
                                    float _720 = dot(lightSide[_373].xyz, _686);
                                    _733 = lightPlace[_373].xyz + (lightSide[_373].xyz * clamp(((dot(_686, _670) * _720) - dot(_670, lightSide[_373].xyz)) / max(dot(lightSide[_373].xyz, lightSide[_373].xyz) - (_720 * _720), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                                    _734 = ((atan((_679 + _692) / _699) + atan((_679 - _692) / _699)) / ((2.0 * _679) * _699)) * max(dot(_704, _704), max(lightAim[_373].w * lightAim[_373].w, 0.00999999977648258209228515625));
                                    _735 = _703;
                                }
                                else
                                {
                                    _733 = lightPlace[_373].xyz;
                                    _734 = 1.0;
                                    _735 = lightPlace[_373].xyz;
                                }
                                vec3 _736 = _735 - pass_TEXCOORD0;
                                float _737 = dot(_736, _736);
                                float _739 = _737 / (lightPlace[_373].w * lightPlace[_373].w);
                                float _742 = clamp(1.0 - (_739 * _739), 0.0, 1.0);
                                vec3 _749 = (lightColor[_373].xyz * ((_742 * _742) / max(_737, max(lightAim[_373].w * lightAim[_373].w, 0.00999999977648258209228515625)))) * _734;
                                vec3 _752 = _736 * inversesqrt(max(_737, 9.9999999747524270787835121154785e-07));
                                vec3 _765;
                                if (_396 == 1)
                                {
                                    float _762 = clamp((dot(-_752, lightAim[_373].xyz) - lightSide[_373].x) * lightSide[_373].y, 0.0, 1.0);
                                    _765 = _749 * (_762 * _762);
                                }
                                else
                                {
                                    _765 = _749;
                                }
                                bool _770;
                                if (lightAim[_373].w <= 0.0)
                                {
                                    _770 = _396 != 3;
                                }
                                else
                                {
                                    _770 = false;
                                }
                                if (_770)
                                {
                                    float _774 = clamp(dot(_278, _752), 0.0, 1.0);
                                    vec3 _776 = normalize(_752 + _202);
                                    float _778 = clamp(dot(_278, _776), 0.0, 1.0);
                                    float _781 = _341 * _341;
                                    float _782 = _781 * _781;
                                    float _786 = (((_778 * _782) - _778) * _778) + 1.0;
                                    float _788 = _781 / clamp(_781, 0.0, 1.0);
                                    float _794 = 1.0 - _782;
                                    _894 = (_765 * _774) * (_343 + ((_350 + ((vec3(clamp(50.0 * _350.y, 0.0, 1.0)) - _350) * pow(1.0 - clamp(dot(_202, _776), 0.0, 1.0), 5.0))) * min((((_782 / (_786 * _786)) * _788) * _788) * (0.5 / max((_774 * sqrt(((_352 * _352) * _794) + _782)) + (_352 * sqrt(((_774 * _774) * _794) + _782)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                    break;
                                }
                                vec3 _822 = _733 - pass_TEXCOORD0;
                                vec3 _825 = (_686 * dot(_822, _686)) - _822;
                                vec3 _832 = _822 + (_825 * clamp(lightAim[_373].w * inversesqrt(max(dot(_825, _825), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                                float _834 = max(length(_832), 0.001000000047497451305389404296875);
                                vec3 _840 = _832 / vec3(_834);
                                float _845 = clamp(dot(_278, _840), 0.0, 1.0);
                                vec3 _847 = normalize(_840 + _202);
                                float _849 = clamp(dot(_278, _847), 0.0, 1.0);
                                float _852 = _341 * _341;
                                float _853 = _852 * _852;
                                float _857 = (((_849 * _853) - _849) * _849) + 1.0;
                                float _860 = _852 / clamp(_852 + clamp((lightAim[_373].w * 0.5) / _834, 0.0, 1.0), 0.0, 1.0);
                                float _866 = 1.0 - _853;
                                _894 = ((_765 * clamp(dot(_278, _752), 0.0, 1.0)) * _343) + ((_765 * _845) * ((_350 + ((vec3(clamp(50.0 * _350.y, 0.0, 1.0)) - _350) * pow(1.0 - clamp(dot(_202, _847), 0.0, 1.0), 5.0))) * min((((_853 / (_857 * _857)) * _860) * _860) * (0.5 / max((_845 * sqrt(((_352 * _352) * _866) + _853)) + (_352 * sqrt(((_845 * _845) * _866) + _853)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                break;
                            } while(false);
                            _896 = dot(_894, vec3(0.333000004291534423828125));
                        }
                        else
                        {
                            _896 = 0.0;
                        }
                        _372 = (_896 > _368) ? _373 : _371;
                        _369 = max(_368, _896);
                        _368 = _369;
                        _371 = _372;
                        _373++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                if (_371 < 0)
                {
                    _910 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                _910 = _163[(((int(lightColor[_371].w) >> 2) & 15) - 1) & 7];
                break;
            } while(false);
            _992 = _910 * _354;
            break;
        }
        default:
        {
            _992 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875) * _354;
            break;
        }
    }
    finalColor = vec4(_992, 1.0);
}
