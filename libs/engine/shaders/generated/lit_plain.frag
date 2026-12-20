// Made from lit_plain.frag.hlsl by tools/build_shaders.py; edit that file instead. 0d21c2c1c0272b35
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
uniform sampler2D texture4;
uniform sampler2D texture2;
uniform sampler2D bakedMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2D texture5;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
INSIDE in vec4 pass_TEXCOORD2;
INSIDE in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _204 = texture(texture0, pass_TEXCOORD1);
    vec4 _209 = (_204 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _210 = _209.xyz;
    vec3 _215 = _210 * ((_210 * ((_210 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _220 = normalize(pass_TEXCOORD3);
    vec3 _224 = normalize(viewPos - pass_TEXCOORD0);
    float _237;
    if ((surfaceMaps & 1) != 0)
    {
        _237 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _237 = surfaceNumbers.x;
    }
    float _248;
    if ((surfaceMaps & 4) != 0)
    {
        _248 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _248 = surfaceNumbers.y;
    }
    float _258;
    if ((surfaceMaps & 8) != 0)
    {
        _258 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _258 = 1.0;
    }
    vec3 _310;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _273 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _274 = dFdx(pass_TEXCOORD0);
        vec2 _276 = dFdx(pass_TEXCOORD1);
        vec2 _277 = dFdy(pass_TEXCOORD1);
        vec3 _278 = cross(dFdy(pass_TEXCOORD0), _220);
        vec3 _279 = cross(_220, _274);
        vec3 _284 = (_278 * _276.x) + (_279 * _277.x);
        vec3 _289 = (_278 * _276.y) + (_279 * _277.y);
        float _298 = inversesqrt(max(max(dot(_284, _284), dot(_289, _289)), 9.9999996826552253889678874634872e-21)) * ((dot(_274, _278) < 0.0) ? (-1.0) : 1.0);
        _310 = normalize((((_284 * _298) * _273.x) - ((_289 * _298) * _273.y)) + (_220 * _273.z));
    }
    else
    {
        _310 = _220;
    }
    float _311 = clamp(_248, 0.07999999821186065673828125, 1.0);
    vec3 _312 = dFdx(_310);
    vec3 _313 = dFdy(_310);
    float _318 = _311 * _311;
    float _324 = sqrt(sqrt(clamp((_318 * _318) + min(0.25 * (dot(_312, _312) + dot(_313, _313)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _326 = _215 * (1.0 - _237);
    vec3 _328 = mix(vec3(0.039999999105930328369140625), _215, vec3(_237));
    vec3 _333 = normalize(sunDirection);
    float _334 = _324 * _324;
    float _335 = max(_334, 0.02999999932944774627685546875);
    vec3 _336 = _310 * _310;
    vec3 _360 = (((ambientCube[int(_310.x < 0.0)] * _336.x) + (ambientCube[(_310.y < 0.0) ? 3 : 2] * _336.y)) + (ambientCube[(_310.z < 0.0) ? 5 : 4] * _336.z)).xyz;
    float _408;
    vec3 _409;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _369 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _374 = _220 * _220;
        vec3 _402 = ((_369 * _369) * bakedRange) * clamp(_360 / max((((ambientCube[int(_220.x < 0.0)] * _374.x) + (ambientCube[(_220.y < 0.0) ? 3 : 2] * _374.y)) + (ambientCube[(_220.z < 0.0) ? 5 : 4] * _374.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _408 = clamp(dot(_402, vec3(0.333000004291534423828125)) / max(dot(_360, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _409 = _402;
    }
    else
    {
        _408 = 1.0;
        _409 = _360;
    }
    vec3 _411 = reflect(-_224, _310);
    vec4 _413 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _324) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _414 = _413.x;
    vec2 _424 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_414 * _414, exp2((-9.27999973297119140625) * max(dot(_310, _224), 0.001000000047497451305389404296875))) * _414) + _413.y)) + _413.zw;
    vec3 _483;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _442 = _411 * _411;
            _483 = (((ambientCube[int(_411.x < 0.0)] * _442.x) + (ambientCube[(_411.y < 0.0) ? 3 : 2] * _442.y)) + (ambientCube[(_411.z < 0.0) ? 5 : 4] * _442.z)).xyz;
            break;
        }
        float _471 = _411.y;
        _483 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_471, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _334, 0.0199999995529651641845703125 + _334, _471)));
        break;
    } while(false);
    vec3 _487 = ((_409 * _326) + ((_483 * _408) * ((_328 * _424.x) + vec3(_424.y * clamp(50.0 * _328.y, 0.0, 1.0))))) * _258;
    vec3 _810;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _497 = normalize(_333 + _224);
        vec3 _498 = cross(_310, _497);
        float _500 = clamp(dot(_333, _497), 0.0, 1.0);
        float _503 = clamp(dot(_310, _497), 0.0, 1.0) * _335;
        float _507 = _335 / (dot(_498, _498) + (_503 * _503));
        float _759;
        do
        {
            vec3 _528 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _529 = dFdx(_528);
            vec3 _530 = dFdy(_528);
            if (shadowsEnabled == 0)
            {
                _759 = 0.0;
                break;
            }
            float _536 = dot(_220, _333);
            if (_536 <= 0.0)
            {
                _759 = 1.0;
                break;
            }
            float _540 = _528.z;
            if (_540 > 1.0)
            {
                _759 = 0.0;
                break;
            }
            float _547 = 1.0 - (20.0 * shadowTexel);
            vec2 _551 = _528.xy - vec2(0.5);
            vec2 _556 = abs((_551 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _560 = max(_556.x, _556.y) * 2.0;
            bool _567;
            if (_560 >= _547)
            {
                _567 = shadowCount > 1;
            }
            else
            {
                _567 = false;
            }
            int _568 = int(_567);
            bool _569 = false;
            bool _570 = true;
            float _586;
            if (!_567)
            {
                _586 = _560;
            }
            else
            {
                vec2 _581 = abs((_551 * shadowAreas[1].x) + shadowAreas[1].yz);
                _586 = max(_581.x, _581.y) * 2.0;
            }
            if (_586 >= _547)
            {
                _759 = 0.0;
                break;
            }
            float _595 = _529.x;
            float _596 = _530.y;
            float _598 = _529.y;
            float _599 = _530.x;
            float _602 = _529.z;
            float _604 = _530.z;
            vec3 _634 = vec3(_529.xy * shadowAreas[_568].x, _602);
            vec3 _639 = vec3(_530.xy * shadowAreas[_568].x, _604);
            int _642 = 0;
            int _643 = 0;
            float _649 = shadowTexel * 0.75;
            float _650 = _540 - ((shadowTexelDepth / shadowAreas[_568].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_536 * _536, 1.0)) / _536, ((length(vec2((_602 * _596) - (_598 * _604), (_595 * _604) - (_602 * _599))) / max(abs((_595 * _596) - (_598 * _599)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _656 = abs(_634.xy) + abs(_639.xy);
            float _660 = max(max(_656.x, _656.y), 1.0000000116860974230803549289703e-07);
            float _663 = min(1.0, (10.0 * shadowTexel) / _660);
            float _664 = 0.560000002384185791015625 * _663;
            vec3 _665 = _634 * _664;
            float _666 = 0.189999997615814208984375 * _663;
            vec3 _667 = _634 * _666;
            vec3 _668 = _639 * _664;
            vec3 _669 = _639 * _666;
            float _671 = shadowTexel * (-0.75);
            vec3 _673 = (_667 + _668) + vec3(_671, _671, 0.0);
            vec2 _677 = vec2(float(_568 - 2 * (_568 / 2)), 0.0) + vec3(((_551 * shadowAreas[_568].x) + vec2(0.5)) + shadowAreas[_568].yz, _650).xy;
            vec3 _690 = (_665 - _669) + vec3(_649, _671, 0.0);
            vec3 _704 = (_669 - _665) + vec3(_671, _649, 0.0);
            vec3 _718 = (vec3(_649, _649, 0.0) - _667) - _668;
            float _731 = 2.5 * shadowTexel;
            float _742 = clamp(((((((textureLod(shadowMap, vec3((_677 + _673.xy) * shadowSpace, _650 + min(_673.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_677 + _690.xy) * shadowSpace, _650 + min(_690.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_677 + _704.xy) * shadowSpace, _650 + min(_704.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_677 + _718.xy) * shadowSpace, _650 + min(_718.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _731 / clamp(1.5 * _660, shadowTexel * 0.3125, _731), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _743 = 2;
            int _744 = 1;
            float _758;
            if ((_567 ? 2 : 1) < shadowCount)
            {
                _758 = 1.0 - _742;
            }
            else
            {
                _758 = (1.0 - _742) * clamp((_547 - _586) * 8.3333339691162109375, 0.0, 1.0);
            }
            _759 = _758;
            break;
        } while(false);
        float _806;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _806 = 1.0;
                break;
            }
            vec2 _783 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _785 = abs(_783 - vec2(0.5));
            _806 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _783, 0.0).x, clamp((0.5 - max(_785.x, _785.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _810 = _487 + (((sunColor * clamp(dot(_310, _333), 0.0, 1.0)) * (_326 + (_328 * min((_507 * _507) / (max(_500 * _500, 0.100000001490116119384765625) * ((_335 * 4.0) + 2.0)), 64.0)))) * ((1.0 - _759) * _806));
    }
    else
    {
        _810 = _487;
    }
    vec3 _812;
    _812 = _810;
    vec3 _813;
    int _815 = 0;
    for (;;)
    {
        bool _825;
        if (_815 < 32)
        {
            _825 = _815 < lightCount;
        }
        else
        {
            _825 = false;
        }
        if (_825)
        {
            vec3 _830 = lightPlace[_815].xyz - pass_TEXCOORD0;
            float _831 = dot(_830, _830);
            float _834 = lightPlace[_815].w * lightPlace[_815].w;
            if (_831 < _834)
            {
                int _845 = int(lightColor[_815].w);
                int _846 = _845 & 3;
                vec3 _859;
                if (_846 >= 2)
                {
                    _859 = _830 + (lightSide[_815].xyz * clamp((-dot(_830, lightSide[_815].xyz)) / max(dot(lightSide[_815].xyz, lightSide[_815].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _859 = _830;
                }
                float _860 = dot(_859, _859);
                vec3 _863 = _859 * inversesqrt(max(_860, 9.9999999747524270787835121154785e-07));
                float _864 = _831 / _834;
                float _867 = clamp(1.0 - (_864 * _864), 0.0, 1.0);
                float _873 = (_867 * _867) / max(_860, max(lightAim[_815].w * lightAim[_815].w, 0.00999999977648258209228515625));
                float _897;
                if (_846 == 1)
                {
                    float _885 = clamp((dot(-_863, lightAim[_815].xyz) - lightSide[_815].x) * lightSide[_815].y, 0.0, 1.0);
                    _897 = _873 * (_885 * _885);
                }
                else
                {
                    float _896;
                    if (_846 == 2)
                    {
                        _896 = _873 * clamp(-dot(_863, lightAim[_815].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _896 = _873;
                    }
                    _897 = _896;
                }
                bvec3 _900 = bvec3((_845 & 64) != 0);
                vec3 _908 = normalize(_863 + _224);
                vec3 _909 = cross(_310, _908);
                float _911 = clamp(dot(_863, _908), 0.0, 1.0);
                float _914 = clamp(dot(_310, _908), 0.0, 1.0) * _335;
                float _918 = _335 / (dot(_909, _909) + (_914 * _914));
                _813 = _812 + ((min(lightColor[_815].xyz * _897, vec3(1000.0)) * clamp(dot(_310, _863), 0.0, 1.0)) * (vec3(_900.x ? vec3(0.0).x : _326.x, _900.y ? vec3(0.0).y : _326.y, _900.z ? vec3(0.0).z : _326.z) + (_328 * min((_918 * _918) / (max(_911 * _911, 0.100000001490116119384765625) * ((_335 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _813 = _812;
            }
            _812 = _813;
            _815++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _950;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _943 = texture(texture5, pass_TEXCOORD1).xyz;
        _950 = surfaceGlow.xyz * (_943 * ((_943 * ((_943 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _950 = surfaceGlow.xyz;
    }
    vec3 _954 = (_812 + _950) * exposure;
    vec3 _1027;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1027 = _954;
            break;
        }
        vec3 _962 = pass_TEXCOORD0 - viewPos;
        float _964 = max(length(_962), 0.001000000047497451305389404296875);
        float _966 = dot(_962, sunDirection) / _964;
        float _969 = airAhead * airAhead;
        float _975 = inversesqrt(max((1.0 + _969) - ((2.0 * airAhead) * _966), 9.9999997473787516355514526367188e-05));
        float _1004 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1007 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1008 = _1007 - _1004;
        float _1022;
        if (abs(_1008) > 0.001000000047497451305389404296875)
        {
            _1022 = (exp(-_1004) - exp(-_1007)) / _1008;
        }
        else
        {
            _1022 = exp(-_1004);
        }
        _1027 = mix(((airEven * (1.0 + (_966 * _966))) + (airForward * ((((1.0 - _969) * _975) * _975) * _975))) + airAround, _954, exp((-airHides) * (_964 * _1022)));
        break;
    } while(false);
    vec3 _1065;
    if (isUnbounded != 0)
    {
        _1065 = _1027;
    }
    else
    {
        vec3 _1064;
        do
        {
            float _1040 = max(_1027.x, max(_1027.y, _1027.z));
            if (_1040 < 0.7599999904632568359375)
            {
                _1064 = _1027;
                break;
            }
            float _1046 = 1.0 - (0.0576000027358531951904296875 / (_1040 + (-0.519999980926513671875)));
            _1064 = mix(mix(vec3(_1046), (_1027 * _1046) / vec3(_1040), vec3(1.0 / ((0.1500000059604644775390625 * (_1040 - _1046)) + 1.0))), mix(_1027, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1027, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1027)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1065 = _1064;
    }
    vec3 _1137;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1137 = _1065;
            break;
        }
        vec3 _1073 = pass_TEXCOORD0 - viewPos;
        float _1078 = sqrt(dot(_1073, _1073) * dot(sunDirection.xz, sunDirection.xz));
        float _1087;
        if (_1078 > 9.9999997473787516355514526367188e-05)
        {
            _1087 = clamp(dot(_1073.xz, sunDirection.xz) / _1078, 0.0, 1.0);
        }
        else
        {
            _1087 = 0.0;
        }
        float _1114 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1117 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1118 = _1117 - _1114;
        float _1132;
        if (abs(_1118) > 0.001000000047497451305389404296875)
        {
            _1132 = (exp(-_1114) - exp(-_1117)) / _1118;
        }
        else
        {
            _1132 = exp(-_1114);
        }
        _1137 = mix(mix(fogColor, fogSunColor, vec3(_1087)) + (fogGlow * pow(clamp(dot(normalize(_1073), sunDirection), 0.0, 1.0), 12.0)), _1065, vec3(exp(((-fogThickness) * length(_1073)) * _1132)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1137, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _209.w);
}
