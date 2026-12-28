// Made from lit_shown_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. f4e786992faadca8
const vec3 _178[8] = vec3[](vec3(0.20000000298023223876953125, 0.4199999868869781494140625, 0.949999988079071044921875), vec3(0.1500000059604644775390625, 0.75, 0.89999997615814208984375), vec3(0.1500000059604644775390625, 0.7200000286102294921875, 0.4199999868869781494140625), vec3(0.62000000476837158203125, 0.800000011920928955078125, 0.20000000298023223876953125), vec3(0.959999978542327880859375, 0.819999992847442626953125, 0.180000007152557373046875), vec3(0.959999978542327880859375, 0.550000011920928955078125, 0.14000000059604644775390625), vec3(0.89999997615814208984375, 0.23999999463558197021484375, 0.20000000298023223876953125), vec3(0.800000011920928955078125, 0.25, 0.699999988079071044921875));
float _180;

uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec4 surfaceGlow;
uniform vec4 paintLayers[5];
uniform vec4 paintLook;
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
uniform sampler2D texture2;
uniform sampler2D texture3;
uniform sampler2D texture4;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _192 = normalize(pass_TEXCOORD3);
    vec3 _193 = dFdx(pass_TEXCOORD0);
    vec3 _194 = dFdy(pass_TEXCOORD0);
    vec2 _198 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _200 = _193.xz * paintLook.x;
    vec2 _202 = _194.xz * paintLook.x;
    bool _207 = abs(_192.x) > abs(_192.z);
    vec2 _213;
    if (_207)
    {
        _213 = pass_TEXCOORD0.zy;
    }
    else
    {
        _213 = pass_TEXCOORD0.xy;
    }
    vec2 _214 = _213 * paintLook.x;
    vec2 _220;
    if (_207)
    {
        _220 = _193.zy;
    }
    else
    {
        _220 = _193.xy;
    }
    vec2 _221 = _220 * paintLook.x;
    vec2 _227;
    if (_207)
    {
        _227 = _194.zy;
    }
    else
    {
        _227 = _194.xy;
    }
    vec2 _228 = _227 * paintLook.x;
    float _230 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _192.y);
    float _231 = 1.0 - _230;
    float _232 = _198.x;
    float _234 = _198.y;
    vec2 _241 = vec2((_232 * 0.800000011920928955078125) - (_234 * 0.60000002384185791015625), (_232 * 0.60000002384185791015625) + (_234 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _242 = _200.x;
    float _244 = _200.y;
    vec2 _251 = vec2((_242 * 0.800000011920928955078125) - (_244 * 0.60000002384185791015625), (_242 * 0.60000002384185791015625) + (_244 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _252 = _202.x;
    float _254 = _202.y;
    vec2 _261 = vec2((_252 * 0.800000011920928955078125) - (_254 * 0.60000002384185791015625), (_252 * 0.60000002384185791015625) + (_254 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _184[5];
    _184[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _184[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _184[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _184[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _184[0] = clamp((((1.0 - _184[1]) - _184[2]) - _184[3]) - _184[4], 0.0, 1.0);
    float _289;
    _289 = 0.0;
    vec4 _185[5];
    vec3 _186[5];
    float _290;
    for (int _292 = 0; _292 < 5; _289 = _290, _292++)
    {
        _185[_292] = vec4(0.0);
        _186[_292] = vec3(0.0);
        if (_184[_292] > 0.0040000001899898052215576171875)
        {
            vec4 _343;
            if (_231 < 1.0)
            {
                vec4 _342;
                do
                {
                    if (_292 == 0)
                    {
                        _342 = textureGrad(texture0, _198, _200, _202);
                        break;
                    }
                    if (_292 == 1)
                    {
                        _342 = textureGrad(texture1, _198, _200, _202);
                        break;
                    }
                    if (_292 == 2)
                    {
                        _342 = textureGrad(texture2, _198, _200, _202);
                        break;
                    }
                    if (_292 == 3)
                    {
                        _342 = textureGrad(texture3, _198, _200, _202);
                        break;
                    }
                    _342 = textureGrad(texture4, _198, _200, _202);
                    break;
                } while(false);
                _343 = _342;
            }
            else
            {
                _343 = vec4(0.0);
            }
            vec4 _383;
            if (_231 > 0.0)
            {
                vec4 _382;
                do
                {
                    if (_292 == 0)
                    {
                        _382 = textureGrad(texture0, _214, _221, _228);
                        break;
                    }
                    if (_292 == 1)
                    {
                        _382 = textureGrad(texture1, _214, _221, _228);
                        break;
                    }
                    if (_292 == 2)
                    {
                        _382 = textureGrad(texture2, _214, _221, _228);
                        break;
                    }
                    if (_292 == 3)
                    {
                        _382 = textureGrad(texture3, _214, _221, _228);
                        break;
                    }
                    _382 = textureGrad(texture4, _214, _221, _228);
                    break;
                } while(false);
                _383 = _382;
            }
            else
            {
                _383 = vec4(0.0);
            }
            _185[_292] = mix(_343, _383, vec4(_231));
            vec4 _420;
            do
            {
                if (_292 == 0)
                {
                    _420 = textureGrad(texture0, _241, _251, _261);
                    break;
                }
                if (_292 == 1)
                {
                    _420 = textureGrad(texture1, _241, _251, _261);
                    break;
                }
                if (_292 == 2)
                {
                    _420 = textureGrad(texture2, _241, _251, _261);
                    break;
                }
                if (_292 == 3)
                {
                    _420 = textureGrad(texture3, _241, _251, _261);
                    break;
                }
                _420 = textureGrad(texture4, _241, _251, _261);
                break;
            } while(false);
            _185[_292].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _420.z));
            vec2 _431 = ((_343.xy * 2.0) - vec2(1.0)) * (_230 * 2.0);
            vec2 _436 = ((_383.xy * 2.0) - vec2(1.0)) * (_231 * 2.0);
            vec3 _449;
            if (_207)
            {
                _449 = vec3(0.0, _436.yx);
            }
            else
            {
                _449 = vec3(_436, 0.0);
            }
            _186[_292] = vec3(_431.x, 0.0, _431.y) + _449;
            _290 = max(_289, _185[_292].w + (_184[_292] * 1.60000002384185791015625));
        }
        else
        {
            _290 = _289;
        }
    }
    vec2 _458;
    vec3 _461;
    vec3 _463;
    float _465;
    _458 = vec2(0.0);
    _461 = vec3(0.0);
    _463 = vec3(0.0);
    _465 = 0.0;
    vec2 _459;
    vec3 _462;
    vec3 _464;
    float _466;
    for (int _467 = 0; _467 < 5; _458 = _459, _461 = _462, _463 = _464, _465 = _466, _467++)
    {
        float _486;
        if (_184[_467] > 0.0040000001899898052215576171875)
        {
            _486 = max(((_185[_467].w + (_184[_467] * 1.60000002384185791015625)) - _289) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _486 = 0.0;
        }
        _462 = _461 + (paintLayers[_467].xyz * ((_185[_467].z * 2.0) * _486));
        _464 = _463 + (_186[_467] * _486);
        _459 = _458 + (vec2(paintLayers[_467].w, _180) * _486);
        _466 = _465 + _486;
    }
    float _502 = max(_465, 9.9999997473787516355514526367188e-05);
    float _505 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _506 = vec3(_502);
    float _508 = 1.0 - _505;
    vec3 _511 = normalize(_192 - ((_463 / _506) * _508));
    float _523;
    if (_184[0] > 0.0040000001899898052215576171875)
    {
        _523 = 0.5 + _185[0].z;
    }
    else
    {
        _523 = 1.0;
    }
    vec3 _525;
    _525 = vec3(0.0);
    for (int _528 = 0; _528 < 5; )
    {
        _525 += (max((pow(max(paintLayers[_528].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _184[_528]);
        _528++;
        continue;
    }
    vec3 _553 = clamp((pass_TEXCOORD2.xyz - (_525 * _508)) / vec3(max(_505, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _561 = mix(_461 / _506, (_553 * ((_553 * ((_553 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _523, vec3(_505));
    vec3 _567 = normalize(viewPos - pass_TEXCOORD0);
    float _580;
    if ((surfaceMaps & 1) != 0)
    {
        _580 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _580 = surfaceNumbers.x;
    }
    float _581 = clamp(mix(_458.x / _502, 1.0, _505), 0.07999999821186065673828125, 1.0);
    vec3 _582 = dFdx(_511);
    vec3 _583 = dFdy(_511);
    float _588 = _581 * _581;
    float _594 = sqrt(sqrt(clamp((_588 * _588) + min(0.25 * (dot(_582, _582) + dot(_583, _583)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _596 = _561 * (1.0 - _580);
    vec3 _602 = vec3(_580);
    vec3 _604 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _561, _602) * _508;
    float _606 = max(dot(_511, _567), 0.001000000047497451305389404296875);
    float _613 = 0.550000011920928955078125 + (0.449999988079071044921875 * _606);
    vec3 _1251;
    switch (shownPart)
    {
        case 1:
        {
            _1251 = (_511 * 0.5) + vec3(0.5);
            break;
        }
        case 2:
        {
            _1251 = max((pow(max(_561, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0));
            break;
        }
        case 3:
        {
            _1251 = vec3(_594);
            break;
        }
        case 4:
        {
            _1251 = _602;
            break;
        }
        case 5:
        {
            vec3 _1245;
            do
            {
                bool _1185;
                if (dot(_511, normalize(sunDirection)) > 0.0)
                {
                    _1185 = !any(greaterThan(sunColor, vec3(0.0)));
                }
                else
                {
                    _1185 = true;
                }
                if (_1185)
                {
                    _1245 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                if (shadowsEnabled == 0)
                {
                    _1245 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                vec3 _1199 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
                float _1203 = 1.0 - (32.0 * shadowTexel);
                int _1205;
                _1205 = -1;
                int _1206;
                for (int _1208 = 3; _1208 >= 0; _1205 = _1206, _1208--)
                {
                    bool _1232;
                    if (_1208 < shadowCount)
                    {
                        vec2 _1226 = abs(((_1199.xy - vec2(0.5)) * shadowAreas[_1208].x) + shadowAreas[_1208].yz);
                        _1232 = (max(_1226.x, _1226.y) * 2.0) < _1203;
                    }
                    else
                    {
                        _1232 = false;
                    }
                    _1206 = _1232 ? _1208 : _1205;
                }
                int _1235 = (_1199.z > 1.0) ? (-1) : _1205;
                vec3 _1244;
                if (_1235 < 0)
                {
                    _1244 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                }
                else
                {
                    _1244 = _178[(_1235 * 2) & 7];
                }
                _1245 = _1244;
                break;
            } while(false);
            _1251 = _1245 * _613;
            break;
        }
        case 6:
        {
            vec3 _1169;
            do
            {
                int _630;
                _630 = -1;
                float _628;
                int _631;
                float _627 = 9.9999997473787516355514526367188e-05;
                int _632 = 0;
                for (;;)
                {
                    bool _642;
                    if (_632 < 32)
                    {
                        _642 = _632 < lightCount;
                    }
                    else
                    {
                        _642 = false;
                    }
                    if (_642)
                    {
                        int _654 = int(lightColor[_632].w);
                        int _655 = _654 & 3;
                        float _1155;
                        if ((((_654 >> 2) & 15) - 1) >= 0)
                        {
                            vec3 _1153;
                            do
                            {
                                if (_655 == 2)
                                {
                                    vec3 _928;
                                    do
                                    {
                                        vec3 _677 = lightPlace[_632].xyz - pass_TEXCOORD0;
                                        float _678 = dot(_677, lightAim[_632].xyz);
                                        float _680 = dot(_677, _677);
                                        bool _686;
                                        if ((-_678) > 0.0)
                                        {
                                            _686 = _680 > (lightPlace[_632].w * lightPlace[_632].w);
                                        }
                                        else
                                        {
                                            _686 = true;
                                        }
                                        if (_686)
                                        {
                                            _928 = vec3(0.0);
                                            break;
                                        }
                                        vec3 _693 = normalize(cross(lightAim[_632].xyz, lightSide[_632].xyz)) * lightSide[_632].w;
                                        vec3 _694 = lightPlace[_632].xyz - lightSide[_632].xyz;
                                        vec3 _697 = normalize((_694 - _693) - pass_TEXCOORD0);
                                        vec3 _698 = lightPlace[_632].xyz + lightSide[_632].xyz;
                                        vec3 _701 = normalize((_698 - _693) - pass_TEXCOORD0);
                                        vec3 _704 = normalize((_698 + _693) - pass_TEXCOORD0);
                                        vec3 _707 = normalize((_694 + _693) - pass_TEXCOORD0);
                                        float _709 = dot(_697, _701);
                                        float _710 = abs(_709);
                                        float _718 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _710)) * _710)) / (3.41759395599365234375 + ((4.1616725921630859375 + _710) * _710));
                                        float _729;
                                        if (_709 > 0.0)
                                        {
                                            _729 = _718;
                                        }
                                        else
                                        {
                                            _729 = (0.5 * inversesqrt(max(1.0 - (_709 * _709), 1.0000000116860974230803549289703e-07))) - _718;
                                        }
                                        float _732 = dot(_701, _704);
                                        float _733 = abs(_732);
                                        float _741 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _733)) * _733)) / (3.41759395599365234375 + ((4.1616725921630859375 + _733) * _733));
                                        float _752;
                                        if (_732 > 0.0)
                                        {
                                            _752 = _741;
                                        }
                                        else
                                        {
                                            _752 = (0.5 * inversesqrt(max(1.0 - (_732 * _732), 1.0000000116860974230803549289703e-07))) - _741;
                                        }
                                        float _756 = dot(_704, _707);
                                        float _757 = abs(_756);
                                        float _765 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _757)) * _757)) / (3.41759395599365234375 + ((4.1616725921630859375 + _757) * _757));
                                        float _776;
                                        if (_756 > 0.0)
                                        {
                                            _776 = _765;
                                        }
                                        else
                                        {
                                            _776 = (0.5 * inversesqrt(max(1.0 - (_756 * _756), 1.0000000116860974230803549289703e-07))) - _765;
                                        }
                                        float _780 = dot(_707, _697);
                                        float _781 = abs(_780);
                                        float _789 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _781)) * _781)) / (3.41759395599365234375 + ((4.1616725921630859375 + _781) * _781));
                                        float _800;
                                        if (_780 > 0.0)
                                        {
                                            _800 = _789;
                                        }
                                        else
                                        {
                                            _800 = (0.5 * inversesqrt(max(1.0 - (_780 * _780), 1.0000000116860974230803549289703e-07))) - _789;
                                        }
                                        vec3 _802 = (((cross(_697, _701) * _729) + (cross(_701, _704) * _752)) + (cross(_704, _707) * _776)) + (cross(_707, _697) * _800);
                                        vec3 _809;
                                        if (dot(_802, _677) < 0.0)
                                        {
                                            _809 = -_802;
                                        }
                                        else
                                        {
                                            _809 = _802;
                                        }
                                        float _810 = length(_809);
                                        float _818 = _680 / (lightPlace[_632].w * lightPlace[_632].w);
                                        float _821 = clamp(1.0 - (_818 * _818), 0.0, 1.0);
                                        float _824 = (4.0 * length(lightSide[_632].xyz)) * lightSide[_632].w;
                                        vec3 _832 = reflect(-_567, _511);
                                        float _833 = dot(_832, lightAim[_632].xyz);
                                        float _840;
                                        if (_833 < (-0.001000000047497451305389404296875))
                                        {
                                            _840 = _678 / _833;
                                        }
                                        else
                                        {
                                            _840 = sqrt(_680);
                                        }
                                        vec3 _843 = (pass_TEXCOORD0 + (_832 * _840)) - lightPlace[_632].xyz;
                                        vec3 _858 = ((lightPlace[_632].xyz + (lightSide[_632].xyz * clamp(dot(_843, lightSide[_632].xyz) / max(dot(lightSide[_632].xyz, lightSide[_632].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_693 * clamp(dot(_843, _693) / max(dot(_693, _693), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                                        float _860 = max(length(_858), 0.001000000047497451305389404296875);
                                        vec3 _862 = vec3(_860);
                                        vec3 _870 = _858 / _862;
                                        float _877 = clamp(dot(_511, _870), 0.0, 1.0);
                                        vec3 _879 = normalize(_870 + _567);
                                        float _881 = clamp(dot(_511, _879), 0.0, 1.0);
                                        float _884 = _594 * _594;
                                        float _885 = _884 * _884;
                                        float _889 = (((_881 * _885) - _881) * _881) + 1.0;
                                        float _892 = _884 / clamp(_884 + clamp((sqrt(_824) * 0.25) / _860, 0.0, 1.0), 0.0, 1.0);
                                        float _898 = 1.0 - _885;
                                        vec3 _926 = (((((_596 * lightColor[_632].xyz) * max(((_810 * _810) + dot(_511, _809)) / (_810 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_824, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_632].xyz * clamp(dot((-_858) / _862, lightAim[_632].xyz), 0.0, 1.0)) / vec3(max(_860 * _860, 0.00999999977648258209228515625))) * _877) * ((_604 + ((vec3(clamp(50.0 * _604.y, 0.0, 1.0)) - _604) * pow(1.0 - clamp(dot(_567, _879), 0.0, 1.0), 5.0))) * min((((_885 / (_889 * _889)) * _892) * _892) * (0.5 / max((_877 * sqrt(((_606 * _606) * _898) + _885)) + (_606 * sqrt(((_877 * _877) * _898) + _885)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _821;
                                        _928 = _926 * _821;
                                        break;
                                    } while(false);
                                    _1153 = _928;
                                    break;
                                }
                                vec3 _929 = lightPlace[_632].xyz - pass_TEXCOORD0;
                                float _930 = dot(_929, _929);
                                bool _931 = _655 == 3;
                                float _938;
                                if (_931)
                                {
                                    _938 = max(length(lightSide[_632].xyz), 0.001000000047497451305389404296875);
                                }
                                else
                                {
                                    _938 = 0.0;
                                }
                                float _939 = lightPlace[_632].w + _938;
                                if (_930 > (_939 * _939))
                                {
                                    _1153 = vec3(0.0);
                                    break;
                                }
                                vec3 _945 = reflect(-_567, _511);
                                vec3 _992;
                                float _993;
                                vec3 _994;
                                if (_931)
                                {
                                    vec3 _950 = lightSide[_632].xyz / vec3(_938);
                                    float _951 = dot(_929, _950);
                                    float _958 = max(sqrt(max(_930 - (_951 * _951), 0.0)), max(lightAim[_632].w, 0.0500000007450580596923828125));
                                    vec3 _962 = lightPlace[_632].xyz + (_950 * clamp(-_951, -_938, _938));
                                    vec3 _963 = _962 - pass_TEXCOORD0;
                                    float _979 = dot(lightSide[_632].xyz, _945);
                                    _992 = lightPlace[_632].xyz + (lightSide[_632].xyz * clamp(((dot(_945, _929) * _979) - dot(_929, lightSide[_632].xyz)) / max(dot(lightSide[_632].xyz, lightSide[_632].xyz) - (_979 * _979), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                                    _993 = ((atan((_938 + _951) / _958) + atan((_938 - _951) / _958)) / ((2.0 * _938) * _958)) * max(dot(_963, _963), max(lightAim[_632].w * lightAim[_632].w, 0.00999999977648258209228515625));
                                    _994 = _962;
                                }
                                else
                                {
                                    _992 = lightPlace[_632].xyz;
                                    _993 = 1.0;
                                    _994 = lightPlace[_632].xyz;
                                }
                                vec3 _995 = _994 - pass_TEXCOORD0;
                                float _996 = dot(_995, _995);
                                float _998 = _996 / (lightPlace[_632].w * lightPlace[_632].w);
                                float _1001 = clamp(1.0 - (_998 * _998), 0.0, 1.0);
                                vec3 _1008 = (lightColor[_632].xyz * ((_1001 * _1001) / max(_996, max(lightAim[_632].w * lightAim[_632].w, 0.00999999977648258209228515625)))) * _993;
                                vec3 _1011 = _995 * inversesqrt(max(_996, 9.9999999747524270787835121154785e-07));
                                vec3 _1024;
                                if (_655 == 1)
                                {
                                    float _1021 = clamp((dot(-_1011, lightAim[_632].xyz) - lightSide[_632].x) * lightSide[_632].y, 0.0, 1.0);
                                    _1024 = _1008 * (_1021 * _1021);
                                }
                                else
                                {
                                    _1024 = _1008;
                                }
                                bool _1029;
                                if (lightAim[_632].w <= 0.0)
                                {
                                    _1029 = _655 != 3;
                                }
                                else
                                {
                                    _1029 = false;
                                }
                                if (_1029)
                                {
                                    float _1033 = clamp(dot(_511, _1011), 0.0, 1.0);
                                    vec3 _1035 = normalize(_1011 + _567);
                                    float _1037 = clamp(dot(_511, _1035), 0.0, 1.0);
                                    float _1040 = _594 * _594;
                                    float _1041 = _1040 * _1040;
                                    float _1045 = (((_1037 * _1041) - _1037) * _1037) + 1.0;
                                    float _1047 = _1040 / clamp(_1040, 0.0, 1.0);
                                    float _1053 = 1.0 - _1041;
                                    _1153 = (_1024 * _1033) * (_596 + ((_604 + ((vec3(clamp(50.0 * _604.y, 0.0, 1.0)) - _604) * pow(1.0 - clamp(dot(_567, _1035), 0.0, 1.0), 5.0))) * min((((_1041 / (_1045 * _1045)) * _1047) * _1047) * (0.5 / max((_1033 * sqrt(((_606 * _606) * _1053) + _1041)) + (_606 * sqrt(((_1033 * _1033) * _1053) + _1041)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                    break;
                                }
                                vec3 _1081 = _992 - pass_TEXCOORD0;
                                vec3 _1084 = (_945 * dot(_1081, _945)) - _1081;
                                vec3 _1091 = _1081 + (_1084 * clamp(lightAim[_632].w * inversesqrt(max(dot(_1084, _1084), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                                float _1093 = max(length(_1091), 0.001000000047497451305389404296875);
                                vec3 _1099 = _1091 / vec3(_1093);
                                float _1104 = clamp(dot(_511, _1099), 0.0, 1.0);
                                vec3 _1106 = normalize(_1099 + _567);
                                float _1108 = clamp(dot(_511, _1106), 0.0, 1.0);
                                float _1111 = _594 * _594;
                                float _1112 = _1111 * _1111;
                                float _1116 = (((_1108 * _1112) - _1108) * _1108) + 1.0;
                                float _1119 = _1111 / clamp(_1111 + clamp((lightAim[_632].w * 0.5) / _1093, 0.0, 1.0), 0.0, 1.0);
                                float _1125 = 1.0 - _1112;
                                _1153 = ((_1024 * clamp(dot(_511, _1011), 0.0, 1.0)) * _596) + ((_1024 * _1104) * ((_604 + ((vec3(clamp(50.0 * _604.y, 0.0, 1.0)) - _604) * pow(1.0 - clamp(dot(_567, _1106), 0.0, 1.0), 5.0))) * min((((_1112 / (_1116 * _1116)) * _1119) * _1119) * (0.5 / max((_1104 * sqrt(((_606 * _606) * _1125) + _1112)) + (_606 * sqrt(((_1104 * _1104) * _1125) + _1112)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                break;
                            } while(false);
                            _1155 = dot(_1153, vec3(0.333000004291534423828125));
                        }
                        else
                        {
                            _1155 = 0.0;
                        }
                        _631 = (_1155 > _627) ? _632 : _630;
                        _628 = max(_627, _1155);
                        _627 = _628;
                        _630 = _631;
                        _632++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                if (_630 < 0)
                {
                    _1169 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                _1169 = _178[(((int(lightColor[_630].w) >> 2) & 15) - 1) & 7];
                break;
            } while(false);
            _1251 = _1169 * _613;
            break;
        }
        default:
        {
            _1251 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875) * _613;
            break;
        }
    }
    finalColor = vec4(_1251, 1.0);
}
