// Made from lit_shown_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 7a27a47efda90896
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
    vec3 _1249;
    switch (shownPart)
    {
        case 1:
        {
            _1249 = (_511 * 0.5) + vec3(0.5);
            break;
        }
        case 2:
        {
            _1249 = max((pow(max(_561, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0));
            break;
        }
        case 3:
        {
            _1249 = vec3(_594);
            break;
        }
        case 4:
        {
            _1249 = _602;
            break;
        }
        case 5:
        {
            vec3 _697;
            do
            {
                bool _637;
                if (dot(_511, normalize(sunDirection)) > 0.0)
                {
                    _637 = !any(greaterThan(sunColor, vec3(0.0)));
                }
                else
                {
                    _637 = true;
                }
                if (_637)
                {
                    _697 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                if (shadowsEnabled == 0)
                {
                    _697 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                vec3 _651 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
                float _655 = 1.0 - (32.0 * shadowTexel);
                int _657;
                _657 = -1;
                int _658;
                for (int _660 = 3; _660 >= 0; _657 = _658, _660--)
                {
                    bool _684;
                    if (_660 < shadowCount)
                    {
                        vec2 _678 = abs(((_651.xy - vec2(0.5)) * shadowAreas[_660].x) + shadowAreas[_660].yz);
                        _684 = (max(_678.x, _678.y) * 2.0) < _655;
                    }
                    else
                    {
                        _684 = false;
                    }
                    _658 = _684 ? _660 : _657;
                }
                int _687 = (_651.z > 1.0) ? (-1) : _657;
                vec3 _696;
                if (_687 < 0)
                {
                    _696 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                }
                else
                {
                    _696 = _178[(_687 * 2) & 7];
                }
                _697 = _696;
                break;
            } while(false);
            _1249 = _697 * _613;
            break;
        }
        default:
        {
            vec3 _1247;
            do
            {
                int _708;
                _708 = -1;
                float _706;
                int _709;
                float _705 = 9.9999997473787516355514526367188e-05;
                int _710 = 0;
                for (;;)
                {
                    bool _720;
                    if (_710 < 32)
                    {
                        _720 = _710 < lightCount;
                    }
                    else
                    {
                        _720 = false;
                    }
                    if (_720)
                    {
                        int _732 = int(lightColor[_710].w);
                        int _733 = _732 & 3;
                        float _1233;
                        if ((((_732 >> 2) & 15) - 1) >= 0)
                        {
                            vec3 _1231;
                            do
                            {
                                if (_733 == 2)
                                {
                                    vec3 _1006;
                                    do
                                    {
                                        vec3 _755 = lightPlace[_710].xyz - pass_TEXCOORD0;
                                        float _756 = dot(_755, lightAim[_710].xyz);
                                        float _758 = dot(_755, _755);
                                        bool _764;
                                        if ((-_756) > 0.0)
                                        {
                                            _764 = _758 > (lightPlace[_710].w * lightPlace[_710].w);
                                        }
                                        else
                                        {
                                            _764 = true;
                                        }
                                        if (_764)
                                        {
                                            _1006 = vec3(0.0);
                                            break;
                                        }
                                        vec3 _771 = normalize(cross(lightAim[_710].xyz, lightSide[_710].xyz)) * lightSide[_710].w;
                                        vec3 _772 = lightPlace[_710].xyz - lightSide[_710].xyz;
                                        vec3 _775 = normalize((_772 - _771) - pass_TEXCOORD0);
                                        vec3 _776 = lightPlace[_710].xyz + lightSide[_710].xyz;
                                        vec3 _779 = normalize((_776 - _771) - pass_TEXCOORD0);
                                        vec3 _782 = normalize((_776 + _771) - pass_TEXCOORD0);
                                        vec3 _785 = normalize((_772 + _771) - pass_TEXCOORD0);
                                        float _787 = dot(_775, _779);
                                        float _788 = abs(_787);
                                        float _796 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _788)) * _788)) / (3.41759395599365234375 + ((4.1616725921630859375 + _788) * _788));
                                        float _807;
                                        if (_787 > 0.0)
                                        {
                                            _807 = _796;
                                        }
                                        else
                                        {
                                            _807 = (0.5 * inversesqrt(max(1.0 - (_787 * _787), 1.0000000116860974230803549289703e-07))) - _796;
                                        }
                                        float _810 = dot(_779, _782);
                                        float _811 = abs(_810);
                                        float _819 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _811)) * _811)) / (3.41759395599365234375 + ((4.1616725921630859375 + _811) * _811));
                                        float _830;
                                        if (_810 > 0.0)
                                        {
                                            _830 = _819;
                                        }
                                        else
                                        {
                                            _830 = (0.5 * inversesqrt(max(1.0 - (_810 * _810), 1.0000000116860974230803549289703e-07))) - _819;
                                        }
                                        float _834 = dot(_782, _785);
                                        float _835 = abs(_834);
                                        float _843 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _835)) * _835)) / (3.41759395599365234375 + ((4.1616725921630859375 + _835) * _835));
                                        float _854;
                                        if (_834 > 0.0)
                                        {
                                            _854 = _843;
                                        }
                                        else
                                        {
                                            _854 = (0.5 * inversesqrt(max(1.0 - (_834 * _834), 1.0000000116860974230803549289703e-07))) - _843;
                                        }
                                        float _858 = dot(_785, _775);
                                        float _859 = abs(_858);
                                        float _867 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _859)) * _859)) / (3.41759395599365234375 + ((4.1616725921630859375 + _859) * _859));
                                        float _878;
                                        if (_858 > 0.0)
                                        {
                                            _878 = _867;
                                        }
                                        else
                                        {
                                            _878 = (0.5 * inversesqrt(max(1.0 - (_858 * _858), 1.0000000116860974230803549289703e-07))) - _867;
                                        }
                                        vec3 _880 = (((cross(_775, _779) * _807) + (cross(_779, _782) * _830)) + (cross(_782, _785) * _854)) + (cross(_785, _775) * _878);
                                        vec3 _887;
                                        if (dot(_880, _755) < 0.0)
                                        {
                                            _887 = -_880;
                                        }
                                        else
                                        {
                                            _887 = _880;
                                        }
                                        float _888 = length(_887);
                                        float _896 = _758 / (lightPlace[_710].w * lightPlace[_710].w);
                                        float _899 = clamp(1.0 - (_896 * _896), 0.0, 1.0);
                                        float _902 = (4.0 * length(lightSide[_710].xyz)) * lightSide[_710].w;
                                        vec3 _910 = reflect(-_567, _511);
                                        float _911 = dot(_910, lightAim[_710].xyz);
                                        float _918;
                                        if (_911 < (-0.001000000047497451305389404296875))
                                        {
                                            _918 = _756 / _911;
                                        }
                                        else
                                        {
                                            _918 = sqrt(_758);
                                        }
                                        vec3 _921 = (pass_TEXCOORD0 + (_910 * _918)) - lightPlace[_710].xyz;
                                        vec3 _936 = ((lightPlace[_710].xyz + (lightSide[_710].xyz * clamp(dot(_921, lightSide[_710].xyz) / max(dot(lightSide[_710].xyz, lightSide[_710].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_771 * clamp(dot(_921, _771) / max(dot(_771, _771), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                                        float _938 = max(length(_936), 0.001000000047497451305389404296875);
                                        vec3 _940 = vec3(_938);
                                        vec3 _948 = _936 / _940;
                                        float _955 = clamp(dot(_511, _948), 0.0, 1.0);
                                        vec3 _957 = normalize(_948 + _567);
                                        float _959 = clamp(dot(_511, _957), 0.0, 1.0);
                                        float _962 = _594 * _594;
                                        float _963 = _962 * _962;
                                        float _967 = (((_959 * _963) - _959) * _959) + 1.0;
                                        float _970 = _962 / clamp(_962 + clamp((sqrt(_902) * 0.25) / _938, 0.0, 1.0), 0.0, 1.0);
                                        float _976 = 1.0 - _963;
                                        vec3 _1004 = (((((_596 * lightColor[_710].xyz) * max(((_888 * _888) + dot(_511, _887)) / (_888 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_902, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_710].xyz * clamp(dot((-_936) / _940, lightAim[_710].xyz), 0.0, 1.0)) / vec3(max(_938 * _938, 0.00999999977648258209228515625))) * _955) * ((_604 + ((vec3(clamp(50.0 * _604.y, 0.0, 1.0)) - _604) * pow(1.0 - clamp(dot(_567, _957), 0.0, 1.0), 5.0))) * min((((_963 / (_967 * _967)) * _970) * _970) * (0.5 / max((_955 * sqrt(((_606 * _606) * _976) + _963)) + (_606 * sqrt(((_955 * _955) * _976) + _963)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _899;
                                        _1006 = _1004 * _899;
                                        break;
                                    } while(false);
                                    _1231 = _1006;
                                    break;
                                }
                                vec3 _1007 = lightPlace[_710].xyz - pass_TEXCOORD0;
                                float _1008 = dot(_1007, _1007);
                                bool _1009 = _733 == 3;
                                float _1016;
                                if (_1009)
                                {
                                    _1016 = max(length(lightSide[_710].xyz), 0.001000000047497451305389404296875);
                                }
                                else
                                {
                                    _1016 = 0.0;
                                }
                                float _1017 = lightPlace[_710].w + _1016;
                                if (_1008 > (_1017 * _1017))
                                {
                                    _1231 = vec3(0.0);
                                    break;
                                }
                                vec3 _1023 = reflect(-_567, _511);
                                vec3 _1070;
                                float _1071;
                                vec3 _1072;
                                if (_1009)
                                {
                                    vec3 _1028 = lightSide[_710].xyz / vec3(_1016);
                                    float _1029 = dot(_1007, _1028);
                                    float _1036 = max(sqrt(max(_1008 - (_1029 * _1029), 0.0)), max(lightAim[_710].w, 0.0500000007450580596923828125));
                                    vec3 _1040 = lightPlace[_710].xyz + (_1028 * clamp(-_1029, -_1016, _1016));
                                    vec3 _1041 = _1040 - pass_TEXCOORD0;
                                    float _1057 = dot(lightSide[_710].xyz, _1023);
                                    _1070 = lightPlace[_710].xyz + (lightSide[_710].xyz * clamp(((dot(_1023, _1007) * _1057) - dot(_1007, lightSide[_710].xyz)) / max(dot(lightSide[_710].xyz, lightSide[_710].xyz) - (_1057 * _1057), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                                    _1071 = ((atan((_1016 + _1029) / _1036) + atan((_1016 - _1029) / _1036)) / ((2.0 * _1016) * _1036)) * max(dot(_1041, _1041), max(lightAim[_710].w * lightAim[_710].w, 0.00999999977648258209228515625));
                                    _1072 = _1040;
                                }
                                else
                                {
                                    _1070 = lightPlace[_710].xyz;
                                    _1071 = 1.0;
                                    _1072 = lightPlace[_710].xyz;
                                }
                                vec3 _1073 = _1072 - pass_TEXCOORD0;
                                float _1074 = dot(_1073, _1073);
                                float _1076 = _1074 / (lightPlace[_710].w * lightPlace[_710].w);
                                float _1079 = clamp(1.0 - (_1076 * _1076), 0.0, 1.0);
                                vec3 _1086 = (lightColor[_710].xyz * ((_1079 * _1079) / max(_1074, max(lightAim[_710].w * lightAim[_710].w, 0.00999999977648258209228515625)))) * _1071;
                                vec3 _1089 = _1073 * inversesqrt(max(_1074, 9.9999999747524270787835121154785e-07));
                                vec3 _1102;
                                if (_733 == 1)
                                {
                                    float _1099 = clamp((dot(-_1089, lightAim[_710].xyz) - lightSide[_710].x) * lightSide[_710].y, 0.0, 1.0);
                                    _1102 = _1086 * (_1099 * _1099);
                                }
                                else
                                {
                                    _1102 = _1086;
                                }
                                bool _1107;
                                if (lightAim[_710].w <= 0.0)
                                {
                                    _1107 = _733 != 3;
                                }
                                else
                                {
                                    _1107 = false;
                                }
                                if (_1107)
                                {
                                    float _1111 = clamp(dot(_511, _1089), 0.0, 1.0);
                                    vec3 _1113 = normalize(_1089 + _567);
                                    float _1115 = clamp(dot(_511, _1113), 0.0, 1.0);
                                    float _1118 = _594 * _594;
                                    float _1119 = _1118 * _1118;
                                    float _1123 = (((_1115 * _1119) - _1115) * _1115) + 1.0;
                                    float _1125 = _1118 / clamp(_1118, 0.0, 1.0);
                                    float _1131 = 1.0 - _1119;
                                    _1231 = (_1102 * _1111) * (_596 + ((_604 + ((vec3(clamp(50.0 * _604.y, 0.0, 1.0)) - _604) * pow(1.0 - clamp(dot(_567, _1113), 0.0, 1.0), 5.0))) * min((((_1119 / (_1123 * _1123)) * _1125) * _1125) * (0.5 / max((_1111 * sqrt(((_606 * _606) * _1131) + _1119)) + (_606 * sqrt(((_1111 * _1111) * _1131) + _1119)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                    break;
                                }
                                vec3 _1159 = _1070 - pass_TEXCOORD0;
                                vec3 _1162 = (_1023 * dot(_1159, _1023)) - _1159;
                                vec3 _1169 = _1159 + (_1162 * clamp(lightAim[_710].w * inversesqrt(max(dot(_1162, _1162), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                                float _1171 = max(length(_1169), 0.001000000047497451305389404296875);
                                vec3 _1177 = _1169 / vec3(_1171);
                                float _1182 = clamp(dot(_511, _1177), 0.0, 1.0);
                                vec3 _1184 = normalize(_1177 + _567);
                                float _1186 = clamp(dot(_511, _1184), 0.0, 1.0);
                                float _1189 = _594 * _594;
                                float _1190 = _1189 * _1189;
                                float _1194 = (((_1186 * _1190) - _1186) * _1186) + 1.0;
                                float _1197 = _1189 / clamp(_1189 + clamp((lightAim[_710].w * 0.5) / _1171, 0.0, 1.0), 0.0, 1.0);
                                float _1203 = 1.0 - _1190;
                                _1231 = ((_1102 * clamp(dot(_511, _1089), 0.0, 1.0)) * _596) + ((_1102 * _1182) * ((_604 + ((vec3(clamp(50.0 * _604.y, 0.0, 1.0)) - _604) * pow(1.0 - clamp(dot(_567, _1184), 0.0, 1.0), 5.0))) * min((((_1190 / (_1194 * _1194)) * _1197) * _1197) * (0.5 / max((_1182 * sqrt(((_606 * _606) * _1203) + _1190)) + (_606 * sqrt(((_1182 * _1182) * _1203) + _1190)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                break;
                            } while(false);
                            _1233 = dot(_1231, vec3(0.333000004291534423828125));
                        }
                        else
                        {
                            _1233 = 0.0;
                        }
                        _709 = (_1233 > _705) ? _710 : _708;
                        _706 = max(_705, _1233);
                        _705 = _706;
                        _708 = _709;
                        _710++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                if (_708 < 0)
                {
                    _1247 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                _1247 = _178[(((int(lightColor[_708].w) >> 2) & 15) - 1) & 7];
                break;
            } while(false);
            _1249 = _1247 * _613;
            break;
        }
    }
    finalColor = vec4(_1249, 1.0);
}
