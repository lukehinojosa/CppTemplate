// Made from lit_shown.frag.hlsl by tools/build_shaders.py; edit that file instead. ad86686399151203
const vec3 _153[8] = vec3[](vec3(0.20000000298023223876953125, 0.4199999868869781494140625, 0.949999988079071044921875), vec3(0.1500000059604644775390625, 0.75, 0.89999997615814208984375), vec3(0.1500000059604644775390625, 0.7200000286102294921875, 0.4199999868869781494140625), vec3(0.62000000476837158203125, 0.800000011920928955078125, 0.20000000298023223876953125), vec3(0.959999978542327880859375, 0.819999992847442626953125, 0.180000007152557373046875), vec3(0.959999978542327880859375, 0.550000011920928955078125, 0.14000000059604644775390625), vec3(0.89999997615814208984375, 0.23999999463558197021484375, 0.20000000298023223876953125), vec3(0.800000011920928955078125, 0.25, 0.699999988079071044921875));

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
uniform int shownPart;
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
    vec4 _166 = texture(texture0, pass_TEXCOORD1);
    vec4 _171 = (_166 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    if (_171.w < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _178 = _171.xyz;
    vec3 _183 = _178 * ((_178 * ((_178 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _188 = normalize(pass_TEXCOORD3);
    vec3 _192 = normalize(viewPos - pass_TEXCOORD0);
    float _205;
    if ((surfaceMaps & 1) != 0)
    {
        _205 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _205 = surfaceNumbers.x;
    }
    float _216;
    if ((surfaceMaps & 4) != 0)
    {
        _216 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _216 = surfaceNumbers.y;
    }
    vec3 _268;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _231 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _232 = dFdx(pass_TEXCOORD1);
        vec2 _233 = dFdy(pass_TEXCOORD1);
        vec3 _234 = dFdx(pass_TEXCOORD0);
        vec3 _236 = cross(dFdy(pass_TEXCOORD0), _188);
        vec3 _237 = cross(_188, _234);
        vec3 _242 = (_236 * _232.x) + (_237 * _233.x);
        vec3 _247 = (_236 * _232.y) + (_237 * _233.y);
        float _256 = inversesqrt(max(max(dot(_242, _242), dot(_247, _247)), 9.9999996826552253889678874634872e-21)) * ((dot(_234, _236) < 0.0) ? (-1.0) : 1.0);
        _268 = normalize((((_242 * _256) * _231.x) - ((_247 * _256) * _231.y)) + (_188 * _231.z));
    }
    else
    {
        _268 = _188;
    }
    float _269 = clamp(_216, 0.07999999821186065673828125, 1.0);
    vec3 _270 = dFdx(_268);
    vec3 _271 = dFdy(_268);
    float _276 = _269 * _269;
    float _282 = sqrt(sqrt(clamp((_276 * _276) + min(0.25 * (dot(_270, _270) + dot(_271, _271)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _284 = _183 * (1.0 - _205);
    vec3 _290 = vec3(_205);
    vec3 _291 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _183, _290);
    float _293 = max(dot(_268, _192), 0.001000000047497451305389404296875);
    float _295 = 0.550000011920928955078125 + (0.449999988079071044921875 * _293);
    vec3 _931;
    switch (shownPart)
    {
        case 1:
        {
            _931 = (_268 * 0.5) + vec3(0.5);
            break;
        }
        case 2:
        {
            _931 = _178;
            break;
        }
        case 3:
        {
            _931 = vec3(_282);
            break;
        }
        case 4:
        {
            _931 = _290;
            break;
        }
        case 5:
        {
            vec3 _379;
            do
            {
                bool _319;
                if (dot(_268, normalize(sunDirection)) > 0.0)
                {
                    _319 = !any(greaterThan(sunColor, vec3(0.0)));
                }
                else
                {
                    _319 = true;
                }
                if (_319)
                {
                    _379 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                if (shadowsEnabled == 0)
                {
                    _379 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                vec3 _333 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
                float _337 = 1.0 - (32.0 * shadowTexel);
                int _339;
                _339 = -1;
                int _340;
                for (int _342 = 3; _342 >= 0; _339 = _340, _342--)
                {
                    bool _366;
                    if (_342 < shadowCount)
                    {
                        vec2 _360 = abs(((_333.xy - vec2(0.5)) * shadowAreas[_342].x) + shadowAreas[_342].yz);
                        _366 = (max(_360.x, _360.y) * 2.0) < _337;
                    }
                    else
                    {
                        _366 = false;
                    }
                    _340 = _366 ? _342 : _339;
                }
                int _369 = (_333.z > 1.0) ? (-1) : _339;
                vec3 _378;
                if (_369 < 0)
                {
                    _378 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                }
                else
                {
                    _378 = _153[(_369 * 2) & 7];
                }
                _379 = _378;
                break;
            } while(false);
            _931 = _379 * _295;
            break;
        }
        default:
        {
            vec3 _929;
            do
            {
                int _390;
                _390 = -1;
                float _388;
                int _391;
                float _387 = 9.9999997473787516355514526367188e-05;
                int _392 = 0;
                for (;;)
                {
                    bool _402;
                    if (_392 < 32)
                    {
                        _402 = _392 < lightCount;
                    }
                    else
                    {
                        _402 = false;
                    }
                    if (_402)
                    {
                        int _414 = int(lightColor[_392].w);
                        int _415 = _414 & 3;
                        float _915;
                        if ((((_414 >> 2) & 15) - 1) >= 0)
                        {
                            vec3 _913;
                            do
                            {
                                if (_415 == 2)
                                {
                                    vec3 _688;
                                    do
                                    {
                                        vec3 _437 = lightPlace[_392].xyz - pass_TEXCOORD0;
                                        float _438 = dot(_437, lightAim[_392].xyz);
                                        float _440 = dot(_437, _437);
                                        bool _446;
                                        if ((-_438) > 0.0)
                                        {
                                            _446 = _440 > (lightPlace[_392].w * lightPlace[_392].w);
                                        }
                                        else
                                        {
                                            _446 = true;
                                        }
                                        if (_446)
                                        {
                                            _688 = vec3(0.0);
                                            break;
                                        }
                                        vec3 _453 = normalize(cross(lightAim[_392].xyz, lightSide[_392].xyz)) * lightSide[_392].w;
                                        vec3 _454 = lightPlace[_392].xyz - lightSide[_392].xyz;
                                        vec3 _457 = normalize((_454 - _453) - pass_TEXCOORD0);
                                        vec3 _458 = lightPlace[_392].xyz + lightSide[_392].xyz;
                                        vec3 _461 = normalize((_458 - _453) - pass_TEXCOORD0);
                                        vec3 _464 = normalize((_458 + _453) - pass_TEXCOORD0);
                                        vec3 _467 = normalize((_454 + _453) - pass_TEXCOORD0);
                                        float _469 = dot(_457, _461);
                                        float _470 = abs(_469);
                                        float _478 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _470)) * _470)) / (3.41759395599365234375 + ((4.1616725921630859375 + _470) * _470));
                                        float _489;
                                        if (_469 > 0.0)
                                        {
                                            _489 = _478;
                                        }
                                        else
                                        {
                                            _489 = (0.5 * inversesqrt(max(1.0 - (_469 * _469), 1.0000000116860974230803549289703e-07))) - _478;
                                        }
                                        float _492 = dot(_461, _464);
                                        float _493 = abs(_492);
                                        float _501 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _493)) * _493)) / (3.41759395599365234375 + ((4.1616725921630859375 + _493) * _493));
                                        float _512;
                                        if (_492 > 0.0)
                                        {
                                            _512 = _501;
                                        }
                                        else
                                        {
                                            _512 = (0.5 * inversesqrt(max(1.0 - (_492 * _492), 1.0000000116860974230803549289703e-07))) - _501;
                                        }
                                        float _516 = dot(_464, _467);
                                        float _517 = abs(_516);
                                        float _525 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _517)) * _517)) / (3.41759395599365234375 + ((4.1616725921630859375 + _517) * _517));
                                        float _536;
                                        if (_516 > 0.0)
                                        {
                                            _536 = _525;
                                        }
                                        else
                                        {
                                            _536 = (0.5 * inversesqrt(max(1.0 - (_516 * _516), 1.0000000116860974230803549289703e-07))) - _525;
                                        }
                                        float _540 = dot(_467, _457);
                                        float _541 = abs(_540);
                                        float _549 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _541)) * _541)) / (3.41759395599365234375 + ((4.1616725921630859375 + _541) * _541));
                                        float _560;
                                        if (_540 > 0.0)
                                        {
                                            _560 = _549;
                                        }
                                        else
                                        {
                                            _560 = (0.5 * inversesqrt(max(1.0 - (_540 * _540), 1.0000000116860974230803549289703e-07))) - _549;
                                        }
                                        vec3 _562 = (((cross(_457, _461) * _489) + (cross(_461, _464) * _512)) + (cross(_464, _467) * _536)) + (cross(_467, _457) * _560);
                                        vec3 _569;
                                        if (dot(_562, _437) < 0.0)
                                        {
                                            _569 = -_562;
                                        }
                                        else
                                        {
                                            _569 = _562;
                                        }
                                        float _570 = length(_569);
                                        float _578 = _440 / (lightPlace[_392].w * lightPlace[_392].w);
                                        float _581 = clamp(1.0 - (_578 * _578), 0.0, 1.0);
                                        float _584 = (4.0 * length(lightSide[_392].xyz)) * lightSide[_392].w;
                                        vec3 _592 = reflect(-_192, _268);
                                        float _593 = dot(_592, lightAim[_392].xyz);
                                        float _600;
                                        if (_593 < (-0.001000000047497451305389404296875))
                                        {
                                            _600 = _438 / _593;
                                        }
                                        else
                                        {
                                            _600 = sqrt(_440);
                                        }
                                        vec3 _603 = (pass_TEXCOORD0 + (_592 * _600)) - lightPlace[_392].xyz;
                                        vec3 _618 = ((lightPlace[_392].xyz + (lightSide[_392].xyz * clamp(dot(_603, lightSide[_392].xyz) / max(dot(lightSide[_392].xyz, lightSide[_392].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_453 * clamp(dot(_603, _453) / max(dot(_453, _453), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                                        float _620 = max(length(_618), 0.001000000047497451305389404296875);
                                        vec3 _622 = vec3(_620);
                                        vec3 _630 = _618 / _622;
                                        float _637 = clamp(dot(_268, _630), 0.0, 1.0);
                                        vec3 _639 = normalize(_630 + _192);
                                        float _641 = clamp(dot(_268, _639), 0.0, 1.0);
                                        float _644 = _282 * _282;
                                        float _645 = _644 * _644;
                                        float _649 = (((_641 * _645) - _641) * _641) + 1.0;
                                        float _652 = _644 / clamp(_644 + clamp((sqrt(_584) * 0.25) / _620, 0.0, 1.0), 0.0, 1.0);
                                        float _658 = 1.0 - _645;
                                        vec3 _686 = (((((_284 * lightColor[_392].xyz) * max(((_570 * _570) + dot(_268, _569)) / (_570 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_584, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_392].xyz * clamp(dot((-_618) / _622, lightAim[_392].xyz), 0.0, 1.0)) / vec3(max(_620 * _620, 0.00999999977648258209228515625))) * _637) * ((_291 + ((vec3(clamp(50.0 * _291.y, 0.0, 1.0)) - _291) * pow(1.0 - clamp(dot(_192, _639), 0.0, 1.0), 5.0))) * min((((_645 / (_649 * _649)) * _652) * _652) * (0.5 / max((_637 * sqrt(((_293 * _293) * _658) + _645)) + (_293 * sqrt(((_637 * _637) * _658) + _645)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _581;
                                        _688 = _686 * _581;
                                        break;
                                    } while(false);
                                    _913 = _688;
                                    break;
                                }
                                vec3 _689 = lightPlace[_392].xyz - pass_TEXCOORD0;
                                float _690 = dot(_689, _689);
                                bool _691 = _415 == 3;
                                float _698;
                                if (_691)
                                {
                                    _698 = max(length(lightSide[_392].xyz), 0.001000000047497451305389404296875);
                                }
                                else
                                {
                                    _698 = 0.0;
                                }
                                float _699 = lightPlace[_392].w + _698;
                                if (_690 > (_699 * _699))
                                {
                                    _913 = vec3(0.0);
                                    break;
                                }
                                vec3 _705 = reflect(-_192, _268);
                                vec3 _752;
                                float _753;
                                vec3 _754;
                                if (_691)
                                {
                                    vec3 _710 = lightSide[_392].xyz / vec3(_698);
                                    float _711 = dot(_689, _710);
                                    float _718 = max(sqrt(max(_690 - (_711 * _711), 0.0)), max(lightAim[_392].w, 0.0500000007450580596923828125));
                                    vec3 _722 = lightPlace[_392].xyz + (_710 * clamp(-_711, -_698, _698));
                                    vec3 _723 = _722 - pass_TEXCOORD0;
                                    float _739 = dot(lightSide[_392].xyz, _705);
                                    _752 = lightPlace[_392].xyz + (lightSide[_392].xyz * clamp(((dot(_705, _689) * _739) - dot(_689, lightSide[_392].xyz)) / max(dot(lightSide[_392].xyz, lightSide[_392].xyz) - (_739 * _739), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                                    _753 = ((atan((_698 + _711) / _718) + atan((_698 - _711) / _718)) / ((2.0 * _698) * _718)) * max(dot(_723, _723), max(lightAim[_392].w * lightAim[_392].w, 0.00999999977648258209228515625));
                                    _754 = _722;
                                }
                                else
                                {
                                    _752 = lightPlace[_392].xyz;
                                    _753 = 1.0;
                                    _754 = lightPlace[_392].xyz;
                                }
                                vec3 _755 = _754 - pass_TEXCOORD0;
                                float _756 = dot(_755, _755);
                                float _758 = _756 / (lightPlace[_392].w * lightPlace[_392].w);
                                float _761 = clamp(1.0 - (_758 * _758), 0.0, 1.0);
                                vec3 _768 = (lightColor[_392].xyz * ((_761 * _761) / max(_756, max(lightAim[_392].w * lightAim[_392].w, 0.00999999977648258209228515625)))) * _753;
                                vec3 _771 = _755 * inversesqrt(max(_756, 9.9999999747524270787835121154785e-07));
                                vec3 _784;
                                if (_415 == 1)
                                {
                                    float _781 = clamp((dot(-_771, lightAim[_392].xyz) - lightSide[_392].x) * lightSide[_392].y, 0.0, 1.0);
                                    _784 = _768 * (_781 * _781);
                                }
                                else
                                {
                                    _784 = _768;
                                }
                                bool _789;
                                if (lightAim[_392].w <= 0.0)
                                {
                                    _789 = _415 != 3;
                                }
                                else
                                {
                                    _789 = false;
                                }
                                if (_789)
                                {
                                    float _793 = clamp(dot(_268, _771), 0.0, 1.0);
                                    vec3 _795 = normalize(_771 + _192);
                                    float _797 = clamp(dot(_268, _795), 0.0, 1.0);
                                    float _800 = _282 * _282;
                                    float _801 = _800 * _800;
                                    float _805 = (((_797 * _801) - _797) * _797) + 1.0;
                                    float _807 = _800 / clamp(_800, 0.0, 1.0);
                                    float _813 = 1.0 - _801;
                                    _913 = (_784 * _793) * (_284 + ((_291 + ((vec3(clamp(50.0 * _291.y, 0.0, 1.0)) - _291) * pow(1.0 - clamp(dot(_192, _795), 0.0, 1.0), 5.0))) * min((((_801 / (_805 * _805)) * _807) * _807) * (0.5 / max((_793 * sqrt(((_293 * _293) * _813) + _801)) + (_293 * sqrt(((_793 * _793) * _813) + _801)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                    break;
                                }
                                vec3 _841 = _752 - pass_TEXCOORD0;
                                vec3 _844 = (_705 * dot(_841, _705)) - _841;
                                vec3 _851 = _841 + (_844 * clamp(lightAim[_392].w * inversesqrt(max(dot(_844, _844), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                                float _853 = max(length(_851), 0.001000000047497451305389404296875);
                                vec3 _859 = _851 / vec3(_853);
                                float _864 = clamp(dot(_268, _859), 0.0, 1.0);
                                vec3 _866 = normalize(_859 + _192);
                                float _868 = clamp(dot(_268, _866), 0.0, 1.0);
                                float _871 = _282 * _282;
                                float _872 = _871 * _871;
                                float _876 = (((_868 * _872) - _868) * _868) + 1.0;
                                float _879 = _871 / clamp(_871 + clamp((lightAim[_392].w * 0.5) / _853, 0.0, 1.0), 0.0, 1.0);
                                float _885 = 1.0 - _872;
                                _913 = ((_784 * clamp(dot(_268, _771), 0.0, 1.0)) * _284) + ((_784 * _864) * ((_291 + ((vec3(clamp(50.0 * _291.y, 0.0, 1.0)) - _291) * pow(1.0 - clamp(dot(_192, _866), 0.0, 1.0), 5.0))) * min((((_872 / (_876 * _876)) * _879) * _879) * (0.5 / max((_864 * sqrt(((_293 * _293) * _885) + _872)) + (_293 * sqrt(((_864 * _864) * _885) + _872)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                break;
                            } while(false);
                            _915 = dot(_913, vec3(0.333000004291534423828125));
                        }
                        else
                        {
                            _915 = 0.0;
                        }
                        _391 = (_915 > _387) ? _392 : _390;
                        _388 = max(_387, _915);
                        _387 = _388;
                        _390 = _391;
                        _392++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                if (_390 < 0)
                {
                    _929 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                _929 = _153[(((int(lightColor[_390].w) >> 2) & 15) - 1) & 7];
                break;
            } while(false);
            _931 = _929 * _295;
            break;
        }
    }
    finalColor = vec4(_931, 1.0);
}
