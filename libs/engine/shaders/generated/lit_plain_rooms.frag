// Made from lit_plain_rooms.frag.hlsl by tools/build_shaders.py; edit that file instead. deadfed8ea2d7527
vec3 _199;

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
uniform vec4 cloudShadePlace;
uniform vec4 cloudShadeLook;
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
uniform sampler2D cloudShadeMap;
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
    vec4 _218 = texture(texture0, pass_TEXCOORD1);
    vec4 _222 = (_218 * colDiffuse) * pass_TEXCOORD2;
    vec3 _223 = _222.xyz;
    vec3 _228 = _223 * ((_223 * ((_223 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _233 = normalize(pass_TEXCOORD3);
    vec3 _237 = normalize(viewPos - pass_TEXCOORD0);
    float _250;
    if ((surfaceMaps & 1) != 0)
    {
        _250 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _250 = surfaceNumbers.x;
    }
    float _261;
    if ((surfaceMaps & 4) != 0)
    {
        _261 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _261 = surfaceNumbers.y;
    }
    float _271;
    if ((surfaceMaps & 8) != 0)
    {
        _271 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _271 = 1.0;
    }
    vec3 _323;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _286 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _287 = dFdx(pass_TEXCOORD0);
        vec2 _289 = dFdx(pass_TEXCOORD1);
        vec2 _290 = dFdy(pass_TEXCOORD1);
        vec3 _291 = cross(dFdy(pass_TEXCOORD0), _233);
        vec3 _292 = cross(_233, _287);
        vec3 _297 = (_291 * _289.x) + (_292 * _290.x);
        vec3 _302 = (_291 * _289.y) + (_292 * _290.y);
        float _311 = inversesqrt(max(max(dot(_297, _297), dot(_302, _302)), 9.9999996826552253889678874634872e-21)) * ((dot(_287, _291) < 0.0) ? (-1.0) : 1.0);
        _323 = normalize((((_297 * _311) * _286.x) - ((_302 * _311) * _286.y)) + (_233 * _286.z));
    }
    else
    {
        _323 = _233;
    }
    float _324 = clamp(_261, 0.07999999821186065673828125, 1.0);
    vec3 _325 = dFdx(_323);
    vec3 _326 = dFdy(_323);
    float _331 = _324 * _324;
    float _337 = sqrt(sqrt(clamp((_331 * _331) + min(0.25 * (dot(_325, _325) + dot(_326, _326)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _339 = _228 * (1.0 - _250);
    vec3 _341 = mix(vec3(0.039999999105930328369140625), _228, vec3(_250));
    vec3 _346 = normalize(sunDirection);
    float _347 = _337 * _337;
    float _348 = max(_347, 0.02999999932944774627685546875);
    vec3 _349 = _323 * _323;
    vec3 _373 = (((ambientCube[int(_323.x < 0.0)] * _349.x) + (ambientCube[(_323.y < 0.0) ? 3 : 2] * _349.y)) + (ambientCube[(_323.z < 0.0) ? 5 : 4] * _349.z)).xyz;
    float _421;
    vec3 _422;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _382 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _387 = _233 * _233;
        vec3 _415 = ((_382 * _382) * bakedRange) * clamp(_373 / max((((ambientCube[int(_233.x < 0.0)] * _387.x) + (ambientCube[(_233.y < 0.0) ? 3 : 2] * _387.y)) + (ambientCube[(_233.z < 0.0) ? 5 : 4] * _387.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _421 = clamp(dot(_415, vec3(0.333000004291534423828125)) / max(dot(_373, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _422 = _415;
    }
    else
    {
        _421 = 1.0;
        _422 = _373;
    }
    vec3 _424 = reflect(-_237, _323);
    vec4 _426 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _337) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _427 = _426.x;
    vec2 _437 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_427 * _427, exp2((-9.27999973297119140625) * max(dot(_323, _237), 0.001000000047497451305389404296875))) * _427) + _426.y)) + _426.zw;
    vec3 _645;
    do
    {
        vec3 _592;
        bool _593;
        int _451 = 0;
        for (;;)
        {
            bool _462;
            if (_451 < 4)
            {
                _462 = _451 < roomCount;
            }
            else
            {
                _462 = false;
            }
            if (_462)
            {
                bool _478;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_451].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _478 = all(lessThan(pass_TEXCOORD0, roomHigh[_451].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _478 = false;
                }
                if (_478)
                {
                    float _485 = _424.x;
                    float _492;
                    if (_485 < 0.0)
                    {
                        _492 = min(_485, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _492 = max(_485, 9.9999997473787516355514526367188e-06);
                    }
                    float _493 = _424.y;
                    float _500;
                    if (_493 < 0.0)
                    {
                        _500 = min(_493, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _500 = max(_493, 9.9999997473787516355514526367188e-06);
                    }
                    float _501 = _424.z;
                    float _508;
                    if (_501 < 0.0)
                    {
                        _508 = min(_501, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _508 = max(_501, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _509 = vec3(_492, _500, _508);
                    vec3 _517 = max((roomLow[_451].xyz - pass_TEXCOORD0) / _509, (roomHigh[_451].xyz - pass_TEXCOORD0) / _509);
                    vec3 _530 = normalize((pass_TEXCOORD0 + (_509 * max(min(_517.x, min(_517.y, _517.z)), 0.0))) - roomPlace[_451].xyz);
                    float _534 = exp2(-floor((clamp((_337 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _540 = reflectionSize * _534;
                    vec3 _550 = _530 / vec3((abs(_530.x) + abs(_530.y)) + abs(_530.z));
                    vec2 _568;
                    if (_550.y >= 0.0)
                    {
                        _568 = _550.xz;
                    }
                    else
                    {
                        _568 = (vec2(1.0) - abs(_550.zx)) * vec2((_550.x < 0.0) ? (-1.0) : 1.0, (_550.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _592 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _534), float(_451)) + ((((((_568 * 0.5) + vec2(0.5)) * (_540 - 2.0)) + vec2(1.0)) / vec2(_540)) * _534)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _421, clamp(_337 * 2.0, 0.0, 1.0));
                    _593 = true;
                    break;
                }
                _451++;
                continue;
            }
            else
            {
                _592 = _199;
                _593 = false;
                break;
            }
        }
        if (_593)
        {
            _645 = _592;
            break;
        }
        vec3 _643;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _602 = _424 * _424;
                _643 = (((ambientCube[int(_424.x < 0.0)] * _602.x) + (ambientCube[(_424.y < 0.0) ? 3 : 2] * _602.y)) + (ambientCube[(_424.z < 0.0) ? 5 : 4] * _602.z)).xyz;
                break;
            }
            float _631 = _424.y;
            _643 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_631, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _347, 0.0199999995529651641845703125 + _347, _631)));
            break;
        } while(false);
        _645 = _643 * _421;
        break;
    } while(false);
    vec3 _648 = ((_422 * _339) + (_645 * ((_341 * _437.x) + vec3(_437.y * clamp(50.0 * _341.y, 0.0, 1.0))))) * _271;
    vec3 _971;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _658 = normalize(_346 + _237);
        vec3 _659 = cross(_323, _658);
        float _661 = clamp(dot(_346, _658), 0.0, 1.0);
        float _664 = clamp(dot(_323, _658), 0.0, 1.0) * _348;
        float _668 = _348 / (dot(_659, _659) + (_664 * _664));
        float _920;
        do
        {
            vec3 _689 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _690 = dFdx(_689);
            vec3 _691 = dFdy(_689);
            if (shadowsEnabled == 0)
            {
                _920 = 0.0;
                break;
            }
            float _697 = dot(_233, _346);
            if (_697 <= 0.0)
            {
                _920 = 1.0;
                break;
            }
            float _701 = _689.z;
            if (_701 > 1.0)
            {
                _920 = 0.0;
                break;
            }
            float _708 = 1.0 - (20.0 * shadowTexel);
            vec2 _712 = _689.xy - vec2(0.5);
            vec2 _717 = abs((_712 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _721 = max(_717.x, _717.y) * 2.0;
            bool _728;
            if (_721 >= _708)
            {
                _728 = shadowCount > 1;
            }
            else
            {
                _728 = false;
            }
            int _729 = int(_728);
            bool _730 = false;
            bool _731 = true;
            float _747;
            if (!_728)
            {
                _747 = _721;
            }
            else
            {
                vec2 _742 = abs((_712 * shadowAreas[1].x) + shadowAreas[1].yz);
                _747 = max(_742.x, _742.y) * 2.0;
            }
            if (_747 >= _708)
            {
                _920 = 0.0;
                break;
            }
            float _756 = _690.x;
            float _757 = _691.y;
            float _759 = _690.y;
            float _760 = _691.x;
            float _763 = _690.z;
            float _765 = _691.z;
            vec3 _795 = vec3(_690.xy * shadowAreas[_729].x, _763);
            vec3 _800 = vec3(_691.xy * shadowAreas[_729].x, _765);
            int _803 = 0;
            int _804 = 0;
            float _810 = shadowTexel * 0.75;
            float _811 = _701 - ((shadowTexelDepth / shadowAreas[_729].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_697 * _697, 1.0)) / _697, ((length(vec2((_763 * _757) - (_759 * _765), (_756 * _765) - (_763 * _760))) / max(abs((_756 * _757) - (_759 * _760)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _817 = abs(_795.xy) + abs(_800.xy);
            float _821 = max(max(_817.x, _817.y), 1.0000000116860974230803549289703e-07);
            float _824 = min(1.0, (10.0 * shadowTexel) / _821);
            float _825 = 0.560000002384185791015625 * _824;
            vec3 _826 = _795 * _825;
            float _827 = 0.189999997615814208984375 * _824;
            vec3 _828 = _795 * _827;
            vec3 _829 = _800 * _825;
            vec3 _830 = _800 * _827;
            float _832 = shadowTexel * (-0.75);
            vec3 _834 = (_828 + _829) + vec3(_832, _832, 0.0);
            vec2 _838 = vec2(float(_729 - 2 * (_729 / 2)), 0.0) + vec3(((_712 * shadowAreas[_729].x) + vec2(0.5)) + shadowAreas[_729].yz, _811).xy;
            vec3 _851 = (_826 - _830) + vec3(_810, _832, 0.0);
            vec3 _865 = (_830 - _826) + vec3(_832, _810, 0.0);
            vec3 _879 = (vec3(_810, _810, 0.0) - _828) - _829;
            float _892 = 2.5 * shadowTexel;
            float _903 = clamp(((((((textureLod(shadowMap, vec3((_838 + _834.xy) * shadowSpace, _811 + min(_834.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_838 + _851.xy) * shadowSpace, _811 + min(_851.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_838 + _865.xy) * shadowSpace, _811 + min(_865.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_838 + _879.xy) * shadowSpace, _811 + min(_879.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _892 / clamp(1.5 * _821, shadowTexel * 0.3125, _892), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _904 = 2;
            int _905 = 1;
            float _919;
            if ((_728 ? 2 : 1) < shadowCount)
            {
                _919 = 1.0 - _903;
            }
            else
            {
                _919 = (1.0 - _903) * clamp((_708 - _747) * 8.3333339691162109375, 0.0, 1.0);
            }
            _920 = _919;
            break;
        } while(false);
        float _967;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _967 = 1.0;
                break;
            }
            vec2 _944 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _946 = abs(_944 - vec2(0.5));
            _967 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _944, 0.0).x, clamp((0.5 - max(_946.x, _946.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _971 = _648 + (((sunColor * clamp(dot(_323, _346), 0.0, 1.0)) * (_339 + (_341 * min((_668 * _668) / (max(_661 * _661, 0.100000001490116119384765625) * ((_348 * 4.0) + 2.0)), 64.0)))) * ((1.0 - _920) * _967));
    }
    else
    {
        _971 = _648;
    }
    vec3 _973;
    _973 = _971;
    vec3 _974;
    int _976 = 0;
    for (;;)
    {
        bool _986;
        if (_976 < 32)
        {
            _986 = _976 < lightCount;
        }
        else
        {
            _986 = false;
        }
        if (_986)
        {
            vec3 _991 = lightPlace[_976].xyz - pass_TEXCOORD0;
            float _992 = dot(_991, _991);
            float _995 = lightPlace[_976].w * lightPlace[_976].w;
            if (_992 < _995)
            {
                int _1006 = int(lightColor[_976].w);
                int _1007 = _1006 & 3;
                vec3 _1020;
                if (_1007 >= 2)
                {
                    _1020 = _991 + (lightSide[_976].xyz * clamp((-dot(_991, lightSide[_976].xyz)) / max(dot(lightSide[_976].xyz, lightSide[_976].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1020 = _991;
                }
                float _1021 = dot(_1020, _1020);
                vec3 _1024 = _1020 * inversesqrt(max(_1021, 9.9999999747524270787835121154785e-07));
                float _1025 = _992 / _995;
                float _1028 = clamp(1.0 - (_1025 * _1025), 0.0, 1.0);
                float _1034 = (_1028 * _1028) / max(_1021, max(lightAim[_976].w * lightAim[_976].w, 0.00999999977648258209228515625));
                float _1058;
                if (_1007 == 1)
                {
                    float _1046 = clamp((dot(-_1024, lightAim[_976].xyz) - lightSide[_976].x) * lightSide[_976].y, 0.0, 1.0);
                    _1058 = _1034 * (_1046 * _1046);
                }
                else
                {
                    float _1057;
                    if (_1007 == 2)
                    {
                        _1057 = _1034 * clamp(-dot(_1024, lightAim[_976].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1057 = _1034;
                    }
                    _1058 = _1057;
                }
                bvec3 _1061 = bvec3((_1006 & 64) != 0);
                vec3 _1069 = normalize(_1024 + _237);
                vec3 _1070 = cross(_323, _1069);
                float _1072 = clamp(dot(_1024, _1069), 0.0, 1.0);
                float _1075 = clamp(dot(_323, _1069), 0.0, 1.0) * _348;
                float _1079 = _348 / (dot(_1070, _1070) + (_1075 * _1075));
                _974 = _973 + ((min(lightColor[_976].xyz * _1058, vec3(1000.0)) * clamp(dot(_323, _1024), 0.0, 1.0)) * (vec3(_1061.x ? vec3(0.0).x : _339.x, _1061.y ? vec3(0.0).y : _339.y, _1061.z ? vec3(0.0).z : _339.z) + (_341 * min((_1079 * _1079) / (max(_1072 * _1072, 0.100000001490116119384765625) * ((_348 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _974 = _973;
            }
            _973 = _974;
            _976++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1111;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1104 = texture(texture5, pass_TEXCOORD1).xyz;
        _1111 = surfaceGlow.xyz * (_1104 * ((_1104 * ((_1104 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1111 = surfaceGlow.xyz;
    }
    vec3 _1115 = (_973 + _1111) * exposure;
    vec3 _1188;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1188 = _1115;
            break;
        }
        vec3 _1123 = pass_TEXCOORD0 - viewPos;
        float _1125 = max(length(_1123), 0.001000000047497451305389404296875);
        float _1127 = dot(_1123, sunDirection) / _1125;
        float _1130 = airAhead * airAhead;
        float _1136 = inversesqrt(max((1.0 + _1130) - ((2.0 * airAhead) * _1127), 9.9999997473787516355514526367188e-05));
        float _1165 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1168 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1169 = _1168 - _1165;
        float _1183;
        if (abs(_1169) > 0.001000000047497451305389404296875)
        {
            _1183 = (exp(-_1165) - exp(-_1168)) / _1169;
        }
        else
        {
            _1183 = exp(-_1165);
        }
        _1188 = mix(((airEven * (1.0 + (_1127 * _1127))) + (airForward * ((((1.0 - _1130) * _1136) * _1136) * _1136))) + airAround, _1115, exp((-airHides) * (_1125 * _1183)));
        break;
    } while(false);
    vec3 _1226;
    if (isUnbounded != 0)
    {
        _1226 = _1188;
    }
    else
    {
        vec3 _1225;
        do
        {
            float _1201 = max(_1188.x, max(_1188.y, _1188.z));
            if (_1201 < 0.7599999904632568359375)
            {
                _1225 = _1188;
                break;
            }
            float _1207 = 1.0 - (0.0576000027358531951904296875 / (_1201 + (-0.519999980926513671875)));
            _1225 = mix(mix(vec3(_1207), (_1188 * _1207) / vec3(_1201), vec3(1.0 / ((0.1500000059604644775390625 * (_1201 - _1207)) + 1.0))), mix(_1188, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1188, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1188)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1226 = _1225;
    }
    vec3 _1298;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1298 = _1226;
            break;
        }
        vec3 _1234 = pass_TEXCOORD0 - viewPos;
        vec2 _1235 = _1234.xz;
        float _1240 = sqrt(dot(_1235, _1235) * dot(sunDirection.xz, sunDirection.xz));
        float _1248;
        if (_1240 > 9.9999997473787516355514526367188e-05)
        {
            _1248 = clamp(dot(_1235, sunDirection.xz) / _1240, 0.0, 1.0);
        }
        else
        {
            _1248 = 0.0;
        }
        float _1275 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1278 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1279 = _1278 - _1275;
        float _1293;
        if (abs(_1279) > 0.001000000047497451305389404296875)
        {
            _1293 = (exp(-_1275) - exp(-_1278)) / _1279;
        }
        else
        {
            _1293 = exp(-_1275);
        }
        _1298 = mix(mix(fogColor, fogSunColor, vec3(_1248)) + (fogGlow * pow(clamp(dot(normalize(_1234), sunDirection), 0.0, 1.0), 12.0)), _1226, vec3(exp(((-fogThickness) * length(_1234)) * _1293)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1298, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _222.w);
}
