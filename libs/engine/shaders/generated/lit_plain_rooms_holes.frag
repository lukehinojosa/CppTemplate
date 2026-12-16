// Made from lit_plain_rooms_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 1a34baa0e1bc5887
vec3 _174;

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
uniform vec2 rayPad;
uniform int roomCount;
uniform float reflectionSize;
uniform vec2 roomPad;
uniform vec4 roomPlace[4];
uniform vec4 roomLow[4];
uniform vec4 roomHigh[4];
uniform vec4 lightShadowPlace[8];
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
uniform float openPad0;
uniform vec3 openLevel;
uniform float openPad1;
uniform vec3 openBelow;
uniform float openPad2;
uniform vec4 lightPlace[32];
uniform vec4 lightColor[32];
uniform vec4 lightAim[32];
uniform vec4 lightSide[32];

uniform sampler2D texture0;
uniform sampler2D texture1;
uniform sampler2D texture3;
uniform sampler2D texture4;
uniform sampler2D texture2;
uniform sampler2D bakedMap;
uniform sampler2D reflectionMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D texture5;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
in vec4 pass_TEXCOORD2;
in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _192 = texture(texture0, pass_TEXCOORD1);
    vec4 _196 = (_192 * colDiffuse) * pass_TEXCOORD2;
    float _197 = _196.w;
    if (_197 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _203 = _196.xyz;
    vec3 _208 = _203 * ((_203 * ((_203 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _213 = normalize(pass_TEXCOORD3);
    vec3 _217 = normalize(viewPos - pass_TEXCOORD0);
    float _230;
    if ((surfaceMaps & 1) != 0)
    {
        _230 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _230 = surfaceNumbers.x;
    }
    float _241;
    if ((surfaceMaps & 4) != 0)
    {
        _241 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _241 = surfaceNumbers.y;
    }
    float _251;
    if ((surfaceMaps & 8) != 0)
    {
        _251 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _251 = 1.0;
    }
    vec3 _303;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _266 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _267 = dFdx(pass_TEXCOORD0);
        vec2 _269 = dFdx(pass_TEXCOORD1);
        vec2 _270 = dFdy(pass_TEXCOORD1);
        vec3 _271 = cross(dFdy(pass_TEXCOORD0), _213);
        vec3 _272 = cross(_213, _267);
        vec3 _277 = (_271 * _269.x) + (_272 * _270.x);
        vec3 _282 = (_271 * _269.y) + (_272 * _270.y);
        float _291 = inversesqrt(max(max(dot(_277, _277), dot(_282, _282)), 9.9999996826552253889678874634872e-21)) * ((dot(_267, _271) < 0.0) ? (-1.0) : 1.0);
        _303 = normalize((((_277 * _291) * _266.x) - ((_282 * _291) * _266.y)) + (_213 * _266.z));
    }
    else
    {
        _303 = _213;
    }
    float _304 = clamp(_241, 0.07999999821186065673828125, 1.0);
    vec3 _305 = dFdx(_303);
    vec3 _306 = dFdy(_303);
    float _311 = _304 * _304;
    float _317 = sqrt(sqrt(clamp((_311 * _311) + min(0.25 * (dot(_305, _305) + dot(_306, _306)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _319 = _208 * (1.0 - _230);
    vec3 _321 = mix(vec3(0.039999999105930328369140625), _208, vec3(_230));
    vec3 _326 = normalize(sunDirection);
    float _327 = _317 * _317;
    float _328 = max(_327, 0.02999999932944774627685546875);
    vec3 _329 = _303 * _303;
    vec3 _353 = (((ambientCube[int(_303.x < 0.0)] * _329.x) + (ambientCube[(_303.y < 0.0) ? 3 : 2] * _329.y)) + (ambientCube[(_303.z < 0.0) ? 5 : 4] * _329.z)).xyz;
    float _401;
    vec3 _402;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _362 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _367 = _213 * _213;
        vec3 _395 = ((_362 * _362) * bakedRange) * clamp(_353 / max((((ambientCube[int(_213.x < 0.0)] * _367.x) + (ambientCube[(_213.y < 0.0) ? 3 : 2] * _367.y)) + (ambientCube[(_213.z < 0.0) ? 5 : 4] * _367.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _401 = clamp(dot(_395, vec3(0.333000004291534423828125)) / max(dot(_353, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _402 = _395;
    }
    else
    {
        _401 = 1.0;
        _402 = _353;
    }
    vec3 _404 = reflect(-_217, _303);
    vec4 _406 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _317) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _407 = _406.x;
    vec2 _417 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_407 * _407, exp2((-9.27999973297119140625) * max(dot(_303, _217), 0.001000000047497451305389404296875))) * _407) + _406.y)) + _406.zw;
    vec3 _626;
    do
    {
        vec3 _573;
        bool _574;
        int _431 = 0;
        for (;;)
        {
            bool _442;
            if (_431 < 4)
            {
                _442 = _431 < roomCount;
            }
            else
            {
                _442 = false;
            }
            if (_442)
            {
                bool _458;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_431].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _458 = all(lessThan(pass_TEXCOORD0, roomHigh[_431].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _458 = false;
                }
                if (_458)
                {
                    float _465 = _404.x;
                    float _472;
                    if (_465 < 0.0)
                    {
                        _472 = min(_465, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _472 = max(_465, 9.9999997473787516355514526367188e-06);
                    }
                    float _473 = _404.y;
                    float _480;
                    if (_473 < 0.0)
                    {
                        _480 = min(_473, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _480 = max(_473, 9.9999997473787516355514526367188e-06);
                    }
                    float _481 = _404.z;
                    float _488;
                    if (_481 < 0.0)
                    {
                        _488 = min(_481, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _488 = max(_481, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _489 = vec3(_472, _480, _488);
                    vec3 _497 = max((roomLow[_431].xyz - pass_TEXCOORD0) / _489, (roomHigh[_431].xyz - pass_TEXCOORD0) / _489);
                    vec3 _510 = normalize((pass_TEXCOORD0 + (_489 * max(min(_497.x, min(_497.y, _497.z)), 0.0))) - roomPlace[_431].xyz);
                    float _514 = exp2(-floor((clamp((_317 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _521 = reflectionSize * _514;
                    vec3 _531 = _510 / vec3((abs(_510.x) + abs(_510.y)) + abs(_510.z));
                    vec2 _549;
                    if (_531.y >= 0.0)
                    {
                        _549 = _531.xz;
                    }
                    else
                    {
                        _549 = (vec2(1.0) - abs(_531.zx)) * vec2((_531.x < 0.0) ? (-1.0) : 1.0, (_531.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _573 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _514), float(_431)) + ((((((_549 * 0.5) + vec2(0.5)) * (_521 - 2.0)) + vec2(1.0)) / vec2(_521)) * _514)) / vec2(2.0, float(roomCount)), 0.0).xyz * mix(1.0, _401, clamp(_317 * 2.0, 0.0, 1.0));
                    _574 = true;
                    break;
                }
                _431++;
                continue;
            }
            else
            {
                _573 = _174;
                _574 = false;
                break;
            }
        }
        if (_574)
        {
            _626 = _573;
            break;
        }
        vec3 _624;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _583 = _404 * _404;
                _624 = (((ambientCube[int(_404.x < 0.0)] * _583.x) + (ambientCube[(_404.y < 0.0) ? 3 : 2] * _583.y)) + (ambientCube[(_404.z < 0.0) ? 5 : 4] * _583.z)).xyz;
                break;
            }
            float _612 = _404.y;
            _624 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_612, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _327, 0.0199999995529651641845703125 + _327, _612)));
            break;
        } while(false);
        _626 = _624 * _401;
        break;
    } while(false);
    vec3 _629 = ((_402 * _319) + (_626 * ((_321 * _417.x) + vec3(_417.y * clamp(50.0 * _321.y, 0.0, 1.0))))) * _251;
    vec3 _806;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _639 = normalize(_326 + _217);
        vec3 _640 = cross(_303, _639);
        float _642 = clamp(dot(_326, _639), 0.0, 1.0);
        float _645 = clamp(dot(_303, _639), 0.0, 1.0) * _328;
        float _649 = _328 / (dot(_640, _640) + (_645 * _645));
        float _802;
        do
        {
            vec3 _670 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _671 = dFdx(_670);
            vec3 _672 = dFdy(_670);
            if (shadowsEnabled == 0)
            {
                _802 = 0.0;
                break;
            }
            float _678 = dot(_213, _326);
            if (_678 <= 0.0)
            {
                _802 = 1.0;
                break;
            }
            float _682 = _670.z;
            bool _689;
            if (_682 <= 1.0)
            {
                _689 = any(lessThan(_670.xy, vec2(0.0)));
            }
            else
            {
                _689 = true;
            }
            bool _696;
            if (!_689)
            {
                _696 = any(greaterThan(_670.xy, vec2(1.0)));
            }
            else
            {
                _696 = true;
            }
            if (_696)
            {
                _802 = 0.0;
                break;
            }
            float _710 = _682 - (shadowTexelDepth * (1.0 + (2.5 * min(sqrt(1.0 - min(_678 * _678, 1.0)) / _678, 8.0))));
            float _713 = shadowTexel * 0.75;
            vec2 _721 = abs(_671.xy) + abs(_672.xy);
            float _725 = max(max(_721.x, _721.y), 1.0000000116860974230803549289703e-07);
            float _728 = min(1.0, (10.0 * shadowTexel) / _725);
            float _729 = 0.560000002384185791015625 * _728;
            vec3 _730 = _671 * _729;
            float _731 = 0.189999997615814208984375 * _728;
            vec3 _732 = _671 * _731;
            vec3 _733 = _672 * _729;
            vec3 _734 = _672 * _731;
            float _736 = shadowTexel * (-0.75);
            vec3 _738 = (_732 + _733) + vec3(_736, _736, 0.0);
            vec2 _741 = vec3(_670.xy, _710).xy;
            vec3 _751 = (_730 - _734) + vec3(_713, _736, 0.0);
            vec3 _764 = (_734 - _730) + vec3(_736, _713, 0.0);
            vec3 _777 = (vec3(_713, _713, 0.0) - _732) - _733;
            float _789 = 2.5 * shadowTexel;
            _802 = 1.0 - clamp(((((((texture(shadowMap, vec3(_741 + _738.xy, _710 + min(_738.z, 0.0))) + texture(shadowMap, vec3(_741 + _751.xy, _710 + min(_751.z, 0.0)))) + texture(shadowMap, vec3(_741 + _764.xy, _710 + min(_764.z, 0.0)))) + texture(shadowMap, vec3(_741 + _777.xy, _710 + min(_777.z, 0.0)))) * 0.25) - 0.5) * mix(1.0, _789 / clamp(1.5 * _725, shadowTexel * 0.3125, _789), shadowSharpness)) + 0.5, 0.0, 1.0);
            break;
        } while(false);
        _806 = _629 + (((sunColor * clamp(dot(_303, _326), 0.0, 1.0)) * (_319 + (_321 * min((_649 * _649) / (max(_642 * _642, 0.100000001490116119384765625) * ((_328 * 4.0) + 2.0)), 64.0)))) * (1.0 - _802));
    }
    else
    {
        _806 = _629;
    }
    vec3 _808;
    _808 = _806;
    vec3 _809;
    int _811 = 0;
    for (;;)
    {
        bool _821;
        if (_811 < 32)
        {
            _821 = _811 < lightCount;
        }
        else
        {
            _821 = false;
        }
        if (_821)
        {
            vec3 _826 = lightPlace[_811].xyz - pass_TEXCOORD0;
            float _827 = dot(_826, _826);
            float _830 = lightPlace[_811].w * lightPlace[_811].w;
            if (_827 < _830)
            {
                int _841 = int(lightColor[_811].w);
                int _842 = _841 & 3;
                vec3 _855;
                if (_842 >= 2)
                {
                    _855 = _826 + (lightSide[_811].xyz * clamp((-dot(_826, lightSide[_811].xyz)) / max(dot(lightSide[_811].xyz, lightSide[_811].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _855 = _826;
                }
                float _856 = dot(_855, _855);
                vec3 _859 = _855 * inversesqrt(max(_856, 9.9999999747524270787835121154785e-07));
                float _860 = _827 / _830;
                float _863 = clamp(1.0 - (_860 * _860), 0.0, 1.0);
                float _869 = (_863 * _863) / max(_856, max(lightAim[_811].w * lightAim[_811].w, 0.00999999977648258209228515625));
                float _893;
                if (_842 == 1)
                {
                    float _881 = clamp((dot(-_859, lightAim[_811].xyz) - lightSide[_811].x) * lightSide[_811].y, 0.0, 1.0);
                    _893 = _869 * (_881 * _881);
                }
                else
                {
                    float _892;
                    if (_842 == 2)
                    {
                        _892 = _869 * clamp(-dot(_859, lightAim[_811].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _892 = _869;
                    }
                    _893 = _892;
                }
                bvec3 _896 = bvec3((_841 & 64) != 0);
                vec3 _904 = normalize(_859 + _217);
                vec3 _905 = cross(_303, _904);
                float _907 = clamp(dot(_859, _904), 0.0, 1.0);
                float _910 = clamp(dot(_303, _904), 0.0, 1.0) * _328;
                float _914 = _328 / (dot(_905, _905) + (_910 * _910));
                _809 = _808 + ((min(lightColor[_811].xyz * _893, vec3(1000.0)) * clamp(dot(_303, _859), 0.0, 1.0)) * (vec3(_896.x ? vec3(0.0).x : _319.x, _896.y ? vec3(0.0).y : _319.y, _896.z ? vec3(0.0).z : _319.z) + (_321 * min((_914 * _914) / (max(_907 * _907, 0.100000001490116119384765625) * ((_328 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _809 = _808;
            }
            _808 = _809;
            _811++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _946;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _939 = texture(texture5, pass_TEXCOORD1).xyz;
        _946 = surfaceGlow.xyz * (_939 * ((_939 * ((_939 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _946 = surfaceGlow.xyz;
    }
    vec3 _950 = (_808 + _946) * exposure;
    vec3 _988;
    if (isUnbounded != 0)
    {
        _988 = _950;
    }
    else
    {
        vec3 _987;
        do
        {
            float _963 = max(_950.x, max(_950.y, _950.z));
            if (_963 < 0.7599999904632568359375)
            {
                _987 = _950;
                break;
            }
            float _969 = 1.0 - (0.0576000027358531951904296875 / (_963 + (-0.519999980926513671875)));
            _987 = mix(mix(vec3(_969), (_950 * _969) / vec3(_963), vec3(1.0 / ((0.1500000059604644775390625 * (_963 - _969)) + 1.0))), mix(_950, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_950, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _950)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _988 = _987;
    }
    finalColor = vec4(max((pow(max(_988, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _197);
}
