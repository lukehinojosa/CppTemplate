// Made from lit_plain_rooms.frag.hlsl by tools/build_shaders.py; edit that file instead. 78a543b5aa73c9cb
vec3 _194;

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
    vec4 _213 = texture(texture0, pass_TEXCOORD1);
    vec4 _217 = (_213 * colDiffuse) * pass_TEXCOORD2;
    vec3 _218 = _217.xyz;
    vec3 _223 = _218 * ((_218 * ((_218 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _228 = normalize(pass_TEXCOORD3);
    vec3 _232 = normalize(viewPos - pass_TEXCOORD0);
    float _245;
    if ((surfaceMaps & 1) != 0)
    {
        _245 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _245 = surfaceNumbers.x;
    }
    float _256;
    if ((surfaceMaps & 4) != 0)
    {
        _256 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _256 = surfaceNumbers.y;
    }
    float _266;
    if ((surfaceMaps & 8) != 0)
    {
        _266 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _266 = 1.0;
    }
    vec3 _318;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _281 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _282 = dFdx(pass_TEXCOORD0);
        vec2 _284 = dFdx(pass_TEXCOORD1);
        vec2 _285 = dFdy(pass_TEXCOORD1);
        vec3 _286 = cross(dFdy(pass_TEXCOORD0), _228);
        vec3 _287 = cross(_228, _282);
        vec3 _292 = (_286 * _284.x) + (_287 * _285.x);
        vec3 _297 = (_286 * _284.y) + (_287 * _285.y);
        float _306 = inversesqrt(max(max(dot(_292, _292), dot(_297, _297)), 9.9999996826552253889678874634872e-21)) * ((dot(_282, _286) < 0.0) ? (-1.0) : 1.0);
        _318 = normalize((((_292 * _306) * _281.x) - ((_297 * _306) * _281.y)) + (_228 * _281.z));
    }
    else
    {
        _318 = _228;
    }
    float _319 = clamp(_256, 0.07999999821186065673828125, 1.0);
    vec3 _320 = dFdx(_318);
    vec3 _321 = dFdy(_318);
    float _326 = _319 * _319;
    float _332 = sqrt(sqrt(clamp((_326 * _326) + min(0.25 * (dot(_320, _320) + dot(_321, _321)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _334 = _223 * (1.0 - _245);
    vec3 _336 = mix(vec3(0.039999999105930328369140625), _223, vec3(_245));
    vec3 _341 = normalize(sunDirection);
    float _342 = _332 * _332;
    float _343 = max(_342, 0.02999999932944774627685546875);
    vec3 _344 = _318 * _318;
    vec3 _368 = (((ambientCube[int(_318.x < 0.0)] * _344.x) + (ambientCube[(_318.y < 0.0) ? 3 : 2] * _344.y)) + (ambientCube[(_318.z < 0.0) ? 5 : 4] * _344.z)).xyz;
    float _416;
    vec3 _417;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _377 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _382 = _228 * _228;
        vec3 _410 = ((_377 * _377) * bakedRange) * clamp(_368 / max((((ambientCube[int(_228.x < 0.0)] * _382.x) + (ambientCube[(_228.y < 0.0) ? 3 : 2] * _382.y)) + (ambientCube[(_228.z < 0.0) ? 5 : 4] * _382.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _416 = clamp(dot(_410, vec3(0.333000004291534423828125)) / max(dot(_368, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _417 = _410;
    }
    else
    {
        _416 = 1.0;
        _417 = _368;
    }
    vec3 _419 = reflect(-_232, _318);
    vec4 _421 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _332) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _422 = _421.x;
    vec2 _432 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_422 * _422, exp2((-9.27999973297119140625) * max(dot(_318, _232), 0.001000000047497451305389404296875))) * _422) + _421.y)) + _421.zw;
    vec3 _640;
    do
    {
        vec3 _587;
        bool _588;
        int _446 = 0;
        for (;;)
        {
            bool _457;
            if (_446 < 4)
            {
                _457 = _446 < roomCount;
            }
            else
            {
                _457 = false;
            }
            if (_457)
            {
                bool _473;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_446].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _473 = all(lessThan(pass_TEXCOORD0, roomHigh[_446].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _473 = false;
                }
                if (_473)
                {
                    float _480 = _419.x;
                    float _487;
                    if (_480 < 0.0)
                    {
                        _487 = min(_480, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _487 = max(_480, 9.9999997473787516355514526367188e-06);
                    }
                    float _488 = _419.y;
                    float _495;
                    if (_488 < 0.0)
                    {
                        _495 = min(_488, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _495 = max(_488, 9.9999997473787516355514526367188e-06);
                    }
                    float _496 = _419.z;
                    float _503;
                    if (_496 < 0.0)
                    {
                        _503 = min(_496, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _503 = max(_496, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _504 = vec3(_487, _495, _503);
                    vec3 _512 = max((roomLow[_446].xyz - pass_TEXCOORD0) / _504, (roomHigh[_446].xyz - pass_TEXCOORD0) / _504);
                    vec3 _525 = normalize((pass_TEXCOORD0 + (_504 * max(min(_512.x, min(_512.y, _512.z)), 0.0))) - roomPlace[_446].xyz);
                    float _529 = exp2(-floor((clamp((_332 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _535 = reflectionSize * _529;
                    vec3 _545 = _525 / vec3((abs(_525.x) + abs(_525.y)) + abs(_525.z));
                    vec2 _563;
                    if (_545.y >= 0.0)
                    {
                        _563 = _545.xz;
                    }
                    else
                    {
                        _563 = (vec2(1.0) - abs(_545.zx)) * vec2((_545.x < 0.0) ? (-1.0) : 1.0, (_545.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _587 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _529), float(_446)) + ((((((_563 * 0.5) + vec2(0.5)) * (_535 - 2.0)) + vec2(1.0)) / vec2(_535)) * _529)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _416, clamp(_332 * 2.0, 0.0, 1.0));
                    _588 = true;
                    break;
                }
                _446++;
                continue;
            }
            else
            {
                _587 = _194;
                _588 = false;
                break;
            }
        }
        if (_588)
        {
            _640 = _587;
            break;
        }
        vec3 _638;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _597 = _419 * _419;
                _638 = (((ambientCube[int(_419.x < 0.0)] * _597.x) + (ambientCube[(_419.y < 0.0) ? 3 : 2] * _597.y)) + (ambientCube[(_419.z < 0.0) ? 5 : 4] * _597.z)).xyz;
                break;
            }
            float _626 = _419.y;
            _638 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_626, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _342, 0.0199999995529651641845703125 + _342, _626)));
            break;
        } while(false);
        _640 = _638 * _416;
        break;
    } while(false);
    vec3 _643 = ((_417 * _334) + (_640 * ((_336 * _432.x) + vec3(_432.y * clamp(50.0 * _336.y, 0.0, 1.0))))) * _266;
    vec3 _919;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _653 = normalize(_341 + _232);
        vec3 _654 = cross(_318, _653);
        float _656 = clamp(dot(_341, _653), 0.0, 1.0);
        float _659 = clamp(dot(_318, _653), 0.0, 1.0) * _343;
        float _663 = _343 / (dot(_654, _654) + (_659 * _659));
        float _915;
        do
        {
            vec3 _684 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _685 = dFdx(_684);
            vec3 _686 = dFdy(_684);
            if (shadowsEnabled == 0)
            {
                _915 = 0.0;
                break;
            }
            float _692 = dot(_228, _341);
            if (_692 <= 0.0)
            {
                _915 = 1.0;
                break;
            }
            float _696 = _684.z;
            if (_696 > 1.0)
            {
                _915 = 0.0;
                break;
            }
            float _703 = 1.0 - (20.0 * shadowTexel);
            vec2 _707 = _684.xy - vec2(0.5);
            vec2 _712 = abs((_707 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _716 = max(_712.x, _712.y) * 2.0;
            bool _723;
            if (_716 >= _703)
            {
                _723 = shadowCount > 1;
            }
            else
            {
                _723 = false;
            }
            int _724 = int(_723);
            bool _725 = false;
            bool _726 = true;
            float _742;
            if (!_723)
            {
                _742 = _716;
            }
            else
            {
                vec2 _737 = abs((_707 * shadowAreas[1].x) + shadowAreas[1].yz);
                _742 = max(_737.x, _737.y) * 2.0;
            }
            if (_742 >= _703)
            {
                _915 = 0.0;
                break;
            }
            float _751 = _685.x;
            float _752 = _686.y;
            float _754 = _685.y;
            float _755 = _686.x;
            float _758 = _685.z;
            float _760 = _686.z;
            vec3 _790 = vec3(_685.xy * shadowAreas[_724].x, _758);
            vec3 _795 = vec3(_686.xy * shadowAreas[_724].x, _760);
            int _798 = 0;
            int _799 = 0;
            float _805 = shadowTexel * 0.75;
            float _806 = _696 - ((shadowTexelDepth / shadowAreas[_724].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_692 * _692, 1.0)) / _692, ((length(vec2((_758 * _752) - (_754 * _760), (_751 * _760) - (_758 * _755))) / max(abs((_751 * _752) - (_754 * _755)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _812 = abs(_790.xy) + abs(_795.xy);
            float _816 = max(max(_812.x, _812.y), 1.0000000116860974230803549289703e-07);
            float _819 = min(1.0, (10.0 * shadowTexel) / _816);
            float _820 = 0.560000002384185791015625 * _819;
            vec3 _821 = _790 * _820;
            float _822 = 0.189999997615814208984375 * _819;
            vec3 _823 = _790 * _822;
            vec3 _824 = _795 * _820;
            vec3 _825 = _795 * _822;
            float _827 = shadowTexel * (-0.75);
            vec3 _829 = (_823 + _824) + vec3(_827, _827, 0.0);
            vec2 _833 = vec2(float(_724 - 2 * (_724 / 2)), 0.0) + vec3(((_707 * shadowAreas[_724].x) + vec2(0.5)) + shadowAreas[_724].yz, _806).xy;
            vec3 _846 = (_821 - _825) + vec3(_805, _827, 0.0);
            vec3 _860 = (_825 - _821) + vec3(_827, _805, 0.0);
            vec3 _874 = (vec3(_805, _805, 0.0) - _823) - _824;
            float _887 = 2.5 * shadowTexel;
            float _898 = clamp(((((((textureLod(shadowMap, vec3((_833 + _829.xy) * shadowSpace, _806 + min(_829.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_833 + _846.xy) * shadowSpace, _806 + min(_846.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_833 + _860.xy) * shadowSpace, _806 + min(_860.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_833 + _874.xy) * shadowSpace, _806 + min(_874.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _887 / clamp(1.5 * _816, shadowTexel * 0.3125, _887), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _899 = 2;
            int _900 = 1;
            float _914;
            if ((_723 ? 2 : 1) < shadowCount)
            {
                _914 = 1.0 - _898;
            }
            else
            {
                _914 = (1.0 - _898) * clamp((_703 - _742) * 8.3333339691162109375, 0.0, 1.0);
            }
            _915 = _914;
            break;
        } while(false);
        _919 = _643 + (((sunColor * clamp(dot(_318, _341), 0.0, 1.0)) * (_334 + (_336 * min((_663 * _663) / (max(_656 * _656, 0.100000001490116119384765625) * ((_343 * 4.0) + 2.0)), 64.0)))) * (1.0 - _915));
    }
    else
    {
        _919 = _643;
    }
    vec3 _921;
    _921 = _919;
    vec3 _922;
    int _924 = 0;
    for (;;)
    {
        bool _934;
        if (_924 < 32)
        {
            _934 = _924 < lightCount;
        }
        else
        {
            _934 = false;
        }
        if (_934)
        {
            vec3 _939 = lightPlace[_924].xyz - pass_TEXCOORD0;
            float _940 = dot(_939, _939);
            float _943 = lightPlace[_924].w * lightPlace[_924].w;
            if (_940 < _943)
            {
                int _954 = int(lightColor[_924].w);
                int _955 = _954 & 3;
                vec3 _968;
                if (_955 >= 2)
                {
                    _968 = _939 + (lightSide[_924].xyz * clamp((-dot(_939, lightSide[_924].xyz)) / max(dot(lightSide[_924].xyz, lightSide[_924].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _968 = _939;
                }
                float _969 = dot(_968, _968);
                vec3 _972 = _968 * inversesqrt(max(_969, 9.9999999747524270787835121154785e-07));
                float _973 = _940 / _943;
                float _976 = clamp(1.0 - (_973 * _973), 0.0, 1.0);
                float _982 = (_976 * _976) / max(_969, max(lightAim[_924].w * lightAim[_924].w, 0.00999999977648258209228515625));
                float _1006;
                if (_955 == 1)
                {
                    float _994 = clamp((dot(-_972, lightAim[_924].xyz) - lightSide[_924].x) * lightSide[_924].y, 0.0, 1.0);
                    _1006 = _982 * (_994 * _994);
                }
                else
                {
                    float _1005;
                    if (_955 == 2)
                    {
                        _1005 = _982 * clamp(-dot(_972, lightAim[_924].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1005 = _982;
                    }
                    _1006 = _1005;
                }
                bvec3 _1009 = bvec3((_954 & 64) != 0);
                vec3 _1017 = normalize(_972 + _232);
                vec3 _1018 = cross(_318, _1017);
                float _1020 = clamp(dot(_972, _1017), 0.0, 1.0);
                float _1023 = clamp(dot(_318, _1017), 0.0, 1.0) * _343;
                float _1027 = _343 / (dot(_1018, _1018) + (_1023 * _1023));
                _922 = _921 + ((min(lightColor[_924].xyz * _1006, vec3(1000.0)) * clamp(dot(_318, _972), 0.0, 1.0)) * (vec3(_1009.x ? vec3(0.0).x : _334.x, _1009.y ? vec3(0.0).y : _334.y, _1009.z ? vec3(0.0).z : _334.z) + (_336 * min((_1027 * _1027) / (max(_1020 * _1020, 0.100000001490116119384765625) * ((_343 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _922 = _921;
            }
            _921 = _922;
            _924++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1059;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1052 = texture(texture5, pass_TEXCOORD1).xyz;
        _1059 = surfaceGlow.xyz * (_1052 * ((_1052 * ((_1052 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1059 = surfaceGlow.xyz;
    }
    vec3 _1063 = (_921 + _1059) * exposure;
    vec3 _1136;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1136 = _1063;
            break;
        }
        vec3 _1071 = pass_TEXCOORD0 - viewPos;
        float _1073 = max(length(_1071), 0.001000000047497451305389404296875);
        float _1075 = dot(_1071, sunDirection) / _1073;
        float _1078 = airAhead * airAhead;
        float _1084 = inversesqrt(max((1.0 + _1078) - ((2.0 * airAhead) * _1075), 9.9999997473787516355514526367188e-05));
        float _1113 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1116 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1117 = _1116 - _1113;
        float _1131;
        if (abs(_1117) > 0.001000000047497451305389404296875)
        {
            _1131 = (exp(-_1113) - exp(-_1116)) / _1117;
        }
        else
        {
            _1131 = exp(-_1113);
        }
        _1136 = mix(((airEven * (1.0 + (_1075 * _1075))) + (airForward * ((((1.0 - _1078) * _1084) * _1084) * _1084))) + airAround, _1063, exp((-airHides) * (_1073 * _1131)));
        break;
    } while(false);
    vec3 _1174;
    if (isUnbounded != 0)
    {
        _1174 = _1136;
    }
    else
    {
        vec3 _1173;
        do
        {
            float _1149 = max(_1136.x, max(_1136.y, _1136.z));
            if (_1149 < 0.7599999904632568359375)
            {
                _1173 = _1136;
                break;
            }
            float _1155 = 1.0 - (0.0576000027358531951904296875 / (_1149 + (-0.519999980926513671875)));
            _1173 = mix(mix(vec3(_1155), (_1136 * _1155) / vec3(_1149), vec3(1.0 / ((0.1500000059604644775390625 * (_1149 - _1155)) + 1.0))), mix(_1136, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1136, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1136)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1174 = _1173;
    }
    vec3 _1246;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1246 = _1174;
            break;
        }
        vec3 _1182 = pass_TEXCOORD0 - viewPos;
        vec2 _1183 = _1182.xz;
        float _1188 = sqrt(dot(_1183, _1183) * dot(sunDirection.xz, sunDirection.xz));
        float _1196;
        if (_1188 > 9.9999997473787516355514526367188e-05)
        {
            _1196 = clamp(dot(_1183, sunDirection.xz) / _1188, 0.0, 1.0);
        }
        else
        {
            _1196 = 0.0;
        }
        float _1223 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1226 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1227 = _1226 - _1223;
        float _1241;
        if (abs(_1227) > 0.001000000047497451305389404296875)
        {
            _1241 = (exp(-_1223) - exp(-_1226)) / _1227;
        }
        else
        {
            _1241 = exp(-_1223);
        }
        _1246 = mix(mix(fogColor, fogSunColor, vec3(_1196)) + (fogGlow * pow(clamp(dot(normalize(_1182), sunDirection), 0.0, 1.0), 12.0)), _1174, vec3(exp(((-fogThickness) * length(_1182)) * _1241)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1246, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _217.w);
}
