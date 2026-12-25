// Made from lit_shown_solid.frag.hlsl by tools/build_shaders.py; edit that file instead. 433067a53a087bdb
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
    vec3 _934;
    switch (shownPart)
    {
        case 1:
        {
            _934 = (_271 * 0.5) + vec3(0.5);
            break;
        }
        case 2:
        {
            _934 = _181;
            break;
        }
        case 3:
        {
            _934 = vec3(_285);
            break;
        }
        case 4:
        {
            _934 = _293;
            break;
        }
        case 5:
        {
            vec3 _382;
            do
            {
                bool _322;
                if (dot(_271, normalize(sunDirection)) > 0.0)
                {
                    _322 = !any(greaterThan(sunColor, vec3(0.0)));
                }
                else
                {
                    _322 = true;
                }
                if (_322)
                {
                    _382 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                if (shadowsEnabled == 0)
                {
                    _382 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                vec3 _336 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
                float _340 = 1.0 - (32.0 * shadowTexel);
                int _342;
                _342 = -1;
                int _343;
                for (int _345 = 3; _345 >= 0; _342 = _343, _345--)
                {
                    bool _369;
                    if (_345 < shadowCount)
                    {
                        vec2 _363 = abs(((_336.xy - vec2(0.5)) * shadowAreas[_345].x) + shadowAreas[_345].yz);
                        _369 = (max(_363.x, _363.y) * 2.0) < _340;
                    }
                    else
                    {
                        _369 = false;
                    }
                    _343 = _369 ? _345 : _342;
                }
                int _372 = (_336.z > 1.0) ? (-1) : _342;
                vec3 _381;
                if (_372 < 0)
                {
                    _381 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                }
                else
                {
                    _381 = _151[(_372 * 2) & 7];
                }
                _382 = _381;
                break;
            } while(false);
            _934 = _382 * _298;
            break;
        }
        default:
        {
            vec3 _932;
            do
            {
                int _393;
                _393 = -1;
                float _391;
                int _394;
                float _390 = 9.9999997473787516355514526367188e-05;
                int _395 = 0;
                for (;;)
                {
                    bool _405;
                    if (_395 < 32)
                    {
                        _405 = _395 < lightCount;
                    }
                    else
                    {
                        _405 = false;
                    }
                    if (_405)
                    {
                        int _417 = int(lightColor[_395].w);
                        int _418 = _417 & 3;
                        float _918;
                        if ((((_417 >> 2) & 15) - 1) >= 0)
                        {
                            vec3 _916;
                            do
                            {
                                if (_418 == 2)
                                {
                                    vec3 _691;
                                    do
                                    {
                                        vec3 _440 = lightPlace[_395].xyz - pass_TEXCOORD0;
                                        float _441 = dot(_440, lightAim[_395].xyz);
                                        float _443 = dot(_440, _440);
                                        bool _449;
                                        if ((-_441) > 0.0)
                                        {
                                            _449 = _443 > (lightPlace[_395].w * lightPlace[_395].w);
                                        }
                                        else
                                        {
                                            _449 = true;
                                        }
                                        if (_449)
                                        {
                                            _691 = vec3(0.0);
                                            break;
                                        }
                                        vec3 _456 = normalize(cross(lightAim[_395].xyz, lightSide[_395].xyz)) * lightSide[_395].w;
                                        vec3 _457 = lightPlace[_395].xyz - lightSide[_395].xyz;
                                        vec3 _460 = normalize((_457 - _456) - pass_TEXCOORD0);
                                        vec3 _461 = lightPlace[_395].xyz + lightSide[_395].xyz;
                                        vec3 _464 = normalize((_461 - _456) - pass_TEXCOORD0);
                                        vec3 _467 = normalize((_461 + _456) - pass_TEXCOORD0);
                                        vec3 _470 = normalize((_457 + _456) - pass_TEXCOORD0);
                                        float _472 = dot(_460, _464);
                                        float _473 = abs(_472);
                                        float _481 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _473)) * _473)) / (3.41759395599365234375 + ((4.1616725921630859375 + _473) * _473));
                                        float _492;
                                        if (_472 > 0.0)
                                        {
                                            _492 = _481;
                                        }
                                        else
                                        {
                                            _492 = (0.5 * inversesqrt(max(1.0 - (_472 * _472), 1.0000000116860974230803549289703e-07))) - _481;
                                        }
                                        float _495 = dot(_464, _467);
                                        float _496 = abs(_495);
                                        float _504 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _496)) * _496)) / (3.41759395599365234375 + ((4.1616725921630859375 + _496) * _496));
                                        float _515;
                                        if (_495 > 0.0)
                                        {
                                            _515 = _504;
                                        }
                                        else
                                        {
                                            _515 = (0.5 * inversesqrt(max(1.0 - (_495 * _495), 1.0000000116860974230803549289703e-07))) - _504;
                                        }
                                        float _519 = dot(_467, _470);
                                        float _520 = abs(_519);
                                        float _528 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _520)) * _520)) / (3.41759395599365234375 + ((4.1616725921630859375 + _520) * _520));
                                        float _539;
                                        if (_519 > 0.0)
                                        {
                                            _539 = _528;
                                        }
                                        else
                                        {
                                            _539 = (0.5 * inversesqrt(max(1.0 - (_519 * _519), 1.0000000116860974230803549289703e-07))) - _528;
                                        }
                                        float _543 = dot(_470, _460);
                                        float _544 = abs(_543);
                                        float _552 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _544)) * _544)) / (3.41759395599365234375 + ((4.1616725921630859375 + _544) * _544));
                                        float _563;
                                        if (_543 > 0.0)
                                        {
                                            _563 = _552;
                                        }
                                        else
                                        {
                                            _563 = (0.5 * inversesqrt(max(1.0 - (_543 * _543), 1.0000000116860974230803549289703e-07))) - _552;
                                        }
                                        vec3 _565 = (((cross(_460, _464) * _492) + (cross(_464, _467) * _515)) + (cross(_467, _470) * _539)) + (cross(_470, _460) * _563);
                                        vec3 _572;
                                        if (dot(_565, _440) < 0.0)
                                        {
                                            _572 = -_565;
                                        }
                                        else
                                        {
                                            _572 = _565;
                                        }
                                        float _573 = length(_572);
                                        float _581 = _443 / (lightPlace[_395].w * lightPlace[_395].w);
                                        float _584 = clamp(1.0 - (_581 * _581), 0.0, 1.0);
                                        float _587 = (4.0 * length(lightSide[_395].xyz)) * lightSide[_395].w;
                                        vec3 _595 = reflect(-_195, _271);
                                        float _596 = dot(_595, lightAim[_395].xyz);
                                        float _603;
                                        if (_596 < (-0.001000000047497451305389404296875))
                                        {
                                            _603 = _441 / _596;
                                        }
                                        else
                                        {
                                            _603 = sqrt(_443);
                                        }
                                        vec3 _606 = (pass_TEXCOORD0 + (_595 * _603)) - lightPlace[_395].xyz;
                                        vec3 _621 = ((lightPlace[_395].xyz + (lightSide[_395].xyz * clamp(dot(_606, lightSide[_395].xyz) / max(dot(lightSide[_395].xyz, lightSide[_395].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_456 * clamp(dot(_606, _456) / max(dot(_456, _456), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                                        float _623 = max(length(_621), 0.001000000047497451305389404296875);
                                        vec3 _625 = vec3(_623);
                                        vec3 _633 = _621 / _625;
                                        float _640 = clamp(dot(_271, _633), 0.0, 1.0);
                                        vec3 _642 = normalize(_633 + _195);
                                        float _644 = clamp(dot(_271, _642), 0.0, 1.0);
                                        float _647 = _285 * _285;
                                        float _648 = _647 * _647;
                                        float _652 = (((_644 * _648) - _644) * _644) + 1.0;
                                        float _655 = _647 / clamp(_647 + clamp((sqrt(_587) * 0.25) / _623, 0.0, 1.0), 0.0, 1.0);
                                        float _661 = 1.0 - _648;
                                        vec3 _689 = (((((_287 * lightColor[_395].xyz) * max(((_573 * _573) + dot(_271, _572)) / (_573 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_587, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_395].xyz * clamp(dot((-_621) / _625, lightAim[_395].xyz), 0.0, 1.0)) / vec3(max(_623 * _623, 0.00999999977648258209228515625))) * _640) * ((_294 + ((vec3(clamp(50.0 * _294.y, 0.0, 1.0)) - _294) * pow(1.0 - clamp(dot(_195, _642), 0.0, 1.0), 5.0))) * min((((_648 / (_652 * _652)) * _655) * _655) * (0.5 / max((_640 * sqrt(((_296 * _296) * _661) + _648)) + (_296 * sqrt(((_640 * _640) * _661) + _648)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _584;
                                        _691 = _689 * _584;
                                        break;
                                    } while(false);
                                    _916 = _691;
                                    break;
                                }
                                vec3 _692 = lightPlace[_395].xyz - pass_TEXCOORD0;
                                float _693 = dot(_692, _692);
                                bool _694 = _418 == 3;
                                float _701;
                                if (_694)
                                {
                                    _701 = max(length(lightSide[_395].xyz), 0.001000000047497451305389404296875);
                                }
                                else
                                {
                                    _701 = 0.0;
                                }
                                float _702 = lightPlace[_395].w + _701;
                                if (_693 > (_702 * _702))
                                {
                                    _916 = vec3(0.0);
                                    break;
                                }
                                vec3 _708 = reflect(-_195, _271);
                                vec3 _755;
                                float _756;
                                vec3 _757;
                                if (_694)
                                {
                                    vec3 _713 = lightSide[_395].xyz / vec3(_701);
                                    float _714 = dot(_692, _713);
                                    float _721 = max(sqrt(max(_693 - (_714 * _714), 0.0)), max(lightAim[_395].w, 0.0500000007450580596923828125));
                                    vec3 _725 = lightPlace[_395].xyz + (_713 * clamp(-_714, -_701, _701));
                                    vec3 _726 = _725 - pass_TEXCOORD0;
                                    float _742 = dot(lightSide[_395].xyz, _708);
                                    _755 = lightPlace[_395].xyz + (lightSide[_395].xyz * clamp(((dot(_708, _692) * _742) - dot(_692, lightSide[_395].xyz)) / max(dot(lightSide[_395].xyz, lightSide[_395].xyz) - (_742 * _742), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                                    _756 = ((atan((_701 + _714) / _721) + atan((_701 - _714) / _721)) / ((2.0 * _701) * _721)) * max(dot(_726, _726), max(lightAim[_395].w * lightAim[_395].w, 0.00999999977648258209228515625));
                                    _757 = _725;
                                }
                                else
                                {
                                    _755 = lightPlace[_395].xyz;
                                    _756 = 1.0;
                                    _757 = lightPlace[_395].xyz;
                                }
                                vec3 _758 = _757 - pass_TEXCOORD0;
                                float _759 = dot(_758, _758);
                                float _761 = _759 / (lightPlace[_395].w * lightPlace[_395].w);
                                float _764 = clamp(1.0 - (_761 * _761), 0.0, 1.0);
                                vec3 _771 = (lightColor[_395].xyz * ((_764 * _764) / max(_759, max(lightAim[_395].w * lightAim[_395].w, 0.00999999977648258209228515625)))) * _756;
                                vec3 _774 = _758 * inversesqrt(max(_759, 9.9999999747524270787835121154785e-07));
                                vec3 _787;
                                if (_418 == 1)
                                {
                                    float _784 = clamp((dot(-_774, lightAim[_395].xyz) - lightSide[_395].x) * lightSide[_395].y, 0.0, 1.0);
                                    _787 = _771 * (_784 * _784);
                                }
                                else
                                {
                                    _787 = _771;
                                }
                                bool _792;
                                if (lightAim[_395].w <= 0.0)
                                {
                                    _792 = _418 != 3;
                                }
                                else
                                {
                                    _792 = false;
                                }
                                if (_792)
                                {
                                    float _796 = clamp(dot(_271, _774), 0.0, 1.0);
                                    vec3 _798 = normalize(_774 + _195);
                                    float _800 = clamp(dot(_271, _798), 0.0, 1.0);
                                    float _803 = _285 * _285;
                                    float _804 = _803 * _803;
                                    float _808 = (((_800 * _804) - _800) * _800) + 1.0;
                                    float _810 = _803 / clamp(_803, 0.0, 1.0);
                                    float _816 = 1.0 - _804;
                                    _916 = (_787 * _796) * (_287 + ((_294 + ((vec3(clamp(50.0 * _294.y, 0.0, 1.0)) - _294) * pow(1.0 - clamp(dot(_195, _798), 0.0, 1.0), 5.0))) * min((((_804 / (_808 * _808)) * _810) * _810) * (0.5 / max((_796 * sqrt(((_296 * _296) * _816) + _804)) + (_296 * sqrt(((_796 * _796) * _816) + _804)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                    break;
                                }
                                vec3 _844 = _755 - pass_TEXCOORD0;
                                vec3 _847 = (_708 * dot(_844, _708)) - _844;
                                vec3 _854 = _844 + (_847 * clamp(lightAim[_395].w * inversesqrt(max(dot(_847, _847), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                                float _856 = max(length(_854), 0.001000000047497451305389404296875);
                                vec3 _862 = _854 / vec3(_856);
                                float _867 = clamp(dot(_271, _862), 0.0, 1.0);
                                vec3 _869 = normalize(_862 + _195);
                                float _871 = clamp(dot(_271, _869), 0.0, 1.0);
                                float _874 = _285 * _285;
                                float _875 = _874 * _874;
                                float _879 = (((_871 * _875) - _871) * _871) + 1.0;
                                float _882 = _874 / clamp(_874 + clamp((lightAim[_395].w * 0.5) / _856, 0.0, 1.0), 0.0, 1.0);
                                float _888 = 1.0 - _875;
                                _916 = ((_787 * clamp(dot(_271, _774), 0.0, 1.0)) * _287) + ((_787 * _867) * ((_294 + ((vec3(clamp(50.0 * _294.y, 0.0, 1.0)) - _294) * pow(1.0 - clamp(dot(_195, _869), 0.0, 1.0), 5.0))) * min((((_875 / (_879 * _879)) * _882) * _882) * (0.5 / max((_867 * sqrt(((_296 * _296) * _888) + _875)) + (_296 * sqrt(((_867 * _867) * _888) + _875)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                break;
                            } while(false);
                            _918 = dot(_916, vec3(0.333000004291534423828125));
                        }
                        else
                        {
                            _918 = 0.0;
                        }
                        _394 = (_918 > _390) ? _395 : _393;
                        _391 = max(_390, _918);
                        _390 = _391;
                        _393 = _394;
                        _395++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                if (_393 < 0)
                {
                    _932 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                _932 = _151[(((int(lightColor[_393].w) >> 2) & 15) - 1) & 7];
                break;
            } while(false);
            _934 = _932 * _298;
            break;
        }
    }
    finalColor = vec4(_934, 1.0);
}
