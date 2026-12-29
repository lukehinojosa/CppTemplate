// Made from lit_plain_mist_rooms_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. f3f06a5ae8fa99be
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
    float _239 = _238.w;
    if (_239 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _245 = _238.xyz;
    vec3 _250 = _245 * ((_245 * ((_245 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _255 = normalize(pass_TEXCOORD3);
    vec3 _259 = normalize(viewPos - pass_TEXCOORD0);
    float _272;
    if ((surfaceMaps & 1) != 0)
    {
        _272 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _272 = surfaceNumbers.x;
    }
    float _283;
    if ((surfaceMaps & 4) != 0)
    {
        _283 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _283 = surfaceNumbers.y;
    }
    float _293;
    if ((surfaceMaps & 8) != 0)
    {
        _293 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _293 = 1.0;
    }
    vec3 _345;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _308 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _309 = dFdx(pass_TEXCOORD1);
        vec2 _310 = dFdy(pass_TEXCOORD1);
        vec3 _311 = dFdx(pass_TEXCOORD0);
        vec3 _313 = cross(dFdy(pass_TEXCOORD0), _255);
        vec3 _314 = cross(_255, _311);
        vec3 _319 = (_313 * _309.x) + (_314 * _310.x);
        vec3 _324 = (_313 * _309.y) + (_314 * _310.y);
        float _333 = inversesqrt(max(max(dot(_319, _319), dot(_324, _324)), 9.9999996826552253889678874634872e-21)) * ((dot(_311, _313) < 0.0) ? (-1.0) : 1.0);
        _345 = normalize((((_319 * _333) * _308.x) - ((_324 * _333) * _308.y)) + (_255 * _308.z));
    }
    else
    {
        _345 = _255;
    }
    float _346 = clamp(_283, 0.07999999821186065673828125, 1.0);
    vec3 _347 = dFdx(_345);
    vec3 _348 = dFdy(_345);
    float _353 = _346 * _346;
    float _359 = sqrt(sqrt(clamp((_353 * _353) + min(0.25 * (dot(_347, _347) + dot(_348, _348)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _361 = _250 * (1.0 - _272);
    vec3 _368 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _250, vec3(_272));
    vec3 _373 = normalize(sunDirection);
    float _374 = _359 * _359;
    float _375 = max(_374, 0.02999999932944774627685546875);
    vec3 _376 = _345 * _345;
    float _382 = _376.x;
    float _389 = _376.y;
    float _397 = _376.z;
    vec3 _400 = (((ambientCube[int(_345.x < 0.0)] * _382) + (ambientCube[(_345.y < 0.0) ? 3 : 2] * _389)) + (ambientCube[(_345.z < 0.0) ? 5 : 4] * _397)).xyz;
    float _448;
    vec3 _449;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _409 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _414 = _255 * _255;
        vec3 _442 = ((_409 * _409) * bakedRange) * clamp(_400 / max((((ambientCube[int(_255.x < 0.0)] * _414.x) + (ambientCube[(_255.y < 0.0) ? 3 : 2] * _414.y)) + (ambientCube[(_255.z < 0.0) ? 5 : 4] * _414.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _448 = clamp(dot(_442, vec3(0.333000004291534423828125)) / max(dot(_400, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _449 = _442;
    }
    else
    {
        _448 = 1.0;
        _449 = _400;
    }
    vec3 _455 = reflect(-_259, _345);
    vec4 _457 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _359) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _458 = _457.x;
    vec2 _468 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_458 * _458, exp2((-9.27999973297119140625) * max(dot(_345, _259), 0.001000000047497451305389404296875))) * _458) + _457.y)) + _457.zw;
    vec3 _676;
    do
    {
        vec3 _623;
        bool _624;
        int _482 = 0;
        for (;;)
        {
            bool _493;
            if (_482 < 4)
            {
                _493 = _482 < roomCount;
            }
            else
            {
                _493 = false;
            }
            if (_493)
            {
                bool _509;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_482].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _509 = all(lessThan(pass_TEXCOORD0, roomHigh[_482].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _509 = false;
                }
                if (_509)
                {
                    float _516 = _455.x;
                    float _523;
                    if (_516 < 0.0)
                    {
                        _523 = min(_516, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _523 = max(_516, 9.9999997473787516355514526367188e-06);
                    }
                    float _524 = _455.y;
                    float _531;
                    if (_524 < 0.0)
                    {
                        _531 = min(_524, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _531 = max(_524, 9.9999997473787516355514526367188e-06);
                    }
                    float _532 = _455.z;
                    float _539;
                    if (_532 < 0.0)
                    {
                        _539 = min(_532, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _539 = max(_532, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _540 = vec3(_523, _531, _539);
                    vec3 _548 = max((roomLow[_482].xyz - pass_TEXCOORD0) / _540, (roomHigh[_482].xyz - pass_TEXCOORD0) / _540);
                    vec3 _561 = normalize((pass_TEXCOORD0 + (_540 * max(min(_548.x, min(_548.y, _548.z)), 0.0))) - roomPlace[_482].xyz);
                    float _565 = exp2(-floor((clamp((_359 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _571 = reflectionSize * _565;
                    vec3 _581 = _561 / vec3((abs(_561.x) + abs(_561.y)) + abs(_561.z));
                    vec2 _599;
                    if (_581.y >= 0.0)
                    {
                        _599 = _581.xz;
                    }
                    else
                    {
                        _599 = (vec2(1.0) - abs(_581.zx)) * vec2((_581.x < 0.0) ? (-1.0) : 1.0, (_581.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _623 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _565), float(_482)) + ((((((_599 * 0.5) + vec2(0.5)) * (_571 - 2.0)) + vec2(1.0)) / vec2(_571)) * _565)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _448, clamp(_359 * 2.0, 0.0, 1.0));
                    _624 = true;
                    break;
                }
                _482++;
                continue;
            }
            else
            {
                _623 = _213;
                _624 = false;
                break;
            }
        }
        if (_624)
        {
            _676 = _623;
            break;
        }
        vec3 _674;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _633 = _455 * _455;
                _674 = (((ambientCube[int(_455.x < 0.0)] * _633.x) + (ambientCube[(_455.y < 0.0) ? 3 : 2] * _633.y)) + (ambientCube[(_455.z < 0.0) ? 5 : 4] * _633.z)).xyz;
                break;
            }
            float _662 = _455.y;
            _674 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_662, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _374, 0.0199999995529651641845703125 + _374, _662)));
            break;
        } while(false);
        _676 = _674 * _448;
        break;
    } while(false);
    vec3 _679 = (((_449 * (1.0 + surfaceMoreSky)) * _361) + (_676 * ((_368 * _468.x) + vec3(_468.y * clamp(50.0 * _368.y, 0.0, 1.0))))) * _293;
    vec3 _711;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _685 = -_345;
        _711 = _679 + ((((((ambientCube[int(_685.x < 0.0)] * _382) + (ambientCube[(_685.y < 0.0) ? 3 : 2] * _389)) + (ambientCube[(_685.z < 0.0) ? 5 : 4] * _397)).xyz * surfaceGlow.w) * _361) * _293);
    }
    else
    {
        _711 = _679;
    }
    vec3 _1040;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _957;
        do
        {
            vec3 _726 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _727 = dFdx(_726);
            vec3 _728 = dFdy(_726);
            if (shadowsEnabled == 0)
            {
                _957 = 0.0;
                break;
            }
            float _734 = dot(_255, _373);
            if (_734 <= 0.0)
            {
                _957 = 1.0;
                break;
            }
            float _738 = _726.z;
            if (_738 > 1.0)
            {
                _957 = 0.0;
                break;
            }
            float _745 = 1.0 - (32.0 * shadowTexel);
            vec2 _749 = _726.xy - vec2(0.5);
            vec2 _754 = abs((_749 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _758 = max(_754.x, _754.y) * 2.0;
            bool _765;
            if (_758 >= _745)
            {
                _765 = shadowCount > 1;
            }
            else
            {
                _765 = false;
            }
            int _766 = int(_765);
            bool _767 = false;
            bool _768 = true;
            float _784;
            if (!_765)
            {
                _784 = _758;
            }
            else
            {
                vec2 _779 = abs((_749 * shadowAreas[1].x) + shadowAreas[1].yz);
                _784 = max(_779.x, _779.y) * 2.0;
            }
            if (_784 >= _745)
            {
                _957 = 0.0;
                break;
            }
            float _793 = _727.x;
            float _794 = _728.y;
            float _796 = _727.y;
            float _797 = _728.x;
            float _800 = _727.z;
            float _802 = _728.z;
            vec3 _832 = vec3(_727.xy * shadowAreas[_766].x, _800);
            vec3 _837 = vec3(_728.xy * shadowAreas[_766].x, _802);
            int _840 = 0;
            int _841 = 0;
            float _847 = shadowTexel * 0.75;
            float _848 = _738 - ((shadowTexelDepth / shadowAreas[_766].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_734 * _734, 1.0)) / _734, ((length(vec2((_800 * _794) - (_796 * _802), (_793 * _802) - (_800 * _797))) / max(abs((_793 * _794) - (_796 * _797)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _854 = abs(_832.xy) + abs(_837.xy);
            float _858 = max(max(_854.x, _854.y), 1.0000000116860974230803549289703e-07);
            float _861 = min(1.0, (10.0 * shadowTexel) / _858);
            float _862 = 0.560000002384185791015625 * _861;
            vec3 _863 = _832 * _862;
            float _864 = 0.189999997615814208984375 * _861;
            vec3 _865 = _832 * _864;
            vec3 _866 = _837 * _862;
            vec3 _867 = _837 * _864;
            float _869 = shadowTexel * (-0.75);
            vec3 _871 = (_865 + _866) + vec3(_869, _869, 0.0);
            vec2 _875 = vec2(float(_766 - 2 * (_766 / 2)), 0.0) + vec3(((_749 * shadowAreas[_766].x) + vec2(0.5)) + shadowAreas[_766].yz, _848).xy;
            vec3 _888 = (_863 - _867) + vec3(_847, _869, 0.0);
            vec3 _902 = (_867 - _863) + vec3(_869, _847, 0.0);
            vec3 _916 = (vec3(_847, _847, 0.0) - _865) - _866;
            float _929 = 2.5 * shadowTexel;
            float _940 = clamp(((((((textureLod(shadowMap, vec3((_875 + _871.xy) * shadowSpace, _848 + min(_871.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_875 + _888.xy) * shadowSpace, _848 + min(_888.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_875 + _902.xy) * shadowSpace, _848 + min(_902.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_875 + _916.xy) * shadowSpace, _848 + min(_916.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _929 / clamp(1.5 * _858, shadowTexel * 0.3125, _929), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _941 = 2;
            int _942 = 1;
            float _956;
            if ((_765 ? 2 : 1) < shadowCount)
            {
                _956 = 1.0 - _940;
            }
            else
            {
                _956 = (1.0 - _940) * clamp((_745 - _784) * 8.3333339691162109375, 0.0, 1.0);
            }
            _957 = _956;
            break;
        } while(false);
        float _959 = dot(_345, _373);
        vec3 _962 = normalize(_373 + _259);
        vec3 _963 = cross(_345, _962);
        float _965 = clamp(dot(_373, _962), 0.0, 1.0);
        float _968 = clamp(dot(_345, _962), 0.0, 1.0) * _375;
        float _972 = _375 / (dot(_963, _963) + (_968 * _968));
        float _1036;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1036 = 1.0;
                break;
            }
            vec2 _1013 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1015 = abs(_1013 - vec2(0.5));
            _1036 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1013, 0.0).x, clamp((0.5 - max(_1015.x, _1015.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1040 = _711 + ((((sunColor * clamp(_959, 0.0, 1.0)) * (_361 + (_368 * min((_972 * _972) / (max(_965 * _965, 0.100000001490116119384765625) * ((_375 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _361) * (surfaceGlow.w * clamp(-_959, 0.0, 1.0)))) * ((1.0 - _957) * _1036));
    }
    else
    {
        _1040 = _711;
    }
    vec3 _1042;
    _1042 = _1040;
    vec3 _1043;
    int _1045 = 0;
    for (;;)
    {
        bool _1055;
        if (_1045 < 32)
        {
            _1055 = _1045 < lightCount;
        }
        else
        {
            _1055 = false;
        }
        if (_1055)
        {
            vec3 _1060 = lightPlace[_1045].xyz - pass_TEXCOORD0;
            float _1061 = dot(_1060, _1060);
            float _1064 = lightPlace[_1045].w * lightPlace[_1045].w;
            if (_1061 < _1064)
            {
                int _1076 = int(lightColor[_1045].w) & 3;
                vec3 _1089;
                if (_1076 >= 2)
                {
                    _1089 = _1060 + (lightSide[_1045].xyz * clamp((-dot(_1060, lightSide[_1045].xyz)) / max(dot(lightSide[_1045].xyz, lightSide[_1045].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1089 = _1060;
                }
                float _1090 = dot(_1089, _1089);
                vec3 _1093 = _1089 * inversesqrt(max(_1090, 9.9999999747524270787835121154785e-07));
                float _1094 = _1061 / _1064;
                float _1097 = clamp(1.0 - (_1094 * _1094), 0.0, 1.0);
                float _1103 = (_1097 * _1097) / max(_1090, max(lightAim[_1045].w * lightAim[_1045].w, 0.00999999977648258209228515625));
                float _1127;
                if (_1076 == 1)
                {
                    float _1115 = clamp((dot(-_1093, lightAim[_1045].xyz) - lightSide[_1045].x) * lightSide[_1045].y, 0.0, 1.0);
                    _1127 = _1103 * (_1115 * _1115);
                }
                else
                {
                    float _1126;
                    if (_1076 == 2)
                    {
                        _1126 = _1103 * clamp(-dot(_1093, lightAim[_1045].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1126 = _1103;
                    }
                    _1127 = _1126;
                }
                bvec3 _1136 = bvec3((int(lightColor[_1045].w) & 64) != 0);
                vec3 _1141 = normalize(_1093 + _259);
                vec3 _1142 = cross(_345, _1141);
                float _1144 = clamp(dot(_1093, _1141), 0.0, 1.0);
                float _1147 = clamp(dot(_345, _1141), 0.0, 1.0) * _375;
                float _1151 = _375 / (dot(_1142, _1142) + (_1147 * _1147));
                _1043 = _1042 + ((min(lightColor[_1045].xyz * _1127, vec3(1000.0)) * clamp(dot(_345, _1093), 0.0, 1.0)) * (vec3(_1136.x ? vec3(0.0).x : _361.x, _1136.y ? vec3(0.0).y : _361.y, _1136.z ? vec3(0.0).z : _361.z) + (_368 * min((_1151 * _1151) / (max(_1144 * _1144, 0.100000001490116119384765625) * ((_375 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1043 = _1042;
            }
            _1042 = _1043;
            _1045++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1183;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1176 = texture(texture5, pass_TEXCOORD1).xyz;
        _1183 = surfaceGlow.xyz * (_1176 * ((_1176 * ((_1176 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1183 = surfaceGlow.xyz;
    }
    vec3 _1187 = (_1042 + _1183) * exposure;
    vec3 _1260;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1260 = _1187;
            break;
        }
        vec3 _1195 = pass_TEXCOORD0 - viewPos;
        float _1197 = max(length(_1195), 0.001000000047497451305389404296875);
        float _1199 = dot(_1195, sunDirection) / _1197;
        float _1202 = airAhead * airAhead;
        float _1208 = inversesqrt(max((1.0 + _1202) - ((2.0 * airAhead) * _1199), 9.9999997473787516355514526367188e-05));
        float _1237 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1240 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1241 = _1240 - _1237;
        float _1255;
        if (abs(_1241) > 0.001000000047497451305389404296875)
        {
            _1255 = (exp(-_1237) - exp(-_1240)) / _1241;
        }
        else
        {
            _1255 = exp(-_1237);
        }
        _1260 = mix(((airEven * (1.0 + (_1199 * _1199))) + (airForward * ((((1.0 - _1202) * _1208) * _1208) * _1208))) + airAround, _1187, exp((-airHides) * (_1197 * _1255)));
        break;
    } while(false);
    vec3 _1298;
    if (isUnbounded != 0)
    {
        _1298 = _1260;
    }
    else
    {
        vec3 _1297;
        do
        {
            float _1273 = max(_1260.x, max(_1260.y, _1260.z));
            if (_1273 < 0.7599999904632568359375)
            {
                _1297 = _1260;
                break;
            }
            float _1279 = 1.0 - (0.0576000027358531951904296875 / (_1273 + (-0.519999980926513671875)));
            _1297 = mix(mix(vec3(_1279), (_1260 * _1279) / vec3(_1273), vec3(1.0 / ((0.1500000059604644775390625 * (_1273 - _1279)) + 1.0))), mix(_1260, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1260, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1260)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1298 = _1297;
    }
    bool _1303;
    vec3 _1321;
    do
    {
        _1303 = mistAhead.w <= 0.0;
        if (_1303)
        {
            _1321 = viewPos;
            break;
        }
        vec3 _1308 = pass_TEXCOORD0 - mistEye;
        _1321 = mistEye + (_1308 * min(1.0 / max(dot(_1308, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1393;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1393 = _1298;
            break;
        }
        vec3 _1329 = pass_TEXCOORD0 - _1321;
        float _1334 = sqrt(dot(_1329, _1329) * dot(sunDirection.xz, sunDirection.xz));
        float _1343;
        if (_1334 > 9.9999997473787516355514526367188e-05)
        {
            _1343 = clamp(dot(_1329.xz, sunDirection.xz) / _1334, 0.0, 1.0);
        }
        else
        {
            _1343 = 0.0;
        }
        float _1370 = max((_1321.y - fogFloor) * fogThinning, -4.0);
        float _1373 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1374 = _1373 - _1370;
        float _1388;
        if (abs(_1374) > 0.001000000047497451305389404296875)
        {
            _1388 = (exp(-_1370) - exp(-_1373)) / _1374;
        }
        else
        {
            _1388 = exp(-_1370);
        }
        _1393 = mix(mix(fogColor, fogSunColor, vec3(_1343)) + (fogGlow * pow(clamp(dot(normalize(_1329), sunDirection), 0.0, 1.0), 12.0)), _1298, vec3(exp(((-fogThickness) * length(_1329)) * _1388)));
        break;
    } while(false);
    vec3 _1527;
    do
    {
        if (_1303)
        {
            _1527 = _1393;
            break;
        }
        vec3 _1400 = pass_TEXCOORD0 - mistEye;
        float _1404 = dot(_1400, mistAhead.xyz);
        vec2 _1418 = vec2(0.5) + ((vec2(dot(_1400, mistAcross.xyz), dot(_1400, mistUpward.xyz)) * 0.5) / vec2(max(_1404, 9.9999997473787516355514526367188e-05)));
        float _1426 = sqrt(clamp(_1404 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1429 = floor(_1426 + (-0.5));
        float _1430 = (_1426 - 1.0) - _1429;
        float _1431 = _1429 - 1.0;
        vec4 _1456;
        do
        {
            if (_1431 < 0.0)
            {
                _1456 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1446 = mistTile.xy * 0.5;
            _1456 = textureLod(mistMap, (vec2(_1431 - mistTile.z * trunc(_1431 / mistTile.z), floor(_1431 / mistTile.z)) + clamp(_1418, _1446, vec2(1.0) - _1446)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1457 = 0.5 - _1430;
        float _1463 = min(_1429 + 1.0, mistUpward.w - 1.0);
        vec4 _1488;
        do
        {
            if (_1463 < 0.0)
            {
                _1488 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1478 = mistTile.xy * 0.5;
            _1488 = textureLod(mistMap, (vec2(_1463 - mistTile.z * trunc(_1463 / mistTile.z), floor(_1463 / mistTile.z)) + clamp(_1418, _1478, vec2(1.0) - _1478)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1489 = 0.5 + _1430;
        vec4 _1517;
        do
        {
            if (_1429 < 0.0)
            {
                _1517 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1507 = mistTile.xy * 0.5;
            _1517 = textureLod(mistMap, (vec2(_1429 - mistTile.z * trunc(_1429 / mistTile.z), floor(_1429 / mistTile.z)) + clamp(_1418, _1507, vec2(1.0) - _1507)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1522 = ((_1456 * ((0.5 * _1457) * _1457)) + (_1517 * (0.75 - (_1430 * _1430)))) + (_1488 * ((0.5 * _1489) * _1489));
        _1527 = (_1393 * _1522.w) + _1522.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1527, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _239);
}
