// Made from lit_plain_rooms_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. b383a73ba0720e78
vec3 _187;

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
uniform int roomCount;
uniform float reflectionSize;
uniform float reflectionRows;
uniform int skyRow;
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
    vec4 _206 = texture(texture0, pass_TEXCOORD1);
    vec4 _210 = (_206 * colDiffuse) * pass_TEXCOORD2;
    float _211 = _210.w;
    if (_211 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _217 = _210.xyz;
    vec3 _222 = _217 * ((_217 * ((_217 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _227 = normalize(pass_TEXCOORD3);
    vec3 _231 = normalize(viewPos - pass_TEXCOORD0);
    float _244;
    if ((surfaceMaps & 1) != 0)
    {
        _244 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _244 = surfaceNumbers.x;
    }
    float _255;
    if ((surfaceMaps & 4) != 0)
    {
        _255 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _255 = surfaceNumbers.y;
    }
    float _265;
    if ((surfaceMaps & 8) != 0)
    {
        _265 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _265 = 1.0;
    }
    vec3 _317;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _280 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _281 = dFdx(pass_TEXCOORD0);
        vec2 _283 = dFdx(pass_TEXCOORD1);
        vec2 _284 = dFdy(pass_TEXCOORD1);
        vec3 _285 = cross(dFdy(pass_TEXCOORD0), _227);
        vec3 _286 = cross(_227, _281);
        vec3 _291 = (_285 * _283.x) + (_286 * _284.x);
        vec3 _296 = (_285 * _283.y) + (_286 * _284.y);
        float _305 = inversesqrt(max(max(dot(_291, _291), dot(_296, _296)), 9.9999996826552253889678874634872e-21)) * ((dot(_281, _285) < 0.0) ? (-1.0) : 1.0);
        _317 = normalize((((_291 * _305) * _280.x) - ((_296 * _305) * _280.y)) + (_227 * _280.z));
    }
    else
    {
        _317 = _227;
    }
    float _318 = clamp(_255, 0.07999999821186065673828125, 1.0);
    vec3 _319 = dFdx(_317);
    vec3 _320 = dFdy(_317);
    float _325 = _318 * _318;
    float _331 = sqrt(sqrt(clamp((_325 * _325) + min(0.25 * (dot(_319, _319) + dot(_320, _320)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _333 = _222 * (1.0 - _244);
    vec3 _335 = mix(vec3(0.039999999105930328369140625), _222, vec3(_244));
    vec3 _340 = normalize(sunDirection);
    float _341 = _331 * _331;
    float _342 = max(_341, 0.02999999932944774627685546875);
    vec3 _343 = _317 * _317;
    vec3 _367 = (((ambientCube[int(_317.x < 0.0)] * _343.x) + (ambientCube[(_317.y < 0.0) ? 3 : 2] * _343.y)) + (ambientCube[(_317.z < 0.0) ? 5 : 4] * _343.z)).xyz;
    float _415;
    vec3 _416;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _376 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _381 = _227 * _227;
        vec3 _409 = ((_376 * _376) * bakedRange) * clamp(_367 / max((((ambientCube[int(_227.x < 0.0)] * _381.x) + (ambientCube[(_227.y < 0.0) ? 3 : 2] * _381.y)) + (ambientCube[(_227.z < 0.0) ? 5 : 4] * _381.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _415 = clamp(dot(_409, vec3(0.333000004291534423828125)) / max(dot(_367, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _416 = _409;
    }
    else
    {
        _415 = 1.0;
        _416 = _367;
    }
    vec3 _418 = reflect(-_231, _317);
    vec4 _420 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _331) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _421 = _420.x;
    vec2 _431 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_421 * _421, exp2((-9.27999973297119140625) * max(dot(_317, _231), 0.001000000047497451305389404296875))) * _421) + _420.y)) + _420.zw;
    vec3 _639;
    do
    {
        vec3 _586;
        bool _587;
        int _445 = 0;
        for (;;)
        {
            bool _456;
            if (_445 < 4)
            {
                _456 = _445 < roomCount;
            }
            else
            {
                _456 = false;
            }
            if (_456)
            {
                bool _472;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_445].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _472 = all(lessThan(pass_TEXCOORD0, roomHigh[_445].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _472 = false;
                }
                if (_472)
                {
                    float _479 = _418.x;
                    float _486;
                    if (_479 < 0.0)
                    {
                        _486 = min(_479, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _486 = max(_479, 9.9999997473787516355514526367188e-06);
                    }
                    float _487 = _418.y;
                    float _494;
                    if (_487 < 0.0)
                    {
                        _494 = min(_487, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _494 = max(_487, 9.9999997473787516355514526367188e-06);
                    }
                    float _495 = _418.z;
                    float _502;
                    if (_495 < 0.0)
                    {
                        _502 = min(_495, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _502 = max(_495, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _503 = vec3(_486, _494, _502);
                    vec3 _511 = max((roomLow[_445].xyz - pass_TEXCOORD0) / _503, (roomHigh[_445].xyz - pass_TEXCOORD0) / _503);
                    vec3 _524 = normalize((pass_TEXCOORD0 + (_503 * max(min(_511.x, min(_511.y, _511.z)), 0.0))) - roomPlace[_445].xyz);
                    float _528 = exp2(-floor((clamp((_331 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _534 = reflectionSize * _528;
                    vec3 _544 = _524 / vec3((abs(_524.x) + abs(_524.y)) + abs(_524.z));
                    vec2 _562;
                    if (_544.y >= 0.0)
                    {
                        _562 = _544.xz;
                    }
                    else
                    {
                        _562 = (vec2(1.0) - abs(_544.zx)) * vec2((_544.x < 0.0) ? (-1.0) : 1.0, (_544.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _586 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _528), float(_445)) + ((((((_562 * 0.5) + vec2(0.5)) * (_534 - 2.0)) + vec2(1.0)) / vec2(_534)) * _528)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _415, clamp(_331 * 2.0, 0.0, 1.0));
                    _587 = true;
                    break;
                }
                _445++;
                continue;
            }
            else
            {
                _586 = _187;
                _587 = false;
                break;
            }
        }
        if (_587)
        {
            _639 = _586;
            break;
        }
        vec3 _637;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _596 = _418 * _418;
                _637 = (((ambientCube[int(_418.x < 0.0)] * _596.x) + (ambientCube[(_418.y < 0.0) ? 3 : 2] * _596.y)) + (ambientCube[(_418.z < 0.0) ? 5 : 4] * _596.z)).xyz;
                break;
            }
            float _625 = _418.y;
            _637 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_625, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _341, 0.0199999995529651641845703125 + _341, _625)));
            break;
        } while(false);
        _639 = _637 * _415;
        break;
    } while(false);
    vec3 _642 = ((_416 * _333) + (_639 * ((_335 * _431.x) + vec3(_431.y * clamp(50.0 * _335.y, 0.0, 1.0))))) * _265;
    vec3 _918;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _652 = normalize(_340 + _231);
        vec3 _653 = cross(_317, _652);
        float _655 = clamp(dot(_340, _652), 0.0, 1.0);
        float _658 = clamp(dot(_317, _652), 0.0, 1.0) * _342;
        float _662 = _342 / (dot(_653, _653) + (_658 * _658));
        float _914;
        do
        {
            vec3 _683 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _684 = dFdx(_683);
            vec3 _685 = dFdy(_683);
            if (shadowsEnabled == 0)
            {
                _914 = 0.0;
                break;
            }
            float _691 = dot(_227, _340);
            if (_691 <= 0.0)
            {
                _914 = 1.0;
                break;
            }
            float _695 = _683.z;
            if (_695 > 1.0)
            {
                _914 = 0.0;
                break;
            }
            float _702 = 1.0 - (20.0 * shadowTexel);
            vec2 _706 = _683.xy - vec2(0.5);
            vec2 _711 = abs((_706 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _715 = max(_711.x, _711.y) * 2.0;
            bool _722;
            if (_715 >= _702)
            {
                _722 = shadowCount > 1;
            }
            else
            {
                _722 = false;
            }
            int _723 = int(_722);
            bool _724 = false;
            bool _725 = true;
            float _741;
            if (!_722)
            {
                _741 = _715;
            }
            else
            {
                vec2 _736 = abs((_706 * shadowAreas[1].x) + shadowAreas[1].yz);
                _741 = max(_736.x, _736.y) * 2.0;
            }
            if (_741 >= _702)
            {
                _914 = 0.0;
                break;
            }
            float _750 = _684.x;
            float _751 = _685.y;
            float _753 = _684.y;
            float _754 = _685.x;
            float _757 = _684.z;
            float _759 = _685.z;
            vec3 _789 = vec3(_684.xy * shadowAreas[_723].x, _757);
            vec3 _794 = vec3(_685.xy * shadowAreas[_723].x, _759);
            int _797 = 0;
            int _798 = 0;
            float _804 = shadowTexel * 0.75;
            float _805 = _695 - ((shadowTexelDepth / shadowAreas[_723].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_691 * _691, 1.0)) / _691, ((length(vec2((_757 * _751) - (_753 * _759), (_750 * _759) - (_757 * _754))) / max(abs((_750 * _751) - (_753 * _754)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _811 = abs(_789.xy) + abs(_794.xy);
            float _815 = max(max(_811.x, _811.y), 1.0000000116860974230803549289703e-07);
            float _818 = min(1.0, (10.0 * shadowTexel) / _815);
            float _819 = 0.560000002384185791015625 * _818;
            vec3 _820 = _789 * _819;
            float _821 = 0.189999997615814208984375 * _818;
            vec3 _822 = _789 * _821;
            vec3 _823 = _794 * _819;
            vec3 _824 = _794 * _821;
            float _826 = shadowTexel * (-0.75);
            vec3 _828 = (_822 + _823) + vec3(_826, _826, 0.0);
            vec2 _832 = vec2(float(_723 - 2 * (_723 / 2)), 0.0) + vec3(((_706 * shadowAreas[_723].x) + vec2(0.5)) + shadowAreas[_723].yz, _805).xy;
            vec3 _845 = (_820 - _824) + vec3(_804, _826, 0.0);
            vec3 _859 = (_824 - _820) + vec3(_826, _804, 0.0);
            vec3 _873 = (vec3(_804, _804, 0.0) - _822) - _823;
            float _886 = 2.5 * shadowTexel;
            float _897 = clamp(((((((textureLod(shadowMap, vec3((_832 + _828.xy) * shadowSpace, _805 + min(_828.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_832 + _845.xy) * shadowSpace, _805 + min(_845.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_832 + _859.xy) * shadowSpace, _805 + min(_859.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_832 + _873.xy) * shadowSpace, _805 + min(_873.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _886 / clamp(1.5 * _815, shadowTexel * 0.3125, _886), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _898 = 2;
            int _899 = 1;
            float _913;
            if ((_722 ? 2 : 1) < shadowCount)
            {
                _913 = 1.0 - _897;
            }
            else
            {
                _913 = (1.0 - _897) * clamp((_702 - _741) * 8.3333339691162109375, 0.0, 1.0);
            }
            _914 = _913;
            break;
        } while(false);
        _918 = _642 + (((sunColor * clamp(dot(_317, _340), 0.0, 1.0)) * (_333 + (_335 * min((_662 * _662) / (max(_655 * _655, 0.100000001490116119384765625) * ((_342 * 4.0) + 2.0)), 64.0)))) * (1.0 - _914));
    }
    else
    {
        _918 = _642;
    }
    vec3 _920;
    _920 = _918;
    vec3 _921;
    int _923 = 0;
    for (;;)
    {
        bool _933;
        if (_923 < 32)
        {
            _933 = _923 < lightCount;
        }
        else
        {
            _933 = false;
        }
        if (_933)
        {
            vec3 _938 = lightPlace[_923].xyz - pass_TEXCOORD0;
            float _939 = dot(_938, _938);
            float _942 = lightPlace[_923].w * lightPlace[_923].w;
            if (_939 < _942)
            {
                int _953 = int(lightColor[_923].w);
                int _954 = _953 & 3;
                vec3 _967;
                if (_954 >= 2)
                {
                    _967 = _938 + (lightSide[_923].xyz * clamp((-dot(_938, lightSide[_923].xyz)) / max(dot(lightSide[_923].xyz, lightSide[_923].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _967 = _938;
                }
                float _968 = dot(_967, _967);
                vec3 _971 = _967 * inversesqrt(max(_968, 9.9999999747524270787835121154785e-07));
                float _972 = _939 / _942;
                float _975 = clamp(1.0 - (_972 * _972), 0.0, 1.0);
                float _981 = (_975 * _975) / max(_968, max(lightAim[_923].w * lightAim[_923].w, 0.00999999977648258209228515625));
                float _1005;
                if (_954 == 1)
                {
                    float _993 = clamp((dot(-_971, lightAim[_923].xyz) - lightSide[_923].x) * lightSide[_923].y, 0.0, 1.0);
                    _1005 = _981 * (_993 * _993);
                }
                else
                {
                    float _1004;
                    if (_954 == 2)
                    {
                        _1004 = _981 * clamp(-dot(_971, lightAim[_923].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1004 = _981;
                    }
                    _1005 = _1004;
                }
                bvec3 _1008 = bvec3((_953 & 64) != 0);
                vec3 _1016 = normalize(_971 + _231);
                vec3 _1017 = cross(_317, _1016);
                float _1019 = clamp(dot(_971, _1016), 0.0, 1.0);
                float _1022 = clamp(dot(_317, _1016), 0.0, 1.0) * _342;
                float _1026 = _342 / (dot(_1017, _1017) + (_1022 * _1022));
                _921 = _920 + ((min(lightColor[_923].xyz * _1005, vec3(1000.0)) * clamp(dot(_317, _971), 0.0, 1.0)) * (vec3(_1008.x ? vec3(0.0).x : _333.x, _1008.y ? vec3(0.0).y : _333.y, _1008.z ? vec3(0.0).z : _333.z) + (_335 * min((_1026 * _1026) / (max(_1019 * _1019, 0.100000001490116119384765625) * ((_342 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _921 = _920;
            }
            _920 = _921;
            _923++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1058;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1051 = texture(texture5, pass_TEXCOORD1).xyz;
        _1058 = surfaceGlow.xyz * (_1051 * ((_1051 * ((_1051 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1058 = surfaceGlow.xyz;
    }
    vec3 _1062 = (_920 + _1058) * exposure;
    vec3 _1100;
    if (isUnbounded != 0)
    {
        _1100 = _1062;
    }
    else
    {
        vec3 _1099;
        do
        {
            float _1075 = max(_1062.x, max(_1062.y, _1062.z));
            if (_1075 < 0.7599999904632568359375)
            {
                _1099 = _1062;
                break;
            }
            float _1081 = 1.0 - (0.0576000027358531951904296875 / (_1075 + (-0.519999980926513671875)));
            _1099 = mix(mix(vec3(_1081), (_1062 * _1081) / vec3(_1075), vec3(1.0 / ((0.1500000059604644775390625 * (_1075 - _1081)) + 1.0))), mix(_1062, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1062, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1062)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1100 = _1099;
    }
    vec3 _1172;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1172 = _1100;
            break;
        }
        vec3 _1108 = pass_TEXCOORD0 - viewPos;
        vec2 _1109 = _1108.xz;
        float _1114 = sqrt(dot(_1109, _1109) * dot(sunDirection.xz, sunDirection.xz));
        float _1122;
        if (_1114 > 9.9999997473787516355514526367188e-05)
        {
            _1122 = clamp(dot(_1109, sunDirection.xz) / _1114, 0.0, 1.0);
        }
        else
        {
            _1122 = 0.0;
        }
        float _1144 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1149 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1150 = _1149 - _1144;
        float _1164;
        if (abs(_1150) > 0.001000000047497451305389404296875)
        {
            _1164 = (exp(-_1144) - exp(-_1149)) / _1150;
        }
        else
        {
            _1164 = exp(-_1144);
        }
        _1172 = mix(mix(fogColor, fogSunColor, vec3(_1122)) + (fogGlow * pow(clamp(dot(normalize(_1108), sunDirection), 0.0, 1.0), 12.0)), _1100, vec3(exp(((-fogThickness) * length(_1108)) * _1164)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1172, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _211);
}
