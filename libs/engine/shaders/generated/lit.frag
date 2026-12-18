// Made from lit.frag.hlsl by tools/build_shaders.py; edit that file instead. f4b35dbdd9d44d14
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
uniform sampler2D nookMap;
uniform sampler2D bakedMap;
uniform sampler2D reflectionMap;
uniform sampler2DShadow shadowMap;
uniform sampler2DShadow lightShadowMap;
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
    vec4 _224 = texture(texture0, pass_TEXCOORD1);
    vec4 _228 = (_224 * colDiffuse) * pass_TEXCOORD2;
    float _229 = _228.w;
    if (_229 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _235 = _228.xyz;
    vec3 _240 = _235 * ((_235 * ((_235 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _245 = normalize(pass_TEXCOORD3);
    vec3 _249 = normalize(viewPos - pass_TEXCOORD0);
    float _262;
    if ((surfaceMaps & 1) != 0)
    {
        _262 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _262 = surfaceNumbers.x;
    }
    float _273;
    if ((surfaceMaps & 4) != 0)
    {
        _273 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _273 = surfaceNumbers.y;
    }
    float _283;
    if ((surfaceMaps & 8) != 0)
    {
        _283 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _283 = 1.0;
    }
    vec3 _335;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _298 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _299 = dFdx(pass_TEXCOORD0);
        vec2 _301 = dFdx(pass_TEXCOORD1);
        vec2 _302 = dFdy(pass_TEXCOORD1);
        vec3 _303 = cross(dFdy(pass_TEXCOORD0), _245);
        vec3 _304 = cross(_245, _299);
        vec3 _309 = (_303 * _301.x) + (_304 * _302.x);
        vec3 _314 = (_303 * _301.y) + (_304 * _302.y);
        float _323 = inversesqrt(max(max(dot(_309, _309), dot(_314, _314)), 9.9999996826552253889678874634872e-21)) * ((dot(_299, _303) < 0.0) ? (-1.0) : 1.0);
        _335 = normalize((((_309 * _323) * _298.x) - ((_314 * _323) * _298.y)) + (_245 * _298.z));
    }
    else
    {
        _335 = _245;
    }
    float _336 = clamp(_273, 0.07999999821186065673828125, 1.0);
    vec3 _337 = dFdx(_335);
    vec3 _338 = dFdy(_335);
    float _343 = _336 * _336;
    float _349 = sqrt(sqrt(clamp((_343 * _343) + min(0.25 * (dot(_337, _337) + dot(_338, _338)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _351 = _240 * (1.0 - _262);
    vec3 _353 = mix(vec3(0.039999999105930328369140625), _240, vec3(_262));
    float _355 = max(dot(_335, _249), 0.001000000047497451305389404296875);
    float _359 = dot(pass_TEXCOORD0 - viewPos, viewForward);
    float _417;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _417 = 1.0;
            break;
        }
        vec2 _374 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _375 = floor(_374);
        vec2 _376 = _374 - _375;
        float _378;
        float _381;
        _378 = 0.0;
        _381 = 0.0;
        for (int _383 = 0; _383 < 4; )
        {
            vec2 _391 = vec2(float(_383 - 2 * (_383 / 2)), float(_383 / 2));
            vec4 _400 = textureLod(nookMap, ((_375 + _391) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _402 = mix(vec2(1.0) - _376, _376, _391);
            float _413 = ((_402.x * _402.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_400.y - _359) / max(_359, 0.100000001490116119384765625)));
            _378 += _413;
            _381 += (_400.x * _413);
            _383++;
            continue;
        }
        _417 = _381 / _378;
        break;
    } while(false);
    bool _419 = (surfaceMaps & 32) != 0;
    float _424;
    if (_419)
    {
        _424 = mix(1.0, _417, 0.5);
    }
    else
    {
        _424 = _417;
    }
    float _425 = min(_283, _424);
    vec3 _426 = _335 * _335;
    bool _428 = _335.x < 0.0;
    bool _435 = _335.y < 0.0;
    bool _443 = _335.z < 0.0;
    vec3 _450 = (((ambientCube[int(_428)] * _426.x) + (ambientCube[_435 ? 3 : 2] * _426.y)) + (ambientCube[_443 ? 5 : 4] * _426.z)).xyz;
    vec3 _491;
    if (_419)
    {
        vec3 _457 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _458 = _245 * _245;
        _491 = ((_457 * _457) * bakedRange) * clamp(_450 / max((((ambientCube[int(_245.x < 0.0)] * _458.x) + (ambientCube[(_245.y < 0.0) ? 3 : 2] * _458.y)) + (ambientCube[(_245.z < 0.0) ? 5 : 4] * _458.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _491 = _450;
    }
    vec3 _493 = reflect(-_249, _335);
    float _497 = clamp((_349 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _499 = min(floor(_497), 4.0);
    vec4 _501;
    _501 = vec4(0.0);
    vec4 _502;
    int _504 = 0;
    for (;;)
    {
        bool _514;
        if (_504 < 4)
        {
            _514 = _504 < roomCount;
        }
        else
        {
            _514 = false;
        }
        if (_514)
        {
            vec3 _523 = roomHigh[_504].xyz - pass_TEXCOORD0;
            vec3 _524 = min(pass_TEXCOORD0 - roomLow[_504].xyz, _523);
            float _530 = min(_524.x, min(_524.y, _524.z)) + 0.0500000007450580596923828125;
            float _535 = clamp(_530 * 2.857142925262451171875, 0.0, 1.0) + ((_530 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_535 <= 0.0)
            {
                _502 = _501;
                int _505 = _504 + 1;
                _501 = _502;
                _504 = _505;
                continue;
            }
            float _539 = _493.x;
            float _546;
            if (_539 < 0.0)
            {
                _546 = min(_539, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _546 = max(_539, 9.9999997473787516355514526367188e-06);
            }
            float _547 = _493.y;
            float _554;
            if (_547 < 0.0)
            {
                _554 = min(_547, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _554 = max(_547, 9.9999997473787516355514526367188e-06);
            }
            float _555 = _493.z;
            float _562;
            if (_555 < 0.0)
            {
                _562 = min(_555, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _562 = max(_555, 9.9999997473787516355514526367188e-06);
            }
            vec3 _563 = vec3(_546, _554, _562);
            vec3 _567 = max((roomLow[_504].xyz - pass_TEXCOORD0) / _563, _523 / _563);
            vec3 _580 = normalize((pass_TEXCOORD0 + (_563 * max(min(_567.x, min(_567.y, _567.z)), 0.0))) - roomPlace[_504].xyz);
            float _582 = exp2(-_499);
            vec2 _586 = vec2(2.0, float(roomCount));
            float _589 = reflectionSize * _582;
            vec3 _599 = _580 / vec3((abs(_580.x) + abs(_580.y)) + abs(_580.z));
            vec2 _606 = vec2((_599.x < 0.0) ? (-1.0) : 1.0, (_599.z < 0.0) ? (-1.0) : 1.0);
            bool _608 = _599.y >= 0.0;
            vec2 _617;
            if (_608)
            {
                _617 = _599.xz;
            }
            else
            {
                _617 = (vec2(1.0) - abs(_599.zx)) * _606;
            }
            float _627 = float(_504);
            float _638 = exp2((-1.0) - _499);
            float _639 = reflectionSize * _638;
            vec2 _648;
            if (_608)
            {
                _648 = _599.xz;
            }
            else
            {
                _648 = (vec2(1.0) - abs(_599.zx)) * _606;
            }
            vec3 _669 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _582), _627) + ((((((_617 * 0.5) + vec2(0.5)) * (_589 - 2.0)) + vec2(1.0)) / vec2(_589)) * _582)) / _586, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _638), _627) + ((((((_648 * 0.5) + vec2(0.5)) * (_639 - 2.0)) + vec2(1.0)) / vec2(_639)) * _638)) / _586, 0.0).xyz, vec3(_497 - _499));
            _502 = _501 + (vec4(_669, 1.0) * _535);
            int _505 = _504 + 1;
            _501 = _502;
            _504 = _505;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _690;
    if (_501.w > 0.0)
    {
        _690 = vec4(_501.xyz / vec3(_501.w), clamp(_501.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _690 = vec4(0.0);
    }
    vec4 _692;
    _692 = vec4(0.0);
    vec4 _693;
    int _695 = 0;
    for (;;)
    {
        bool _705;
        if (_695 < 4)
        {
            _705 = _695 < roomCount;
        }
        else
        {
            _705 = false;
        }
        if (_705)
        {
            vec3 _714 = roomHigh[_695].xyz - pass_TEXCOORD0;
            vec3 _715 = min(pass_TEXCOORD0 - roomLow[_695].xyz, _714);
            float _721 = min(_715.x, min(_715.y, _715.z)) + 0.0500000007450580596923828125;
            float _726 = clamp(_721 * 2.857142925262451171875, 0.0, 1.0) + ((_721 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_726 <= 0.0)
            {
                _693 = _692;
                int _696 = _695 + 1;
                _692 = _693;
                _695 = _696;
                continue;
            }
            float _735;
            if (_428)
            {
                _735 = min(_335.x, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _735 = max(_335.x, 9.9999997473787516355514526367188e-06);
            }
            float _741;
            if (_435)
            {
                _741 = min(_335.y, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _741 = max(_335.y, 9.9999997473787516355514526367188e-06);
            }
            float _747;
            if (_443)
            {
                _747 = min(_335.z, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _747 = max(_335.z, 9.9999997473787516355514526367188e-06);
            }
            vec3 _748 = vec3(_735, _741, _747);
            vec3 _752 = max((roomLow[_695].xyz - pass_TEXCOORD0) / _748, _714 / _748);
            vec3 _765 = normalize((pass_TEXCOORD0 + (_748 * max(min(_752.x, min(_752.y, _752.z)), 0.0))) - roomPlace[_695].xyz);
            float _772 = reflectionSize * 0.03125;
            vec3 _782 = _765 / vec3((abs(_765.x) + abs(_765.y)) + abs(_765.z));
            vec2 _800;
            if (_782.y >= 0.0)
            {
                _800 = _782.xz;
            }
            else
            {
                _800 = (vec2(1.0) - abs(_782.zx)) * vec2((_782.x < 0.0) ? (-1.0) : 1.0, (_782.z < 0.0) ? (-1.0) : 1.0);
            }
            _693 = _692 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_695)) + ((((((_800 * 0.5) + vec2(0.5)) * (_772 - 2.0)) + vec2(1.0)) / vec2(_772)) * 0.03125)) / vec2(2.0, float(roomCount)), 0.0).xyz, 1.0) * _726);
            int _696 = _695 + 1;
            _692 = _693;
            _695 = _696;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _837;
    if (_692.w > 0.0)
    {
        _837 = vec4(_692.xyz / vec3(_692.w), clamp(_692.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _837 = vec4(0.0);
    }
    bool _842;
    vec3 _858;
    do
    {
        _842 = bakedRange > 0.0;
        if (_842)
        {
            _858 = _450;
            break;
        }
        _858 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_335.y, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _335.y)));
        break;
    } while(false);
    float _867 = clamp(dot(_491, vec3(0.333000004291534423828125)) / max(dot(mix(_858, _837.xyz, vec3(_837.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _869 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _349) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _870 = _869.x;
    vec2 _880 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_870 * _870, exp2((-9.27999973297119140625) * _355)) * _870) + _869.y)) + _869.zw;
    float _886 = clamp(50.0 * _353.y, 0.0, 1.0);
    vec3 _936;
    do
    {
        if (_842)
        {
            vec3 _894 = _493 * _493;
            _936 = (((ambientCube[int(_493.x < 0.0)] * _894.x) + (ambientCube[(_493.y < 0.0) ? 3 : 2] * _894.y)) + (ambientCube[(_493.z < 0.0) ? 5 : 4] * _894.z)).xyz;
            break;
        }
        float _923 = _493.y;
        float _928 = _349 * _349;
        _936 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_923, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _928, 0.0199999995529651641845703125 + _928, _923)));
        break;
    } while(false);
    vec3 _958 = ((_491 * _351) * _425) + ((mix(_936 * _867, _690.xyz * mix(1.0, _867, clamp(_349 * 2.0, 0.0, 1.0)), vec3(_690.w)) * ((_353 * _880.x) + vec3(_880.y * _886))) * clamp((pow(_355 + _425, exp2(((-16.0) * _349) - 1.0)) - 1.0) + _425, 0.0, 1.0));
    vec3 _961 = normalize(sunDirection);
    vec3 _1158;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1108;
        do
        {
            vec3 _976 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _977 = dFdx(_976);
            vec3 _978 = dFdy(_976);
            if (shadowsEnabled == 0)
            {
                _1108 = 0.0;
                break;
            }
            float _984 = dot(_245, _961);
            if (_984 <= 0.0)
            {
                _1108 = 1.0;
                break;
            }
            float _988 = _976.z;
            bool _995;
            if (_988 <= 1.0)
            {
                _995 = any(lessThan(_976.xy, vec2(0.0)));
            }
            else
            {
                _995 = true;
            }
            bool _1002;
            if (!_995)
            {
                _1002 = any(greaterThan(_976.xy, vec2(1.0)));
            }
            else
            {
                _1002 = true;
            }
            if (_1002)
            {
                _1108 = 0.0;
                break;
            }
            float _1016 = _988 - (shadowTexelDepth * (1.0 + (2.5 * min(sqrt(1.0 - min(_984 * _984, 1.0)) / _984, 8.0))));
            float _1019 = shadowTexel * 0.75;
            vec2 _1027 = abs(_977.xy) + abs(_978.xy);
            float _1031 = max(max(_1027.x, _1027.y), 1.0000000116860974230803549289703e-07);
            float _1034 = min(1.0, (10.0 * shadowTexel) / _1031);
            float _1035 = 0.560000002384185791015625 * _1034;
            vec3 _1036 = _977 * _1035;
            float _1037 = 0.189999997615814208984375 * _1034;
            vec3 _1038 = _977 * _1037;
            vec3 _1039 = _978 * _1035;
            vec3 _1040 = _978 * _1037;
            float _1042 = shadowTexel * (-0.75);
            vec3 _1044 = (_1038 + _1039) + vec3(_1042, _1042, 0.0);
            vec2 _1047 = vec3(_976.xy, _1016).xy;
            vec3 _1057 = (_1036 - _1040) + vec3(_1019, _1042, 0.0);
            vec3 _1070 = (_1040 - _1036) + vec3(_1042, _1019, 0.0);
            vec3 _1083 = (vec3(_1019, _1019, 0.0) - _1038) - _1039;
            float _1095 = 2.5 * shadowTexel;
            _1108 = 1.0 - clamp(((((((texture(shadowMap, vec3(_1047 + _1044.xy, _1016 + min(_1044.z, 0.0))) + texture(shadowMap, vec3(_1047 + _1057.xy, _1016 + min(_1057.z, 0.0)))) + texture(shadowMap, vec3(_1047 + _1070.xy, _1016 + min(_1070.z, 0.0)))) + texture(shadowMap, vec3(_1047 + _1083.xy, _1016 + min(_1083.z, 0.0)))) * 0.25) - 0.5) * mix(1.0, _1095 / clamp(1.5 * _1031, shadowTexel * 0.3125, _1095), shadowSharpness)) + 0.5, 0.0, 1.0);
            break;
        } while(false);
        float _1111 = clamp(dot(_335, _961), 0.0, 1.0);
        vec3 _1113 = normalize(_961 + _249);
        float _1115 = clamp(dot(_335, _1113), 0.0, 1.0);
        float _1118 = _349 * _349;
        float _1119 = _1118 * _1118;
        float _1123 = (((_1115 * _1119) - _1115) * _1115) + 1.0;
        float _1125 = _1118 / clamp(_1118, 0.0, 1.0);
        float _1131 = 1.0 - _1119;
        _1158 = _958 + (((sunColor * _1111) * (_351 + ((_353 + ((vec3(_886) - _353) * pow(1.0 - clamp(dot(_249, _1113), 0.0, 1.0), 5.0))) * min((((_1119 / (_1123 * _1123)) * _1125) * _1125) * (0.5 / max((_1111 * sqrt(((_355 * _355) * _1131) + _1119)) + (_355 * sqrt(((_1111 * _1111) * _1131) + _1119)), 9.9999997473787516355514526367188e-05)), 64.0)))) * (1.0 - _1108));
    }
    else
    {
        _1158 = _958;
    }
    vec3 _1160;
    _1160 = _1158;
    vec3 _1161;
    int _1163 = 0;
    for (;;)
    {
        bool _1173;
        if (_1163 < 32)
        {
            _1173 = _1163 < lightCount;
        }
        else
        {
            _1173 = false;
        }
        if (_1173)
        {
            int _1185 = int(lightColor[_1163].w);
            int _1186 = _1185 & 3;
            int _1189 = ((_1185 >> 2) & 15) - 1;
            bvec3 _1199 = bvec3((_1185 & 64) != 0);
            vec3 _1200 = vec3(_1199.x ? vec3(0.0).x : _351.x, _1199.y ? vec3(0.0).y : _351.y, _1199.z ? vec3(0.0).z : _351.z);
            vec3 _1671;
            do
            {
                if (_1186 == 2)
                {
                    vec3 _1454;
                    do
                    {
                        vec3 _1208 = lightPlace[_1163].xyz - pass_TEXCOORD0;
                        float _1209 = dot(_1208, lightAim[_1163].xyz);
                        float _1211 = dot(_1208, _1208);
                        bool _1217;
                        if ((-_1209) > 0.0)
                        {
                            _1217 = _1211 > (lightPlace[_1163].w * lightPlace[_1163].w);
                        }
                        else
                        {
                            _1217 = true;
                        }
                        if (_1217)
                        {
                            _1454 = vec3(0.0);
                            break;
                        }
                        vec3 _1224 = normalize(cross(lightAim[_1163].xyz, lightSide[_1163].xyz)) * lightSide[_1163].w;
                        vec3 _1225 = lightPlace[_1163].xyz - lightSide[_1163].xyz;
                        vec3 _1228 = normalize((_1225 - _1224) - pass_TEXCOORD0);
                        vec3 _1229 = lightPlace[_1163].xyz + lightSide[_1163].xyz;
                        vec3 _1232 = normalize((_1229 - _1224) - pass_TEXCOORD0);
                        vec3 _1235 = normalize((_1229 + _1224) - pass_TEXCOORD0);
                        vec3 _1238 = normalize((_1225 + _1224) - pass_TEXCOORD0);
                        float _1240 = dot(_1228, _1232);
                        float _1241 = abs(_1240);
                        float _1249 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1241)) * _1241)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1241) * _1241));
                        float _1260;
                        if (_1240 > 0.0)
                        {
                            _1260 = _1249;
                        }
                        else
                        {
                            _1260 = (0.5 * inversesqrt(max(1.0 - (_1240 * _1240), 1.0000000116860974230803549289703e-07))) - _1249;
                        }
                        float _1263 = dot(_1232, _1235);
                        float _1264 = abs(_1263);
                        float _1272 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1264)) * _1264)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1264) * _1264));
                        float _1283;
                        if (_1263 > 0.0)
                        {
                            _1283 = _1272;
                        }
                        else
                        {
                            _1283 = (0.5 * inversesqrt(max(1.0 - (_1263 * _1263), 1.0000000116860974230803549289703e-07))) - _1272;
                        }
                        float _1287 = dot(_1235, _1238);
                        float _1288 = abs(_1287);
                        float _1296 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1288)) * _1288)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1288) * _1288));
                        float _1307;
                        if (_1287 > 0.0)
                        {
                            _1307 = _1296;
                        }
                        else
                        {
                            _1307 = (0.5 * inversesqrt(max(1.0 - (_1287 * _1287), 1.0000000116860974230803549289703e-07))) - _1296;
                        }
                        float _1311 = dot(_1238, _1228);
                        float _1312 = abs(_1311);
                        float _1320 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1312)) * _1312)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1312) * _1312));
                        float _1331;
                        if (_1311 > 0.0)
                        {
                            _1331 = _1320;
                        }
                        else
                        {
                            _1331 = (0.5 * inversesqrt(max(1.0 - (_1311 * _1311), 1.0000000116860974230803549289703e-07))) - _1320;
                        }
                        vec3 _1333 = (((cross(_1228, _1232) * _1260) + (cross(_1232, _1235) * _1283)) + (cross(_1235, _1238) * _1307)) + (cross(_1238, _1228) * _1331);
                        vec3 _1340;
                        if (dot(_1333, _1208) < 0.0)
                        {
                            _1340 = -_1333;
                        }
                        else
                        {
                            _1340 = _1333;
                        }
                        float _1341 = length(_1340);
                        float _1349 = _1211 / (lightPlace[_1163].w * lightPlace[_1163].w);
                        float _1352 = clamp(1.0 - (_1349 * _1349), 0.0, 1.0);
                        float _1355 = (4.0 * length(lightSide[_1163].xyz)) * lightSide[_1163].w;
                        float _1362 = dot(_493, lightAim[_1163].xyz);
                        float _1369;
                        if (_1362 < (-0.001000000047497451305389404296875))
                        {
                            _1369 = _1209 / _1362;
                        }
                        else
                        {
                            _1369 = sqrt(_1211);
                        }
                        vec3 _1372 = (pass_TEXCOORD0 + (_493 * _1369)) - lightPlace[_1163].xyz;
                        vec3 _1387 = ((lightPlace[_1163].xyz + (lightSide[_1163].xyz * clamp(dot(_1372, lightSide[_1163].xyz) / max(dot(lightSide[_1163].xyz, lightSide[_1163].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_1224 * clamp(dot(_1372, _1224) / max(dot(_1224, _1224), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _1389 = max(length(_1387), 0.001000000047497451305389404296875);
                        vec3 _1391 = vec3(_1389);
                        vec3 _1399 = _1387 / _1391;
                        float _1406 = clamp(dot(_335, _1399), 0.0, 1.0);
                        vec3 _1408 = normalize(_1399 + _249);
                        float _1410 = clamp(dot(_335, _1408), 0.0, 1.0);
                        float _1413 = _349 * _349;
                        float _1414 = _1413 * _1413;
                        float _1418 = (((_1410 * _1414) - _1410) * _1410) + 1.0;
                        float _1421 = _1413 / clamp(_1413 + clamp((sqrt(_1355) * 0.25) / _1389, 0.0, 1.0), 0.0, 1.0);
                        float _1427 = 1.0 - _1414;
                        vec3 _1452 = (((((_1200 * lightColor[_1163].xyz) * max(((_1341 * _1341) + dot(_335, _1340)) / (_1341 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_1355, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_1163].xyz * clamp(dot((-_1387) / _1391, lightAim[_1163].xyz), 0.0, 1.0)) / vec3(max(_1389 * _1389, 0.00999999977648258209228515625))) * _1406) * ((_353 + ((vec3(_886) - _353) * pow(1.0 - clamp(dot(_249, _1408), 0.0, 1.0), 5.0))) * min((((_1414 / (_1418 * _1418)) * _1421) * _1421) * (0.5 / max((_1406 * sqrt(((_355 * _355) * _1427) + _1414)) + (_355 * sqrt(((_1406 * _1406) * _1427) + _1414)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _1352;
                        _1454 = _1452 * _1352;
                        break;
                    } while(false);
                    _1671 = _1454;
                    break;
                }
                vec3 _1455 = lightPlace[_1163].xyz - pass_TEXCOORD0;
                float _1456 = dot(_1455, _1455);
                bool _1457 = _1186 == 3;
                float _1464;
                if (_1457)
                {
                    _1464 = max(length(lightSide[_1163].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _1464 = 0.0;
                }
                float _1465 = lightPlace[_1163].w + _1464;
                if (_1456 > (_1465 * _1465))
                {
                    _1671 = vec3(0.0);
                    break;
                }
                vec3 _1516;
                float _1517;
                vec3 _1518;
                if (_1457)
                {
                    vec3 _1474 = lightSide[_1163].xyz / vec3(_1464);
                    float _1475 = dot(_1455, _1474);
                    float _1482 = max(sqrt(max(_1456 - (_1475 * _1475), 0.0)), max(lightAim[_1163].w, 0.0500000007450580596923828125));
                    vec3 _1486 = lightPlace[_1163].xyz + (_1474 * clamp(-_1475, -_1464, _1464));
                    vec3 _1487 = _1486 - pass_TEXCOORD0;
                    float _1503 = dot(lightSide[_1163].xyz, _493);
                    _1516 = lightPlace[_1163].xyz + (lightSide[_1163].xyz * clamp(((dot(_493, _1455) * _1503) - dot(_1455, lightSide[_1163].xyz)) / max(dot(lightSide[_1163].xyz, lightSide[_1163].xyz) - (_1503 * _1503), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _1517 = ((atan((_1464 + _1475) / _1482) + atan((_1464 - _1475) / _1482)) / ((2.0 * _1464) * _1482)) * max(dot(_1487, _1487), max(lightAim[_1163].w * lightAim[_1163].w, 0.00999999977648258209228515625));
                    _1518 = _1486;
                }
                else
                {
                    _1516 = lightPlace[_1163].xyz;
                    _1517 = 1.0;
                    _1518 = lightPlace[_1163].xyz;
                }
                vec3 _1519 = _1518 - pass_TEXCOORD0;
                float _1520 = dot(_1519, _1519);
                float _1522 = _1520 / (lightPlace[_1163].w * lightPlace[_1163].w);
                float _1525 = clamp(1.0 - (_1522 * _1522), 0.0, 1.0);
                vec3 _1532 = (lightColor[_1163].xyz * ((_1525 * _1525) / max(_1520, max(lightAim[_1163].w * lightAim[_1163].w, 0.00999999977648258209228515625)))) * _1517;
                vec3 _1535 = _1519 * inversesqrt(max(_1520, 9.9999999747524270787835121154785e-07));
                vec3 _1548;
                if (_1186 == 1)
                {
                    float _1545 = clamp((dot(-_1535, lightAim[_1163].xyz) - lightSide[_1163].x) * lightSide[_1163].y, 0.0, 1.0);
                    _1548 = _1532 * (_1545 * _1545);
                }
                else
                {
                    _1548 = _1532;
                }
                bool _1553;
                if (lightAim[_1163].w <= 0.0)
                {
                    _1553 = _1186 != 3;
                }
                else
                {
                    _1553 = false;
                }
                if (_1553)
                {
                    float _1557 = clamp(dot(_335, _1535), 0.0, 1.0);
                    vec3 _1559 = normalize(_1535 + _249);
                    float _1561 = clamp(dot(_335, _1559), 0.0, 1.0);
                    float _1564 = _349 * _349;
                    float _1565 = _1564 * _1564;
                    float _1569 = (((_1561 * _1565) - _1561) * _1561) + 1.0;
                    float _1571 = _1564 / clamp(_1564, 0.0, 1.0);
                    float _1577 = 1.0 - _1565;
                    _1671 = (_1548 * _1557) * (_1200 + ((_353 + ((vec3(_886) - _353) * pow(1.0 - clamp(dot(_249, _1559), 0.0, 1.0), 5.0))) * min((((_1565 / (_1569 * _1569)) * _1571) * _1571) * (0.5 / max((_1557 * sqrt(((_355 * _355) * _1577) + _1565)) + (_355 * sqrt(((_1557 * _1557) * _1577) + _1565)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _1602 = _1516 - pass_TEXCOORD0;
                vec3 _1605 = (_493 * dot(_1602, _493)) - _1602;
                vec3 _1612 = _1602 + (_1605 * clamp(lightAim[_1163].w * inversesqrt(max(dot(_1605, _1605), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _1614 = max(length(_1612), 0.001000000047497451305389404296875);
                vec3 _1620 = _1612 / vec3(_1614);
                float _1625 = clamp(dot(_335, _1620), 0.0, 1.0);
                vec3 _1627 = normalize(_1620 + _249);
                float _1629 = clamp(dot(_335, _1627), 0.0, 1.0);
                float _1632 = _349 * _349;
                float _1633 = _1632 * _1632;
                float _1637 = (((_1629 * _1633) - _1629) * _1629) + 1.0;
                float _1640 = _1632 / clamp(_1632 + clamp((lightAim[_1163].w * 0.5) / _1614, 0.0, 1.0), 0.0, 1.0);
                float _1646 = 1.0 - _1633;
                _1671 = ((_1548 * clamp(dot(_335, _1535), 0.0, 1.0)) * _1200) + ((_1548 * _1625) * ((_353 + ((vec3(_886) - _353) * pow(1.0 - clamp(dot(_249, _1627), 0.0, 1.0), 5.0))) * min((((_1633 / (_1637 * _1637)) * _1640) * _1640) * (0.5 / max((_1625 * sqrt(((_355 * _355) * _1646) + _1633)) + (_355 * sqrt(((_1625 * _1625) * _1646) + _1633)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _1677;
            if (_1189 >= 0)
            {
                _1677 = any(greaterThan(_1671, vec3(0.0)));
            }
            else
            {
                _1677 = false;
            }
            vec3 _1859;
            if (_1677)
            {
                float _1857;
                do
                {
                    vec3 _1684 = pass_TEXCOORD0 - lightPlace[_1163].xyz;
                    float _1693 = ((2.0 * lightShadowPlace[_1189].w) * length(_1684)) / (lightShadowPlace[_1189].z / lightShadowTexel);
                    vec3 _1703 = _1684 + ((_335 * _1693) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_335, -normalize(_1684)), 0.0, 1.0)))));
                    bool _1709;
                    if (_1186 != 0)
                    {
                        _1709 = _1186 == 3;
                    }
                    else
                    {
                        _1709 = true;
                    }
                    vec3 _1787;
                    vec2 _1788;
                    if (_1709)
                    {
                        int _1778;
                        vec3 _1779;
                        do
                        {
                            vec3 _1727 = abs(_1703);
                            float _1728 = _1727.x;
                            float _1729 = _1727.y;
                            bool _1735;
                            if (_1728 >= _1729)
                            {
                                _1735 = _1728 >= _1727.z;
                            }
                            else
                            {
                                _1735 = false;
                            }
                            if (_1735)
                            {
                                bool _1739 = _1703.x > 0.0;
                                float _1747;
                                if (_1739)
                                {
                                    _1747 = _1703.z;
                                }
                                else
                                {
                                    _1747 = -_1703.z;
                                }
                                _1778 = _1739 ? 0 : 1;
                                _1779 = vec3(_1747, _1703.y, _1728);
                                break;
                            }
                            float _1750 = _1727.z;
                            if (_1729 >= _1750)
                            {
                                bool _1755 = _1703.y > 0.0;
                                float _1763;
                                if (_1755)
                                {
                                    _1763 = _1703.x;
                                }
                                else
                                {
                                    _1763 = -_1703.x;
                                }
                                _1778 = _1755 ? 2 : 3;
                                _1779 = vec3(_1763, _1703.z, _1729);
                                break;
                            }
                            bool _1767 = _1703.z > 0.0;
                            float _1775;
                            if (_1767)
                            {
                                _1775 = -_1703.x;
                            }
                            else
                            {
                                _1775 = _1703.x;
                            }
                            _1778 = _1767 ? 4 : 5;
                            _1779 = vec3(_1775, _1703.y, _1750);
                            break;
                        } while(false);
                        _1787 = _1779;
                        _1788 = lightShadowPlace[_1189].xy + (vec2(float(_1778 - 3 * (_1778 / 3)), float(_1778 / 3)) * lightShadowPlace[_1189].z);
                    }
                    else
                    {
                        bvec3 _1716 = bvec3(abs(lightAim[_1163].y) > 0.9900000095367431640625);
                        vec3 _1719 = normalize(cross(lightAim[_1163].xyz, vec3(_1716.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1716.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1716.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _1787 = vec3(dot(_1703, _1719), dot(_1703, cross(_1719, lightAim[_1163].xyz)), dot(_1703, lightAim[_1163].xyz));
                        _1788 = lightShadowPlace[_1189].xy;
                    }
                    if (_1787.z <= 0.0500000007450580596923828125)
                    {
                        _1857 = 1.0;
                        break;
                    }
                    vec2 _1798 = ((_1787.xy / vec2(_1787.z * lightShadowPlace[_1189].w)) * 0.5) + vec2(0.5);
                    bool _1806;
                    if (!any(lessThan(_1798, vec2(0.0))))
                    {
                        _1806 = any(greaterThan(_1798, vec2(1.0)));
                    }
                    else
                    {
                        _1806 = true;
                    }
                    if (_1806)
                    {
                        _1857 = 1.0;
                        break;
                    }
                    float _1816 = (lightPlace[_1163].w / (lightPlace[_1163].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_1787.z - (_1693 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _1817 = vec2(lightShadowTexel);
                    vec2 _1818 = _1788 + _1817;
                    vec2 _1821 = (_1788 + vec2(lightShadowPlace[_1189].z)) - _1817;
                    vec2 _1823 = _1788 + (_1798 * lightShadowPlace[_1189].z);
                    float _1824 = lightShadowTexel * 1.7000000476837158203125;
                    float _1832;
                    _1832 = textureLod(lightShadowMap, vec3(clamp(_1823, _1818, _1821), _1816), 0.0) * 1.5;
                    for (int _1835 = 0; _1835 < 8; )
                    {
                        float _1841 = (float(_1835) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _1832 += textureLod(lightShadowMap, vec3(clamp(_1823 + ((vec2(cos(_1841), sin(_1841)) * (((_1835 - 2 * (_1835 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _1824), _1818, _1821), _1816), 0.0);
                        _1835++;
                        continue;
                    }
                    _1857 = _1832 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _1859 = _1671 * _1857;
            }
            else
            {
                _1859 = _1671;
            }
            _1161 = _1160 + _1859;
            _1160 = _1161;
            _1163++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1878;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1871 = texture(texture5, pass_TEXCOORD1).xyz;
        _1878 = surfaceGlow.xyz * (_1871 * ((_1871 * ((_1871 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1878 = surfaceGlow.xyz;
    }
    vec3 _1882 = (_1160 + _1878) * exposure;
    vec3 _1920;
    if (isUnbounded != 0)
    {
        _1920 = _1882;
    }
    else
    {
        vec3 _1919;
        do
        {
            float _1895 = max(_1882.x, max(_1882.y, _1882.z));
            if (_1895 < 0.7599999904632568359375)
            {
                _1919 = _1882;
                break;
            }
            float _1901 = 1.0 - (0.0576000027358531951904296875 / (_1895 + (-0.519999980926513671875)));
            _1919 = mix(mix(vec3(_1901), (_1882 * _1901) / vec3(_1895), vec3(1.0 / ((0.1500000059604644775390625 * (_1895 - _1901)) + 1.0))), mix(_1882, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1882, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1882)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1920 = _1919;
    }
    finalColor = vec4(max((pow(max(_1920, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _229);
}
