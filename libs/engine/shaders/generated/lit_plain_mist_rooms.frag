// Made from lit_plain_mist_rooms.frag.hlsl by tools/build_shaders.py; edit that file instead. 3f704b7cb01671a6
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
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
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
        vec2 _303 = dFdx(pass_TEXCOORD1);
        vec2 _304 = dFdy(pass_TEXCOORD1);
        vec3 _305 = dFdx(pass_TEXCOORD0);
        vec3 _307 = cross(dFdy(pass_TEXCOORD0), _249);
        vec3 _308 = cross(_249, _305);
        vec3 _313 = (_307 * _303.x) + (_308 * _304.x);
        vec3 _318 = (_307 * _303.y) + (_308 * _304.y);
        float _327 = inversesqrt(max(max(dot(_313, _313), dot(_318, _318)), 9.9999996826552253889678874634872e-21)) * ((dot(_305, _307) < 0.0) ? (-1.0) : 1.0);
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
    vec3 _362 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _244, vec3(_266));
    vec3 _367 = normalize(sunDirection);
    float _368 = _353 * _353;
    float _369 = max(_368, 0.02999999932944774627685546875);
    vec3 _370 = _339 * _339;
    float _376 = _370.x;
    float _383 = _370.y;
    float _391 = _370.z;
    vec3 _394 = (((ambientCube[int(_339.x < 0.0)] * _376) + (ambientCube[(_339.y < 0.0) ? 3 : 2] * _383)) + (ambientCube[(_339.z < 0.0) ? 5 : 4] * _391)).xyz;
    float _442;
    vec3 _443;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _403 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _408 = _249 * _249;
        vec3 _436 = ((_403 * _403) * bakedRange) * clamp(_394 / max((((ambientCube[int(_249.x < 0.0)] * _408.x) + (ambientCube[(_249.y < 0.0) ? 3 : 2] * _408.y)) + (ambientCube[(_249.z < 0.0) ? 5 : 4] * _408.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _442 = clamp(dot(_436, vec3(0.333000004291534423828125)) / max(dot(_394, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _443 = _436;
    }
    else
    {
        _442 = 1.0;
        _443 = _394;
    }
    vec3 _449 = reflect(-_253, _339);
    vec4 _451 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _353) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _452 = _451.x;
    vec2 _462 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_452 * _452, exp2((-9.27999973297119140625) * max(dot(_339, _253), 0.001000000047497451305389404296875))) * _452) + _451.y)) + _451.zw;
    vec3 _670;
    do
    {
        vec3 _617;
        bool _618;
        int _476 = 0;
        for (;;)
        {
            bool _487;
            if (_476 < 4)
            {
                _487 = _476 < roomCount;
            }
            else
            {
                _487 = false;
            }
            if (_487)
            {
                bool _503;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_476].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _503 = all(lessThan(pass_TEXCOORD0, roomHigh[_476].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _503 = false;
                }
                if (_503)
                {
                    float _510 = _449.x;
                    float _517;
                    if (_510 < 0.0)
                    {
                        _517 = min(_510, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _517 = max(_510, 9.9999997473787516355514526367188e-06);
                    }
                    float _518 = _449.y;
                    float _525;
                    if (_518 < 0.0)
                    {
                        _525 = min(_518, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _525 = max(_518, 9.9999997473787516355514526367188e-06);
                    }
                    float _526 = _449.z;
                    float _533;
                    if (_526 < 0.0)
                    {
                        _533 = min(_526, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _533 = max(_526, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _534 = vec3(_517, _525, _533);
                    vec3 _542 = max((roomLow[_476].xyz - pass_TEXCOORD0) / _534, (roomHigh[_476].xyz - pass_TEXCOORD0) / _534);
                    vec3 _555 = normalize((pass_TEXCOORD0 + (_534 * max(min(_542.x, min(_542.y, _542.z)), 0.0))) - roomPlace[_476].xyz);
                    float _559 = exp2(-floor((clamp((_353 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _565 = reflectionSize * _559;
                    vec3 _575 = _555 / vec3((abs(_555.x) + abs(_555.y)) + abs(_555.z));
                    vec2 _593;
                    if (_575.y >= 0.0)
                    {
                        _593 = _575.xz;
                    }
                    else
                    {
                        _593 = (vec2(1.0) - abs(_575.zx)) * vec2((_575.x < 0.0) ? (-1.0) : 1.0, (_575.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _617 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _559), float(_476)) + ((((((_593 * 0.5) + vec2(0.5)) * (_565 - 2.0)) + vec2(1.0)) / vec2(_565)) * _559)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _442, clamp(_353 * 2.0, 0.0, 1.0));
                    _618 = true;
                    break;
                }
                _476++;
                continue;
            }
            else
            {
                _617 = _213;
                _618 = false;
                break;
            }
        }
        if (_618)
        {
            _670 = _617;
            break;
        }
        vec3 _668;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _627 = _449 * _449;
                _668 = (((ambientCube[int(_449.x < 0.0)] * _627.x) + (ambientCube[(_449.y < 0.0) ? 3 : 2] * _627.y)) + (ambientCube[(_449.z < 0.0) ? 5 : 4] * _627.z)).xyz;
                break;
            }
            float _656 = _449.y;
            _668 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_656, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _368, 0.0199999995529651641845703125 + _368, _656)));
            break;
        } while(false);
        _670 = _668 * _442;
        break;
    } while(false);
    vec3 _673 = (((_443 * (1.0 + surfaceMoreSky)) * _355) + (_670 * ((_362 * _462.x) + vec3(_462.y * clamp(50.0 * _362.y, 0.0, 1.0))))) * _287;
    vec3 _705;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _679 = -_339;
        _705 = _673 + ((((((ambientCube[int(_679.x < 0.0)] * _376) + (ambientCube[(_679.y < 0.0) ? 3 : 2] * _383)) + (ambientCube[(_679.z < 0.0) ? 5 : 4] * _391)).xyz * surfaceGlow.w) * _355) * _287);
    }
    else
    {
        _705 = _673;
    }
    vec3 _1034;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _951;
        do
        {
            vec3 _720 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _721 = dFdx(_720);
            vec3 _722 = dFdy(_720);
            if (shadowsEnabled == 0)
            {
                _951 = 0.0;
                break;
            }
            float _728 = dot(_249, _367);
            if (_728 <= 0.0)
            {
                _951 = 1.0;
                break;
            }
            float _732 = _720.z;
            if (_732 > 1.0)
            {
                _951 = 0.0;
                break;
            }
            float _739 = 1.0 - (32.0 * shadowTexel);
            vec2 _743 = _720.xy - vec2(0.5);
            vec2 _748 = abs((_743 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _752 = max(_748.x, _748.y) * 2.0;
            bool _759;
            if (_752 >= _739)
            {
                _759 = shadowCount > 1;
            }
            else
            {
                _759 = false;
            }
            int _760 = int(_759);
            bool _761 = false;
            bool _762 = true;
            float _778;
            if (!_759)
            {
                _778 = _752;
            }
            else
            {
                vec2 _773 = abs((_743 * shadowAreas[1].x) + shadowAreas[1].yz);
                _778 = max(_773.x, _773.y) * 2.0;
            }
            if (_778 >= _739)
            {
                _951 = 0.0;
                break;
            }
            float _787 = _721.x;
            float _788 = _722.y;
            float _790 = _721.y;
            float _791 = _722.x;
            float _794 = _721.z;
            float _796 = _722.z;
            vec3 _826 = vec3(_721.xy * shadowAreas[_760].x, _794);
            vec3 _831 = vec3(_722.xy * shadowAreas[_760].x, _796);
            int _834 = 0;
            int _835 = 0;
            float _841 = shadowTexel * 0.75;
            float _842 = _732 - ((shadowTexelDepth / shadowAreas[_760].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_728 * _728, 1.0)) / _728, ((length(vec2((_794 * _788) - (_790 * _796), (_787 * _796) - (_794 * _791))) / max(abs((_787 * _788) - (_790 * _791)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _848 = abs(_826.xy) + abs(_831.xy);
            float _852 = max(max(_848.x, _848.y), 1.0000000116860974230803549289703e-07);
            float _855 = min(1.0, (10.0 * shadowTexel) / _852);
            float _856 = 0.560000002384185791015625 * _855;
            vec3 _857 = _826 * _856;
            float _858 = 0.189999997615814208984375 * _855;
            vec3 _859 = _826 * _858;
            vec3 _860 = _831 * _856;
            vec3 _861 = _831 * _858;
            float _863 = shadowTexel * (-0.75);
            vec3 _865 = (_859 + _860) + vec3(_863, _863, 0.0);
            vec2 _869 = vec2(float(_760 - 2 * (_760 / 2)), 0.0) + vec3(((_743 * shadowAreas[_760].x) + vec2(0.5)) + shadowAreas[_760].yz, _842).xy;
            vec3 _882 = (_857 - _861) + vec3(_841, _863, 0.0);
            vec3 _896 = (_861 - _857) + vec3(_863, _841, 0.0);
            vec3 _910 = (vec3(_841, _841, 0.0) - _859) - _860;
            float _923 = 2.5 * shadowTexel;
            float _934 = clamp(((((((textureLod(shadowMap, vec3((_869 + _865.xy) * shadowSpace, _842 + min(_865.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_869 + _882.xy) * shadowSpace, _842 + min(_882.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_869 + _896.xy) * shadowSpace, _842 + min(_896.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_869 + _910.xy) * shadowSpace, _842 + min(_910.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _923 / clamp(1.5 * _852, shadowTexel * 0.3125, _923), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _935 = 2;
            int _936 = 1;
            float _950;
            if ((_759 ? 2 : 1) < shadowCount)
            {
                _950 = 1.0 - _934;
            }
            else
            {
                _950 = (1.0 - _934) * clamp((_739 - _778) * 8.3333339691162109375, 0.0, 1.0);
            }
            _951 = _950;
            break;
        } while(false);
        float _953 = dot(_339, _367);
        vec3 _956 = normalize(_367 + _253);
        vec3 _957 = cross(_339, _956);
        float _959 = clamp(dot(_367, _956), 0.0, 1.0);
        float _962 = clamp(dot(_339, _956), 0.0, 1.0) * _369;
        float _966 = _369 / (dot(_957, _957) + (_962 * _962));
        float _1030;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1030 = 1.0;
                break;
            }
            vec2 _1007 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1009 = abs(_1007 - vec2(0.5));
            _1030 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1007, 0.0).x, clamp((0.5 - max(_1009.x, _1009.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1034 = _705 + ((((sunColor * clamp(_953, 0.0, 1.0)) * (_355 + (_362 * min((_966 * _966) / (max(_959 * _959, 0.100000001490116119384765625) * ((_369 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _355) * (surfaceGlow.w * clamp(-_953, 0.0, 1.0)))) * ((1.0 - _951) * _1030));
    }
    else
    {
        _1034 = _705;
    }
    vec3 _1036;
    _1036 = _1034;
    vec3 _1037;
    int _1039 = 0;
    for (;;)
    {
        bool _1049;
        if (_1039 < 32)
        {
            _1049 = _1039 < lightCount;
        }
        else
        {
            _1049 = false;
        }
        if (_1049)
        {
            vec3 _1054 = lightPlace[_1039].xyz - pass_TEXCOORD0;
            float _1055 = dot(_1054, _1054);
            float _1058 = lightPlace[_1039].w * lightPlace[_1039].w;
            if (_1055 < _1058)
            {
                int _1070 = int(lightColor[_1039].w) & 3;
                vec3 _1083;
                if (_1070 >= 2)
                {
                    _1083 = _1054 + (lightSide[_1039].xyz * clamp((-dot(_1054, lightSide[_1039].xyz)) / max(dot(lightSide[_1039].xyz, lightSide[_1039].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1083 = _1054;
                }
                float _1084 = dot(_1083, _1083);
                vec3 _1087 = _1083 * inversesqrt(max(_1084, 9.9999999747524270787835121154785e-07));
                float _1088 = _1055 / _1058;
                float _1091 = clamp(1.0 - (_1088 * _1088), 0.0, 1.0);
                float _1097 = (_1091 * _1091) / max(_1084, max(lightAim[_1039].w * lightAim[_1039].w, 0.00999999977648258209228515625));
                float _1121;
                if (_1070 == 1)
                {
                    float _1109 = clamp((dot(-_1087, lightAim[_1039].xyz) - lightSide[_1039].x) * lightSide[_1039].y, 0.0, 1.0);
                    _1121 = _1097 * (_1109 * _1109);
                }
                else
                {
                    float _1120;
                    if (_1070 == 2)
                    {
                        _1120 = _1097 * clamp(-dot(_1087, lightAim[_1039].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1120 = _1097;
                    }
                    _1121 = _1120;
                }
                bvec3 _1130 = bvec3((int(lightColor[_1039].w) & 64) != 0);
                vec3 _1135 = normalize(_1087 + _253);
                vec3 _1136 = cross(_339, _1135);
                float _1138 = clamp(dot(_1087, _1135), 0.0, 1.0);
                float _1141 = clamp(dot(_339, _1135), 0.0, 1.0) * _369;
                float _1145 = _369 / (dot(_1136, _1136) + (_1141 * _1141));
                _1037 = _1036 + ((min(lightColor[_1039].xyz * _1121, vec3(1000.0)) * clamp(dot(_339, _1087), 0.0, 1.0)) * (vec3(_1130.x ? vec3(0.0).x : _355.x, _1130.y ? vec3(0.0).y : _355.y, _1130.z ? vec3(0.0).z : _355.z) + (_362 * min((_1145 * _1145) / (max(_1138 * _1138, 0.100000001490116119384765625) * ((_369 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1037 = _1036;
            }
            _1036 = _1037;
            _1039++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1177;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1170 = texture(texture5, pass_TEXCOORD1).xyz;
        _1177 = surfaceGlow.xyz * (_1170 * ((_1170 * ((_1170 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1177 = surfaceGlow.xyz;
    }
    vec3 _1181 = (_1036 + _1177) * exposure;
    vec3 _1254;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1254 = _1181;
            break;
        }
        vec3 _1189 = pass_TEXCOORD0 - viewPos;
        float _1191 = max(length(_1189), 0.001000000047497451305389404296875);
        float _1193 = dot(_1189, sunDirection) / _1191;
        float _1196 = airAhead * airAhead;
        float _1202 = inversesqrt(max((1.0 + _1196) - ((2.0 * airAhead) * _1193), 9.9999997473787516355514526367188e-05));
        float _1231 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1234 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1235 = _1234 - _1231;
        float _1249;
        if (abs(_1235) > 0.001000000047497451305389404296875)
        {
            _1249 = (exp(-_1231) - exp(-_1234)) / _1235;
        }
        else
        {
            _1249 = exp(-_1231);
        }
        _1254 = mix(((airEven * (1.0 + (_1193 * _1193))) + (airForward * ((((1.0 - _1196) * _1202) * _1202) * _1202))) + airAround, _1181, exp((-airHides) * (_1191 * _1249)));
        break;
    } while(false);
    vec3 _1292;
    if (isUnbounded != 0)
    {
        _1292 = _1254;
    }
    else
    {
        vec3 _1291;
        do
        {
            float _1267 = max(_1254.x, max(_1254.y, _1254.z));
            if (_1267 < 0.7599999904632568359375)
            {
                _1291 = _1254;
                break;
            }
            float _1273 = 1.0 - (0.0576000027358531951904296875 / (_1267 + (-0.519999980926513671875)));
            _1291 = mix(mix(vec3(_1273), (_1254 * _1273) / vec3(_1267), vec3(1.0 / ((0.1500000059604644775390625 * (_1267 - _1273)) + 1.0))), mix(_1254, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1254, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1254)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1292 = _1291;
    }
    bool _1297;
    vec3 _1315;
    do
    {
        _1297 = mistAhead.w <= 0.0;
        if (_1297)
        {
            _1315 = viewPos;
            break;
        }
        vec3 _1302 = pass_TEXCOORD0 - mistEye;
        _1315 = mistEye + (_1302 * min(1.0 / max(dot(_1302, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1387;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1387 = _1292;
            break;
        }
        vec3 _1323 = pass_TEXCOORD0 - _1315;
        float _1328 = sqrt(dot(_1323, _1323) * dot(sunDirection.xz, sunDirection.xz));
        float _1337;
        if (_1328 > 9.9999997473787516355514526367188e-05)
        {
            _1337 = clamp(dot(_1323.xz, sunDirection.xz) / _1328, 0.0, 1.0);
        }
        else
        {
            _1337 = 0.0;
        }
        float _1364 = max((_1315.y - fogFloor) * fogThinning, -4.0);
        float _1367 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1368 = _1367 - _1364;
        float _1382;
        if (abs(_1368) > 0.001000000047497451305389404296875)
        {
            _1382 = (exp(-_1364) - exp(-_1367)) / _1368;
        }
        else
        {
            _1382 = exp(-_1364);
        }
        _1387 = mix(mix(fogColor, fogSunColor, vec3(_1337)) + (fogGlow * pow(clamp(dot(normalize(_1323), sunDirection), 0.0, 1.0), 12.0)), _1292, vec3(exp(((-fogThickness) * length(_1323)) * _1382)));
        break;
    } while(false);
    vec3 _1521;
    do
    {
        if (_1297)
        {
            _1521 = _1387;
            break;
        }
        vec3 _1394 = pass_TEXCOORD0 - mistEye;
        float _1398 = dot(_1394, mistAhead.xyz);
        vec2 _1412 = vec2(0.5) + ((vec2(dot(_1394, mistAcross.xyz), dot(_1394, mistUpward.xyz)) * 0.5) / vec2(max(_1398, 9.9999997473787516355514526367188e-05)));
        float _1420 = sqrt(clamp(_1398 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1423 = floor(_1420 + (-0.5));
        float _1424 = (_1420 - 1.0) - _1423;
        float _1425 = _1423 - 1.0;
        vec4 _1450;
        do
        {
            if (_1425 < 0.0)
            {
                _1450 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1440 = mistTile.xy * 0.5;
            _1450 = textureLod(mistMap, (vec2(_1425 - mistTile.z * trunc(_1425 / mistTile.z), floor(_1425 / mistTile.z)) + clamp(_1412, _1440, vec2(1.0) - _1440)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1451 = 0.5 - _1424;
        float _1457 = min(_1423 + 1.0, mistUpward.w - 1.0);
        vec4 _1482;
        do
        {
            if (_1457 < 0.0)
            {
                _1482 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1472 = mistTile.xy * 0.5;
            _1482 = textureLod(mistMap, (vec2(_1457 - mistTile.z * trunc(_1457 / mistTile.z), floor(_1457 / mistTile.z)) + clamp(_1412, _1472, vec2(1.0) - _1472)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1483 = 0.5 + _1424;
        vec4 _1511;
        do
        {
            if (_1423 < 0.0)
            {
                _1511 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1501 = mistTile.xy * 0.5;
            _1511 = textureLod(mistMap, (vec2(_1423 - mistTile.z * trunc(_1423 / mistTile.z), floor(_1423 / mistTile.z)) + clamp(_1412, _1501, vec2(1.0) - _1501)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1516 = ((_1450 * ((0.5 * _1451) * _1451)) + (_1511 * (0.75 - (_1424 * _1424)))) + (_1482 * ((0.5 * _1483) * _1483));
        _1521 = (_1387 * _1516.w) + _1516.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1521, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _238.w);
}
