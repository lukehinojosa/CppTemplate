// Made from lit_shown_solid.frag.hlsl by tools/build_shaders.py; edit that file instead. 164572c43487e3d3
const vec3 _161[8] = vec3[](vec3(0.20000000298023223876953125, 0.4199999868869781494140625, 0.949999988079071044921875), vec3(0.1500000059604644775390625, 0.75, 0.89999997615814208984375), vec3(0.1500000059604644775390625, 0.7200000286102294921875, 0.4199999868869781494140625), vec3(0.62000000476837158203125, 0.800000011920928955078125, 0.20000000298023223876953125), vec3(0.959999978542327880859375, 0.819999992847442626953125, 0.180000007152557373046875), vec3(0.959999978542327880859375, 0.550000011920928955078125, 0.14000000059604644775390625), vec3(0.89999997615814208984375, 0.23999999463558197021484375, 0.20000000298023223876953125), vec3(0.800000011920928955078125, 0.25, 0.699999988079071044921875));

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
    vec4 _174 = texture(texture0, pass_TEXCOORD1);
    vec3 _191 = vec4(mix(vec3(1.0), (_174 * colDiffuse).xyz, vec3(clamp(pass_TEXCOORD2.w, 0.0, 1.0))) * clamp(pass_TEXCOORD2.xyz, vec3(0.0), vec3(1.0)), 1.0).xyz;
    vec3 _196 = _191 * ((_191 * ((_191 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _201 = normalize(pass_TEXCOORD3);
    vec3 _205 = normalize(viewPos - pass_TEXCOORD0);
    float _218;
    if ((surfaceMaps & 1) != 0)
    {
        _218 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _218 = surfaceNumbers.x;
    }
    float _229;
    if ((surfaceMaps & 4) != 0)
    {
        _229 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _229 = surfaceNumbers.y;
    }
    vec3 _281;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _244 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _245 = dFdx(pass_TEXCOORD1);
        vec2 _246 = dFdy(pass_TEXCOORD1);
        vec3 _247 = dFdx(pass_TEXCOORD0);
        vec3 _249 = cross(dFdy(pass_TEXCOORD0), _201);
        vec3 _250 = cross(_201, _247);
        vec3 _255 = (_249 * _245.x) + (_250 * _246.x);
        vec3 _260 = (_249 * _245.y) + (_250 * _246.y);
        float _269 = inversesqrt(max(max(dot(_255, _255), dot(_260, _260)), 9.9999996826552253889678874634872e-21)) * ((dot(_247, _249) < 0.0) ? (-1.0) : 1.0);
        _281 = normalize((((_255 * _269) * _244.x) - ((_260 * _269) * _244.y)) + (_201 * _244.z));
    }
    else
    {
        _281 = _201;
    }
    vec3 _329;
    float _330;
    if (surfaceWetness > 0.0)
    {
        vec3 _287 = pass_TEXCOORD0 * 9.0;
        float _288 = _287.x;
        float _289 = _287.z;
        float _297 = _287.y;
        float _322 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_288 + (2.099999904632568359375 * sin(_289 * 0.699999988079071044921875))) + sin((_289 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_288 * 0.800000011920928955078125) + _297)))) + (0.5 * sin(((_288 + _289) * 2.900000095367431640625) + (_297 * 2.0)))) * 0.01200000010430812835693359375)));
        _329 = _196 * mix(1.0, 0.5, _322 * (1.0 - _218));
        _330 = mix(_229, min(_229, 0.180000007152557373046875), _322);
    }
    else
    {
        _329 = _196;
        _330 = _229;
    }
    float _331 = clamp(_330, 0.07999999821186065673828125, 1.0);
    vec3 _332 = dFdx(_281);
    vec3 _333 = dFdy(_281);
    float _338 = _331 * _331;
    float _344 = sqrt(sqrt(clamp((_338 * _338) + min(0.25 * (dot(_332, _332) + dot(_333, _333)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _346 = _329 * (1.0 - _218);
    vec3 _352 = vec3(_218);
    vec3 _353 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _329, _352);
    float _355 = max(dot(_281, _205), 0.001000000047497451305389404296875);
    float _357 = 0.550000011920928955078125 + (0.449999988079071044921875 * _355);
    vec3 _995;
    switch (shownPart)
    {
        case 1:
        {
            _995 = (_281 * 0.5) + vec3(0.5);
            break;
        }
        case 2:
        {
            _995 = _191;
            break;
        }
        case 3:
        {
            _995 = vec3(_344);
            break;
        }
        case 4:
        {
            _995 = _352;
            break;
        }
        case 5:
        {
            vec3 _989;
            do
            {
                bool _929;
                if (dot(_281, normalize(sunDirection)) > 0.0)
                {
                    _929 = !any(greaterThan(sunColor, vec3(0.0)));
                }
                else
                {
                    _929 = true;
                }
                if (_929)
                {
                    _989 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                if (shadowsEnabled == 0)
                {
                    _989 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                vec3 _943 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
                float _947 = 1.0 - (32.0 * shadowTexel);
                int _949;
                _949 = -1;
                int _950;
                for (int _952 = 3; _952 >= 0; _949 = _950, _952--)
                {
                    bool _976;
                    if (_952 < shadowCount)
                    {
                        vec2 _970 = abs(((_943.xy - vec2(0.5)) * shadowAreas[_952].x) + shadowAreas[_952].yz);
                        _976 = (max(_970.x, _970.y) * 2.0) < _947;
                    }
                    else
                    {
                        _976 = false;
                    }
                    _950 = _976 ? _952 : _949;
                }
                int _979 = (_943.z > 1.0) ? (-1) : _949;
                vec3 _988;
                if (_979 < 0)
                {
                    _988 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                }
                else
                {
                    _988 = _161[(_979 * 2) & 7];
                }
                _989 = _988;
                break;
            } while(false);
            _995 = _989 * _357;
            break;
        }
        case 6:
        {
            vec3 _913;
            do
            {
                int _374;
                _374 = -1;
                float _372;
                int _375;
                float _371 = 9.9999997473787516355514526367188e-05;
                int _376 = 0;
                for (;;)
                {
                    bool _386;
                    if (_376 < 32)
                    {
                        _386 = _376 < lightCount;
                    }
                    else
                    {
                        _386 = false;
                    }
                    if (_386)
                    {
                        int _398 = int(lightColor[_376].w);
                        int _399 = _398 & 3;
                        float _899;
                        if ((((_398 >> 2) & 15) - 1) >= 0)
                        {
                            vec3 _897;
                            do
                            {
                                if (_399 == 2)
                                {
                                    vec3 _672;
                                    do
                                    {
                                        vec3 _421 = lightPlace[_376].xyz - pass_TEXCOORD0;
                                        float _422 = dot(_421, lightAim[_376].xyz);
                                        float _424 = dot(_421, _421);
                                        bool _430;
                                        if ((-_422) > 0.0)
                                        {
                                            _430 = _424 > (lightPlace[_376].w * lightPlace[_376].w);
                                        }
                                        else
                                        {
                                            _430 = true;
                                        }
                                        if (_430)
                                        {
                                            _672 = vec3(0.0);
                                            break;
                                        }
                                        vec3 _437 = normalize(cross(lightAim[_376].xyz, lightSide[_376].xyz)) * lightSide[_376].w;
                                        vec3 _438 = lightPlace[_376].xyz - lightSide[_376].xyz;
                                        vec3 _441 = normalize((_438 - _437) - pass_TEXCOORD0);
                                        vec3 _442 = lightPlace[_376].xyz + lightSide[_376].xyz;
                                        vec3 _445 = normalize((_442 - _437) - pass_TEXCOORD0);
                                        vec3 _448 = normalize((_442 + _437) - pass_TEXCOORD0);
                                        vec3 _451 = normalize((_438 + _437) - pass_TEXCOORD0);
                                        float _453 = dot(_441, _445);
                                        float _454 = abs(_453);
                                        float _462 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _454)) * _454)) / (3.41759395599365234375 + ((4.1616725921630859375 + _454) * _454));
                                        float _473;
                                        if (_453 > 0.0)
                                        {
                                            _473 = _462;
                                        }
                                        else
                                        {
                                            _473 = (0.5 * inversesqrt(max(1.0 - (_453 * _453), 1.0000000116860974230803549289703e-07))) - _462;
                                        }
                                        float _476 = dot(_445, _448);
                                        float _477 = abs(_476);
                                        float _485 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _477)) * _477)) / (3.41759395599365234375 + ((4.1616725921630859375 + _477) * _477));
                                        float _496;
                                        if (_476 > 0.0)
                                        {
                                            _496 = _485;
                                        }
                                        else
                                        {
                                            _496 = (0.5 * inversesqrt(max(1.0 - (_476 * _476), 1.0000000116860974230803549289703e-07))) - _485;
                                        }
                                        float _500 = dot(_448, _451);
                                        float _501 = abs(_500);
                                        float _509 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _501)) * _501)) / (3.41759395599365234375 + ((4.1616725921630859375 + _501) * _501));
                                        float _520;
                                        if (_500 > 0.0)
                                        {
                                            _520 = _509;
                                        }
                                        else
                                        {
                                            _520 = (0.5 * inversesqrt(max(1.0 - (_500 * _500), 1.0000000116860974230803549289703e-07))) - _509;
                                        }
                                        float _524 = dot(_451, _441);
                                        float _525 = abs(_524);
                                        float _533 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _525)) * _525)) / (3.41759395599365234375 + ((4.1616725921630859375 + _525) * _525));
                                        float _544;
                                        if (_524 > 0.0)
                                        {
                                            _544 = _533;
                                        }
                                        else
                                        {
                                            _544 = (0.5 * inversesqrt(max(1.0 - (_524 * _524), 1.0000000116860974230803549289703e-07))) - _533;
                                        }
                                        vec3 _546 = (((cross(_441, _445) * _473) + (cross(_445, _448) * _496)) + (cross(_448, _451) * _520)) + (cross(_451, _441) * _544);
                                        vec3 _553;
                                        if (dot(_546, _421) < 0.0)
                                        {
                                            _553 = -_546;
                                        }
                                        else
                                        {
                                            _553 = _546;
                                        }
                                        float _554 = length(_553);
                                        float _562 = _424 / (lightPlace[_376].w * lightPlace[_376].w);
                                        float _565 = clamp(1.0 - (_562 * _562), 0.0, 1.0);
                                        float _568 = (4.0 * length(lightSide[_376].xyz)) * lightSide[_376].w;
                                        vec3 _576 = reflect(-_205, _281);
                                        float _577 = dot(_576, lightAim[_376].xyz);
                                        float _584;
                                        if (_577 < (-0.001000000047497451305389404296875))
                                        {
                                            _584 = _422 / _577;
                                        }
                                        else
                                        {
                                            _584 = sqrt(_424);
                                        }
                                        vec3 _587 = (pass_TEXCOORD0 + (_576 * _584)) - lightPlace[_376].xyz;
                                        vec3 _602 = ((lightPlace[_376].xyz + (lightSide[_376].xyz * clamp(dot(_587, lightSide[_376].xyz) / max(dot(lightSide[_376].xyz, lightSide[_376].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_437 * clamp(dot(_587, _437) / max(dot(_437, _437), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                                        float _604 = max(length(_602), 0.001000000047497451305389404296875);
                                        vec3 _606 = vec3(_604);
                                        vec3 _614 = _602 / _606;
                                        float _621 = clamp(dot(_281, _614), 0.0, 1.0);
                                        vec3 _623 = normalize(_614 + _205);
                                        float _625 = clamp(dot(_281, _623), 0.0, 1.0);
                                        float _628 = _344 * _344;
                                        float _629 = _628 * _628;
                                        float _633 = (((_625 * _629) - _625) * _625) + 1.0;
                                        float _636 = _628 / clamp(_628 + clamp((sqrt(_568) * 0.25) / _604, 0.0, 1.0), 0.0, 1.0);
                                        float _642 = 1.0 - _629;
                                        vec3 _670 = (((((_346 * lightColor[_376].xyz) * max(((_554 * _554) + dot(_281, _553)) / (_554 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_568, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_376].xyz * clamp(dot((-_602) / _606, lightAim[_376].xyz), 0.0, 1.0)) / vec3(max(_604 * _604, 0.00999999977648258209228515625))) * _621) * ((_353 + ((vec3(clamp(50.0 * _353.y, 0.0, 1.0)) - _353) * pow(1.0 - clamp(dot(_205, _623), 0.0, 1.0), 5.0))) * min((((_629 / (_633 * _633)) * _636) * _636) * (0.5 / max((_621 * sqrt(((_355 * _355) * _642) + _629)) + (_355 * sqrt(((_621 * _621) * _642) + _629)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _565;
                                        _672 = _670 * _565;
                                        break;
                                    } while(false);
                                    _897 = _672;
                                    break;
                                }
                                vec3 _673 = lightPlace[_376].xyz - pass_TEXCOORD0;
                                float _674 = dot(_673, _673);
                                bool _675 = _399 == 3;
                                float _682;
                                if (_675)
                                {
                                    _682 = max(length(lightSide[_376].xyz), 0.001000000047497451305389404296875);
                                }
                                else
                                {
                                    _682 = 0.0;
                                }
                                float _683 = lightPlace[_376].w + _682;
                                if (_674 > (_683 * _683))
                                {
                                    _897 = vec3(0.0);
                                    break;
                                }
                                vec3 _689 = reflect(-_205, _281);
                                vec3 _736;
                                float _737;
                                vec3 _738;
                                if (_675)
                                {
                                    vec3 _694 = lightSide[_376].xyz / vec3(_682);
                                    float _695 = dot(_673, _694);
                                    float _702 = max(sqrt(max(_674 - (_695 * _695), 0.0)), max(lightAim[_376].w, 0.0500000007450580596923828125));
                                    vec3 _706 = lightPlace[_376].xyz + (_694 * clamp(-_695, -_682, _682));
                                    vec3 _707 = _706 - pass_TEXCOORD0;
                                    float _723 = dot(lightSide[_376].xyz, _689);
                                    _736 = lightPlace[_376].xyz + (lightSide[_376].xyz * clamp(((dot(_689, _673) * _723) - dot(_673, lightSide[_376].xyz)) / max(dot(lightSide[_376].xyz, lightSide[_376].xyz) - (_723 * _723), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                                    _737 = ((atan((_682 + _695) / _702) + atan((_682 - _695) / _702)) / ((2.0 * _682) * _702)) * max(dot(_707, _707), max(lightAim[_376].w * lightAim[_376].w, 0.00999999977648258209228515625));
                                    _738 = _706;
                                }
                                else
                                {
                                    _736 = lightPlace[_376].xyz;
                                    _737 = 1.0;
                                    _738 = lightPlace[_376].xyz;
                                }
                                vec3 _739 = _738 - pass_TEXCOORD0;
                                float _740 = dot(_739, _739);
                                float _742 = _740 / (lightPlace[_376].w * lightPlace[_376].w);
                                float _745 = clamp(1.0 - (_742 * _742), 0.0, 1.0);
                                vec3 _752 = (lightColor[_376].xyz * ((_745 * _745) / max(_740, max(lightAim[_376].w * lightAim[_376].w, 0.00999999977648258209228515625)))) * _737;
                                vec3 _755 = _739 * inversesqrt(max(_740, 9.9999999747524270787835121154785e-07));
                                vec3 _768;
                                if (_399 == 1)
                                {
                                    float _765 = clamp((dot(-_755, lightAim[_376].xyz) - lightSide[_376].x) * lightSide[_376].y, 0.0, 1.0);
                                    _768 = _752 * (_765 * _765);
                                }
                                else
                                {
                                    _768 = _752;
                                }
                                bool _773;
                                if (lightAim[_376].w <= 0.0)
                                {
                                    _773 = _399 != 3;
                                }
                                else
                                {
                                    _773 = false;
                                }
                                if (_773)
                                {
                                    float _777 = clamp(dot(_281, _755), 0.0, 1.0);
                                    vec3 _779 = normalize(_755 + _205);
                                    float _781 = clamp(dot(_281, _779), 0.0, 1.0);
                                    float _784 = _344 * _344;
                                    float _785 = _784 * _784;
                                    float _789 = (((_781 * _785) - _781) * _781) + 1.0;
                                    float _791 = _784 / clamp(_784, 0.0, 1.0);
                                    float _797 = 1.0 - _785;
                                    _897 = (_768 * _777) * (_346 + ((_353 + ((vec3(clamp(50.0 * _353.y, 0.0, 1.0)) - _353) * pow(1.0 - clamp(dot(_205, _779), 0.0, 1.0), 5.0))) * min((((_785 / (_789 * _789)) * _791) * _791) * (0.5 / max((_777 * sqrt(((_355 * _355) * _797) + _785)) + (_355 * sqrt(((_777 * _777) * _797) + _785)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                    break;
                                }
                                vec3 _825 = _736 - pass_TEXCOORD0;
                                vec3 _828 = (_689 * dot(_825, _689)) - _825;
                                vec3 _835 = _825 + (_828 * clamp(lightAim[_376].w * inversesqrt(max(dot(_828, _828), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                                float _837 = max(length(_835), 0.001000000047497451305389404296875);
                                vec3 _843 = _835 / vec3(_837);
                                float _848 = clamp(dot(_281, _843), 0.0, 1.0);
                                vec3 _850 = normalize(_843 + _205);
                                float _852 = clamp(dot(_281, _850), 0.0, 1.0);
                                float _855 = _344 * _344;
                                float _856 = _855 * _855;
                                float _860 = (((_852 * _856) - _852) * _852) + 1.0;
                                float _863 = _855 / clamp(_855 + clamp((lightAim[_376].w * 0.5) / _837, 0.0, 1.0), 0.0, 1.0);
                                float _869 = 1.0 - _856;
                                _897 = ((_768 * clamp(dot(_281, _755), 0.0, 1.0)) * _346) + ((_768 * _848) * ((_353 + ((vec3(clamp(50.0 * _353.y, 0.0, 1.0)) - _353) * pow(1.0 - clamp(dot(_205, _850), 0.0, 1.0), 5.0))) * min((((_856 / (_860 * _860)) * _863) * _863) * (0.5 / max((_848 * sqrt(((_355 * _355) * _869) + _856)) + (_355 * sqrt(((_848 * _848) * _869) + _856)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                break;
                            } while(false);
                            _899 = dot(_897, vec3(0.333000004291534423828125));
                        }
                        else
                        {
                            _899 = 0.0;
                        }
                        _375 = (_899 > _371) ? _376 : _374;
                        _372 = max(_371, _899);
                        _371 = _372;
                        _374 = _375;
                        _376++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                if (_374 < 0)
                {
                    _913 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                _913 = _161[(((int(lightColor[_374].w) >> 2) & 15) - 1) & 7];
                break;
            } while(false);
            _995 = _913 * _357;
            break;
        }
        default:
        {
            _995 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875) * _357;
            break;
        }
    }
    finalColor = vec4(_995, 1.0);
}
