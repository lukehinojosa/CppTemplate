// Made from lit_plain_mist_rooms.frag.hlsl by tools/build_shaders.py; edit that file instead. 11d978143a9738a0
vec3 _213;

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
uniform sampler2D reflectionMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2D texture5;
uniform sampler2D mistMap;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
INSIDE in vec4 pass_TEXCOORD2;
INSIDE in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _233 = texture(texture0, pass_TEXCOORD1);
    vec4 _238 = (_233 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _239 = _238.xyz;
    vec3 _244 = _239 * ((_239 * ((_239 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _249 = normalize(pass_TEXCOORD3);
    vec3 _253 = normalize(viewPos - pass_TEXCOORD0);
    float _266;
    if ((surfaceMaps & 1) != 0)
    {
        _266 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _266 = surfaceNumbers.x;
    }
    float _277;
    if ((surfaceMaps & 4) != 0)
    {
        _277 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _277 = surfaceNumbers.y;
    }
    float _287;
    if ((surfaceMaps & 8) != 0)
    {
        _287 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _287 = 1.0;
    }
    vec3 _339;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _302 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _303 = dFdx(pass_TEXCOORD0);
        vec2 _305 = dFdx(pass_TEXCOORD1);
        vec2 _306 = dFdy(pass_TEXCOORD1);
        vec3 _307 = cross(dFdy(pass_TEXCOORD0), _249);
        vec3 _308 = cross(_249, _303);
        vec3 _313 = (_307 * _305.x) + (_308 * _306.x);
        vec3 _318 = (_307 * _305.y) + (_308 * _306.y);
        float _327 = inversesqrt(max(max(dot(_313, _313), dot(_318, _318)), 9.9999996826552253889678874634872e-21)) * ((dot(_303, _307) < 0.0) ? (-1.0) : 1.0);
        _339 = normalize((((_313 * _327) * _302.x) - ((_318 * _327) * _302.y)) + (_249 * _302.z));
    }
    else
    {
        _339 = _249;
    }
    float _340 = clamp(_277, 0.07999999821186065673828125, 1.0);
    vec3 _341 = dFdx(_339);
    vec3 _342 = dFdy(_339);
    float _347 = _340 * _340;
    float _353 = sqrt(sqrt(clamp((_347 * _347) + min(0.25 * (dot(_341, _341) + dot(_342, _342)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _355 = _244 * (1.0 - _266);
    vec3 _357 = mix(vec3(0.039999999105930328369140625), _244, vec3(_266));
    vec3 _362 = normalize(sunDirection);
    float _363 = _353 * _353;
    float _364 = max(_363, 0.02999999932944774627685546875);
    vec3 _365 = _339 * _339;
    vec3 _389 = (((ambientCube[int(_339.x < 0.0)] * _365.x) + (ambientCube[(_339.y < 0.0) ? 3 : 2] * _365.y)) + (ambientCube[(_339.z < 0.0) ? 5 : 4] * _365.z)).xyz;
    float _437;
    vec3 _438;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _398 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _403 = _249 * _249;
        vec3 _431 = ((_398 * _398) * bakedRange) * clamp(_389 / max((((ambientCube[int(_249.x < 0.0)] * _403.x) + (ambientCube[(_249.y < 0.0) ? 3 : 2] * _403.y)) + (ambientCube[(_249.z < 0.0) ? 5 : 4] * _403.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _437 = clamp(dot(_431, vec3(0.333000004291534423828125)) / max(dot(_389, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _438 = _431;
    }
    else
    {
        _437 = 1.0;
        _438 = _389;
    }
    vec3 _440 = reflect(-_253, _339);
    vec4 _442 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _353) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _443 = _442.x;
    vec2 _453 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_443 * _443, exp2((-9.27999973297119140625) * max(dot(_339, _253), 0.001000000047497451305389404296875))) * _443) + _442.y)) + _442.zw;
    vec3 _661;
    do
    {
        vec3 _608;
        bool _609;
        int _467 = 0;
        for (;;)
        {
            bool _478;
            if (_467 < 4)
            {
                _478 = _467 < roomCount;
            }
            else
            {
                _478 = false;
            }
            if (_478)
            {
                bool _494;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_467].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _494 = all(lessThan(pass_TEXCOORD0, roomHigh[_467].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _494 = false;
                }
                if (_494)
                {
                    float _501 = _440.x;
                    float _508;
                    if (_501 < 0.0)
                    {
                        _508 = min(_501, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _508 = max(_501, 9.9999997473787516355514526367188e-06);
                    }
                    float _509 = _440.y;
                    float _516;
                    if (_509 < 0.0)
                    {
                        _516 = min(_509, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _516 = max(_509, 9.9999997473787516355514526367188e-06);
                    }
                    float _517 = _440.z;
                    float _524;
                    if (_517 < 0.0)
                    {
                        _524 = min(_517, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _524 = max(_517, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _525 = vec3(_508, _516, _524);
                    vec3 _533 = max((roomLow[_467].xyz - pass_TEXCOORD0) / _525, (roomHigh[_467].xyz - pass_TEXCOORD0) / _525);
                    vec3 _546 = normalize((pass_TEXCOORD0 + (_525 * max(min(_533.x, min(_533.y, _533.z)), 0.0))) - roomPlace[_467].xyz);
                    float _550 = exp2(-floor((clamp((_353 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _556 = reflectionSize * _550;
                    vec3 _566 = _546 / vec3((abs(_546.x) + abs(_546.y)) + abs(_546.z));
                    vec2 _584;
                    if (_566.y >= 0.0)
                    {
                        _584 = _566.xz;
                    }
                    else
                    {
                        _584 = (vec2(1.0) - abs(_566.zx)) * vec2((_566.x < 0.0) ? (-1.0) : 1.0, (_566.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _608 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _550), float(_467)) + ((((((_584 * 0.5) + vec2(0.5)) * (_556 - 2.0)) + vec2(1.0)) / vec2(_556)) * _550)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _437, clamp(_353 * 2.0, 0.0, 1.0));
                    _609 = true;
                    break;
                }
                _467++;
                continue;
            }
            else
            {
                _608 = _213;
                _609 = false;
                break;
            }
        }
        if (_609)
        {
            _661 = _608;
            break;
        }
        vec3 _659;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _618 = _440 * _440;
                _659 = (((ambientCube[int(_440.x < 0.0)] * _618.x) + (ambientCube[(_440.y < 0.0) ? 3 : 2] * _618.y)) + (ambientCube[(_440.z < 0.0) ? 5 : 4] * _618.z)).xyz;
                break;
            }
            float _647 = _440.y;
            _659 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_647, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _363, 0.0199999995529651641845703125 + _363, _647)));
            break;
        } while(false);
        _661 = _659 * _437;
        break;
    } while(false);
    vec3 _664 = ((_438 * _355) + (_661 * ((_357 * _453.x) + vec3(_453.y * clamp(50.0 * _357.y, 0.0, 1.0))))) * _287;
    vec3 _987;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _910;
        do
        {
            vec3 _679 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _680 = dFdx(_679);
            vec3 _681 = dFdy(_679);
            if (shadowsEnabled == 0)
            {
                _910 = 0.0;
                break;
            }
            float _687 = dot(_249, _362);
            if (_687 <= 0.0)
            {
                _910 = 1.0;
                break;
            }
            float _691 = _679.z;
            if (_691 > 1.0)
            {
                _910 = 0.0;
                break;
            }
            float _698 = 1.0 - (32.0 * shadowTexel);
            vec2 _702 = _679.xy - vec2(0.5);
            vec2 _707 = abs((_702 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _711 = max(_707.x, _707.y) * 2.0;
            bool _718;
            if (_711 >= _698)
            {
                _718 = shadowCount > 1;
            }
            else
            {
                _718 = false;
            }
            int _719 = int(_718);
            bool _720 = false;
            bool _721 = true;
            float _737;
            if (!_718)
            {
                _737 = _711;
            }
            else
            {
                vec2 _732 = abs((_702 * shadowAreas[1].x) + shadowAreas[1].yz);
                _737 = max(_732.x, _732.y) * 2.0;
            }
            if (_737 >= _698)
            {
                _910 = 0.0;
                break;
            }
            float _746 = _680.x;
            float _747 = _681.y;
            float _749 = _680.y;
            float _750 = _681.x;
            float _753 = _680.z;
            float _755 = _681.z;
            vec3 _785 = vec3(_680.xy * shadowAreas[_719].x, _753);
            vec3 _790 = vec3(_681.xy * shadowAreas[_719].x, _755);
            int _793 = 0;
            int _794 = 0;
            float _800 = shadowTexel * 0.75;
            float _801 = _691 - ((shadowTexelDepth / shadowAreas[_719].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_687 * _687, 1.0)) / _687, ((length(vec2((_753 * _747) - (_749 * _755), (_746 * _755) - (_753 * _750))) / max(abs((_746 * _747) - (_749 * _750)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _807 = abs(_785.xy) + abs(_790.xy);
            float _811 = max(max(_807.x, _807.y), 1.0000000116860974230803549289703e-07);
            float _814 = min(1.0, (10.0 * shadowTexel) / _811);
            float _815 = 0.560000002384185791015625 * _814;
            vec3 _816 = _785 * _815;
            float _817 = 0.189999997615814208984375 * _814;
            vec3 _818 = _785 * _817;
            vec3 _819 = _790 * _815;
            vec3 _820 = _790 * _817;
            float _822 = shadowTexel * (-0.75);
            vec3 _824 = (_818 + _819) + vec3(_822, _822, 0.0);
            vec2 _828 = vec2(float(_719 - 2 * (_719 / 2)), 0.0) + vec3(((_702 * shadowAreas[_719].x) + vec2(0.5)) + shadowAreas[_719].yz, _801).xy;
            vec3 _841 = (_816 - _820) + vec3(_800, _822, 0.0);
            vec3 _855 = (_820 - _816) + vec3(_822, _800, 0.0);
            vec3 _869 = (vec3(_800, _800, 0.0) - _818) - _819;
            float _882 = 2.5 * shadowTexel;
            float _893 = clamp(((((((textureLod(shadowMap, vec3((_828 + _824.xy) * shadowSpace, _801 + min(_824.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_828 + _841.xy) * shadowSpace, _801 + min(_841.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_828 + _855.xy) * shadowSpace, _801 + min(_855.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_828 + _869.xy) * shadowSpace, _801 + min(_869.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _882 / clamp(1.5 * _811, shadowTexel * 0.3125, _882), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _894 = 2;
            int _895 = 1;
            float _909;
            if ((_718 ? 2 : 1) < shadowCount)
            {
                _909 = 1.0 - _893;
            }
            else
            {
                _909 = (1.0 - _893) * clamp((_698 - _737) * 8.3333339691162109375, 0.0, 1.0);
            }
            _910 = _909;
            break;
        } while(false);
        vec3 _915 = normalize(_362 + _253);
        vec3 _916 = cross(_339, _915);
        float _918 = clamp(dot(_362, _915), 0.0, 1.0);
        float _921 = clamp(dot(_339, _915), 0.0, 1.0) * _364;
        float _925 = _364 / (dot(_916, _916) + (_921 * _921));
        float _983;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _983 = 1.0;
                break;
            }
            vec2 _960 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _962 = abs(_960 - vec2(0.5));
            _983 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _960, 0.0).x, clamp((0.5 - max(_962.x, _962.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _987 = _664 + (((sunColor * clamp(dot(_339, _362), 0.0, 1.0)) * (_355 + (_357 * min((_925 * _925) / (max(_918 * _918, 0.100000001490116119384765625) * ((_364 * 4.0) + 2.0)), 64.0)))) * ((1.0 - _910) * _983));
    }
    else
    {
        _987 = _664;
    }
    vec3 _989;
    _989 = _987;
    vec3 _990;
    int _992 = 0;
    for (;;)
    {
        bool _1002;
        if (_992 < 32)
        {
            _1002 = _992 < lightCount;
        }
        else
        {
            _1002 = false;
        }
        if (_1002)
        {
            vec3 _1007 = lightPlace[_992].xyz - pass_TEXCOORD0;
            float _1008 = dot(_1007, _1007);
            float _1011 = lightPlace[_992].w * lightPlace[_992].w;
            if (_1008 < _1011)
            {
                int _1022 = int(lightColor[_992].w);
                int _1023 = _1022 & 3;
                vec3 _1036;
                if (_1023 >= 2)
                {
                    _1036 = _1007 + (lightSide[_992].xyz * clamp((-dot(_1007, lightSide[_992].xyz)) / max(dot(lightSide[_992].xyz, lightSide[_992].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1036 = _1007;
                }
                float _1037 = dot(_1036, _1036);
                vec3 _1040 = _1036 * inversesqrt(max(_1037, 9.9999999747524270787835121154785e-07));
                float _1041 = _1008 / _1011;
                float _1044 = clamp(1.0 - (_1041 * _1041), 0.0, 1.0);
                float _1050 = (_1044 * _1044) / max(_1037, max(lightAim[_992].w * lightAim[_992].w, 0.00999999977648258209228515625));
                float _1074;
                if (_1023 == 1)
                {
                    float _1062 = clamp((dot(-_1040, lightAim[_992].xyz) - lightSide[_992].x) * lightSide[_992].y, 0.0, 1.0);
                    _1074 = _1050 * (_1062 * _1062);
                }
                else
                {
                    float _1073;
                    if (_1023 == 2)
                    {
                        _1073 = _1050 * clamp(-dot(_1040, lightAim[_992].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1073 = _1050;
                    }
                    _1074 = _1073;
                }
                bvec3 _1077 = bvec3((_1022 & 64) != 0);
                vec3 _1085 = normalize(_1040 + _253);
                vec3 _1086 = cross(_339, _1085);
                float _1088 = clamp(dot(_1040, _1085), 0.0, 1.0);
                float _1091 = clamp(dot(_339, _1085), 0.0, 1.0) * _364;
                float _1095 = _364 / (dot(_1086, _1086) + (_1091 * _1091));
                _990 = _989 + ((min(lightColor[_992].xyz * _1074, vec3(1000.0)) * clamp(dot(_339, _1040), 0.0, 1.0)) * (vec3(_1077.x ? vec3(0.0).x : _355.x, _1077.y ? vec3(0.0).y : _355.y, _1077.z ? vec3(0.0).z : _355.z) + (_357 * min((_1095 * _1095) / (max(_1088 * _1088, 0.100000001490116119384765625) * ((_364 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _990 = _989;
            }
            _989 = _990;
            _992++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1127;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1120 = texture(texture5, pass_TEXCOORD1).xyz;
        _1127 = surfaceGlow.xyz * (_1120 * ((_1120 * ((_1120 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1127 = surfaceGlow.xyz;
    }
    vec3 _1131 = (_989 + _1127) * exposure;
    vec3 _1204;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1204 = _1131;
            break;
        }
        vec3 _1139 = pass_TEXCOORD0 - viewPos;
        float _1141 = max(length(_1139), 0.001000000047497451305389404296875);
        float _1143 = dot(_1139, sunDirection) / _1141;
        float _1146 = airAhead * airAhead;
        float _1152 = inversesqrt(max((1.0 + _1146) - ((2.0 * airAhead) * _1143), 9.9999997473787516355514526367188e-05));
        float _1181 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1184 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1185 = _1184 - _1181;
        float _1199;
        if (abs(_1185) > 0.001000000047497451305389404296875)
        {
            _1199 = (exp(-_1181) - exp(-_1184)) / _1185;
        }
        else
        {
            _1199 = exp(-_1181);
        }
        _1204 = mix(((airEven * (1.0 + (_1143 * _1143))) + (airForward * ((((1.0 - _1146) * _1152) * _1152) * _1152))) + airAround, _1131, exp((-airHides) * (_1141 * _1199)));
        break;
    } while(false);
    vec3 _1242;
    if (isUnbounded != 0)
    {
        _1242 = _1204;
    }
    else
    {
        vec3 _1241;
        do
        {
            float _1217 = max(_1204.x, max(_1204.y, _1204.z));
            if (_1217 < 0.7599999904632568359375)
            {
                _1241 = _1204;
                break;
            }
            float _1223 = 1.0 - (0.0576000027358531951904296875 / (_1217 + (-0.519999980926513671875)));
            _1241 = mix(mix(vec3(_1223), (_1204 * _1223) / vec3(_1217), vec3(1.0 / ((0.1500000059604644775390625 * (_1217 - _1223)) + 1.0))), mix(_1204, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1204, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1204)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1242 = _1241;
    }
    bool _1247;
    vec3 _1265;
    do
    {
        _1247 = mistAhead.w <= 0.0;
        if (_1247)
        {
            _1265 = viewPos;
            break;
        }
        vec3 _1252 = pass_TEXCOORD0 - mistEye;
        _1265 = mistEye + (_1252 * min(1.0 / max(dot(_1252, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1337;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1337 = _1242;
            break;
        }
        vec3 _1273 = pass_TEXCOORD0 - _1265;
        float _1278 = sqrt(dot(_1273, _1273) * dot(sunDirection.xz, sunDirection.xz));
        float _1287;
        if (_1278 > 9.9999997473787516355514526367188e-05)
        {
            _1287 = clamp(dot(_1273.xz, sunDirection.xz) / _1278, 0.0, 1.0);
        }
        else
        {
            _1287 = 0.0;
        }
        float _1314 = max((_1265.y - fogFloor) * fogThinning, -4.0);
        float _1317 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1318 = _1317 - _1314;
        float _1332;
        if (abs(_1318) > 0.001000000047497451305389404296875)
        {
            _1332 = (exp(-_1314) - exp(-_1317)) / _1318;
        }
        else
        {
            _1332 = exp(-_1314);
        }
        _1337 = mix(mix(fogColor, fogSunColor, vec3(_1287)) + (fogGlow * pow(clamp(dot(normalize(_1273), sunDirection), 0.0, 1.0), 12.0)), _1242, vec3(exp(((-fogThickness) * length(_1273)) * _1332)));
        break;
    } while(false);
    vec3 _1471;
    do
    {
        if (_1247)
        {
            _1471 = _1337;
            break;
        }
        vec3 _1344 = pass_TEXCOORD0 - mistEye;
        float _1348 = dot(_1344, mistAhead.xyz);
        vec2 _1362 = vec2(0.5) + ((vec2(dot(_1344, mistAcross.xyz), dot(_1344, mistUpward.xyz)) * 0.5) / vec2(max(_1348, 9.9999997473787516355514526367188e-05)));
        float _1370 = sqrt(clamp(_1348 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1373 = floor(_1370 + (-0.5));
        float _1374 = (_1370 - 1.0) - _1373;
        float _1375 = _1373 - 1.0;
        vec4 _1400;
        do
        {
            if (_1375 < 0.0)
            {
                _1400 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1390 = mistTile.xy * 0.5;
            _1400 = textureLod(mistMap, (vec2(_1375 - mistTile.z * trunc(_1375 / mistTile.z), floor(_1375 / mistTile.z)) + clamp(_1362, _1390, vec2(1.0) - _1390)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1401 = 0.5 - _1374;
        float _1407 = min(_1373 + 1.0, mistUpward.w - 1.0);
        vec4 _1432;
        do
        {
            if (_1407 < 0.0)
            {
                _1432 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1422 = mistTile.xy * 0.5;
            _1432 = textureLod(mistMap, (vec2(_1407 - mistTile.z * trunc(_1407 / mistTile.z), floor(_1407 / mistTile.z)) + clamp(_1362, _1422, vec2(1.0) - _1422)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1433 = 0.5 + _1374;
        vec4 _1461;
        do
        {
            if (_1373 < 0.0)
            {
                _1461 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1451 = mistTile.xy * 0.5;
            _1461 = textureLod(mistMap, (vec2(_1373 - mistTile.z * trunc(_1373 / mistTile.z), floor(_1373 / mistTile.z)) + clamp(_1362, _1451, vec2(1.0) - _1451)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1466 = ((_1400 * ((0.5 * _1401) * _1401)) + (_1461 * (0.75 - (_1374 * _1374)))) + (_1432 * ((0.5 * _1433) * _1433));
        _1471 = (_1337 * _1466.w) + _1466.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1471, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _238.w);
}
