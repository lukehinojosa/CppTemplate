// Made from lit_plain_mist_rooms_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 8299e412ad9cfa13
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
        vec3 _309 = dFdx(pass_TEXCOORD0);
        vec2 _311 = dFdx(pass_TEXCOORD1);
        vec2 _312 = dFdy(pass_TEXCOORD1);
        vec3 _313 = cross(dFdy(pass_TEXCOORD0), _255);
        vec3 _314 = cross(_255, _309);
        vec3 _319 = (_313 * _311.x) + (_314 * _312.x);
        vec3 _324 = (_313 * _311.y) + (_314 * _312.y);
        float _333 = inversesqrt(max(max(dot(_319, _319), dot(_324, _324)), 9.9999996826552253889678874634872e-21)) * ((dot(_309, _313) < 0.0) ? (-1.0) : 1.0);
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
    vec3 _363 = mix(vec3(0.039999999105930328369140625), _250, vec3(_272));
    vec3 _368 = normalize(sunDirection);
    float _369 = _359 * _359;
    float _370 = max(_369, 0.02999999932944774627685546875);
    vec3 _371 = _345 * _345;
    vec3 _395 = (((ambientCube[int(_345.x < 0.0)] * _371.x) + (ambientCube[(_345.y < 0.0) ? 3 : 2] * _371.y)) + (ambientCube[(_345.z < 0.0) ? 5 : 4] * _371.z)).xyz;
    float _443;
    vec3 _444;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _404 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _409 = _255 * _255;
        vec3 _437 = ((_404 * _404) * bakedRange) * clamp(_395 / max((((ambientCube[int(_255.x < 0.0)] * _409.x) + (ambientCube[(_255.y < 0.0) ? 3 : 2] * _409.y)) + (ambientCube[(_255.z < 0.0) ? 5 : 4] * _409.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _443 = clamp(dot(_437, vec3(0.333000004291534423828125)) / max(dot(_395, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _444 = _437;
    }
    else
    {
        _443 = 1.0;
        _444 = _395;
    }
    vec3 _446 = reflect(-_259, _345);
    vec4 _448 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _359) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _449 = _448.x;
    vec2 _459 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_449 * _449, exp2((-9.27999973297119140625) * max(dot(_345, _259), 0.001000000047497451305389404296875))) * _449) + _448.y)) + _448.zw;
    vec3 _667;
    do
    {
        vec3 _614;
        bool _615;
        int _473 = 0;
        for (;;)
        {
            bool _484;
            if (_473 < 4)
            {
                _484 = _473 < roomCount;
            }
            else
            {
                _484 = false;
            }
            if (_484)
            {
                bool _500;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_473].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _500 = all(lessThan(pass_TEXCOORD0, roomHigh[_473].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _500 = false;
                }
                if (_500)
                {
                    float _507 = _446.x;
                    float _514;
                    if (_507 < 0.0)
                    {
                        _514 = min(_507, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _514 = max(_507, 9.9999997473787516355514526367188e-06);
                    }
                    float _515 = _446.y;
                    float _522;
                    if (_515 < 0.0)
                    {
                        _522 = min(_515, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _522 = max(_515, 9.9999997473787516355514526367188e-06);
                    }
                    float _523 = _446.z;
                    float _530;
                    if (_523 < 0.0)
                    {
                        _530 = min(_523, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _530 = max(_523, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _531 = vec3(_514, _522, _530);
                    vec3 _539 = max((roomLow[_473].xyz - pass_TEXCOORD0) / _531, (roomHigh[_473].xyz - pass_TEXCOORD0) / _531);
                    vec3 _552 = normalize((pass_TEXCOORD0 + (_531 * max(min(_539.x, min(_539.y, _539.z)), 0.0))) - roomPlace[_473].xyz);
                    float _556 = exp2(-floor((clamp((_359 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _562 = reflectionSize * _556;
                    vec3 _572 = _552 / vec3((abs(_552.x) + abs(_552.y)) + abs(_552.z));
                    vec2 _590;
                    if (_572.y >= 0.0)
                    {
                        _590 = _572.xz;
                    }
                    else
                    {
                        _590 = (vec2(1.0) - abs(_572.zx)) * vec2((_572.x < 0.0) ? (-1.0) : 1.0, (_572.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _614 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _556), float(_473)) + ((((((_590 * 0.5) + vec2(0.5)) * (_562 - 2.0)) + vec2(1.0)) / vec2(_562)) * _556)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _443, clamp(_359 * 2.0, 0.0, 1.0));
                    _615 = true;
                    break;
                }
                _473++;
                continue;
            }
            else
            {
                _614 = _213;
                _615 = false;
                break;
            }
        }
        if (_615)
        {
            _667 = _614;
            break;
        }
        vec3 _665;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _624 = _446 * _446;
                _665 = (((ambientCube[int(_446.x < 0.0)] * _624.x) + (ambientCube[(_446.y < 0.0) ? 3 : 2] * _624.y)) + (ambientCube[(_446.z < 0.0) ? 5 : 4] * _624.z)).xyz;
                break;
            }
            float _653 = _446.y;
            _665 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_653, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _369, 0.0199999995529651641845703125 + _369, _653)));
            break;
        } while(false);
        _667 = _665 * _443;
        break;
    } while(false);
    vec3 _670 = ((_444 * _361) + (_667 * ((_363 * _459.x) + vec3(_459.y * clamp(50.0 * _363.y, 0.0, 1.0))))) * _293;
    vec3 _993;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _916;
        do
        {
            vec3 _685 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _686 = dFdx(_685);
            vec3 _687 = dFdy(_685);
            if (shadowsEnabled == 0)
            {
                _916 = 0.0;
                break;
            }
            float _693 = dot(_255, _368);
            if (_693 <= 0.0)
            {
                _916 = 1.0;
                break;
            }
            float _697 = _685.z;
            if (_697 > 1.0)
            {
                _916 = 0.0;
                break;
            }
            float _704 = 1.0 - (32.0 * shadowTexel);
            vec2 _708 = _685.xy - vec2(0.5);
            vec2 _713 = abs((_708 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _717 = max(_713.x, _713.y) * 2.0;
            bool _724;
            if (_717 >= _704)
            {
                _724 = shadowCount > 1;
            }
            else
            {
                _724 = false;
            }
            int _725 = int(_724);
            bool _726 = false;
            bool _727 = true;
            float _743;
            if (!_724)
            {
                _743 = _717;
            }
            else
            {
                vec2 _738 = abs((_708 * shadowAreas[1].x) + shadowAreas[1].yz);
                _743 = max(_738.x, _738.y) * 2.0;
            }
            if (_743 >= _704)
            {
                _916 = 0.0;
                break;
            }
            float _752 = _686.x;
            float _753 = _687.y;
            float _755 = _686.y;
            float _756 = _687.x;
            float _759 = _686.z;
            float _761 = _687.z;
            vec3 _791 = vec3(_686.xy * shadowAreas[_725].x, _759);
            vec3 _796 = vec3(_687.xy * shadowAreas[_725].x, _761);
            int _799 = 0;
            int _800 = 0;
            float _806 = shadowTexel * 0.75;
            float _807 = _697 - ((shadowTexelDepth / shadowAreas[_725].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_693 * _693, 1.0)) / _693, ((length(vec2((_759 * _753) - (_755 * _761), (_752 * _761) - (_759 * _756))) / max(abs((_752 * _753) - (_755 * _756)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _813 = abs(_791.xy) + abs(_796.xy);
            float _817 = max(max(_813.x, _813.y), 1.0000000116860974230803549289703e-07);
            float _820 = min(1.0, (10.0 * shadowTexel) / _817);
            float _821 = 0.560000002384185791015625 * _820;
            vec3 _822 = _791 * _821;
            float _823 = 0.189999997615814208984375 * _820;
            vec3 _824 = _791 * _823;
            vec3 _825 = _796 * _821;
            vec3 _826 = _796 * _823;
            float _828 = shadowTexel * (-0.75);
            vec3 _830 = (_824 + _825) + vec3(_828, _828, 0.0);
            vec2 _834 = vec2(float(_725 - 2 * (_725 / 2)), 0.0) + vec3(((_708 * shadowAreas[_725].x) + vec2(0.5)) + shadowAreas[_725].yz, _807).xy;
            vec3 _847 = (_822 - _826) + vec3(_806, _828, 0.0);
            vec3 _861 = (_826 - _822) + vec3(_828, _806, 0.0);
            vec3 _875 = (vec3(_806, _806, 0.0) - _824) - _825;
            float _888 = 2.5 * shadowTexel;
            float _899 = clamp(((((((textureLod(shadowMap, vec3((_834 + _830.xy) * shadowSpace, _807 + min(_830.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_834 + _847.xy) * shadowSpace, _807 + min(_847.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_834 + _861.xy) * shadowSpace, _807 + min(_861.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_834 + _875.xy) * shadowSpace, _807 + min(_875.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _888 / clamp(1.5 * _817, shadowTexel * 0.3125, _888), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _900 = 2;
            int _901 = 1;
            float _915;
            if ((_724 ? 2 : 1) < shadowCount)
            {
                _915 = 1.0 - _899;
            }
            else
            {
                _915 = (1.0 - _899) * clamp((_704 - _743) * 8.3333339691162109375, 0.0, 1.0);
            }
            _916 = _915;
            break;
        } while(false);
        vec3 _921 = normalize(_368 + _259);
        vec3 _922 = cross(_345, _921);
        float _924 = clamp(dot(_368, _921), 0.0, 1.0);
        float _927 = clamp(dot(_345, _921), 0.0, 1.0) * _370;
        float _931 = _370 / (dot(_922, _922) + (_927 * _927));
        float _989;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _989 = 1.0;
                break;
            }
            vec2 _966 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _968 = abs(_966 - vec2(0.5));
            _989 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _966, 0.0).x, clamp((0.5 - max(_968.x, _968.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _993 = _670 + (((sunColor * clamp(dot(_345, _368), 0.0, 1.0)) * (_361 + (_363 * min((_931 * _931) / (max(_924 * _924, 0.100000001490116119384765625) * ((_370 * 4.0) + 2.0)), 64.0)))) * ((1.0 - _916) * _989));
    }
    else
    {
        _993 = _670;
    }
    vec3 _995;
    _995 = _993;
    vec3 _996;
    int _998 = 0;
    for (;;)
    {
        bool _1008;
        if (_998 < 32)
        {
            _1008 = _998 < lightCount;
        }
        else
        {
            _1008 = false;
        }
        if (_1008)
        {
            vec3 _1013 = lightPlace[_998].xyz - pass_TEXCOORD0;
            float _1014 = dot(_1013, _1013);
            float _1017 = lightPlace[_998].w * lightPlace[_998].w;
            if (_1014 < _1017)
            {
                int _1028 = int(lightColor[_998].w);
                int _1029 = _1028 & 3;
                vec3 _1042;
                if (_1029 >= 2)
                {
                    _1042 = _1013 + (lightSide[_998].xyz * clamp((-dot(_1013, lightSide[_998].xyz)) / max(dot(lightSide[_998].xyz, lightSide[_998].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1042 = _1013;
                }
                float _1043 = dot(_1042, _1042);
                vec3 _1046 = _1042 * inversesqrt(max(_1043, 9.9999999747524270787835121154785e-07));
                float _1047 = _1014 / _1017;
                float _1050 = clamp(1.0 - (_1047 * _1047), 0.0, 1.0);
                float _1056 = (_1050 * _1050) / max(_1043, max(lightAim[_998].w * lightAim[_998].w, 0.00999999977648258209228515625));
                float _1080;
                if (_1029 == 1)
                {
                    float _1068 = clamp((dot(-_1046, lightAim[_998].xyz) - lightSide[_998].x) * lightSide[_998].y, 0.0, 1.0);
                    _1080 = _1056 * (_1068 * _1068);
                }
                else
                {
                    float _1079;
                    if (_1029 == 2)
                    {
                        _1079 = _1056 * clamp(-dot(_1046, lightAim[_998].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1079 = _1056;
                    }
                    _1080 = _1079;
                }
                bvec3 _1083 = bvec3((_1028 & 64) != 0);
                vec3 _1091 = normalize(_1046 + _259);
                vec3 _1092 = cross(_345, _1091);
                float _1094 = clamp(dot(_1046, _1091), 0.0, 1.0);
                float _1097 = clamp(dot(_345, _1091), 0.0, 1.0) * _370;
                float _1101 = _370 / (dot(_1092, _1092) + (_1097 * _1097));
                _996 = _995 + ((min(lightColor[_998].xyz * _1080, vec3(1000.0)) * clamp(dot(_345, _1046), 0.0, 1.0)) * (vec3(_1083.x ? vec3(0.0).x : _361.x, _1083.y ? vec3(0.0).y : _361.y, _1083.z ? vec3(0.0).z : _361.z) + (_363 * min((_1101 * _1101) / (max(_1094 * _1094, 0.100000001490116119384765625) * ((_370 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _996 = _995;
            }
            _995 = _996;
            _998++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1133;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1126 = texture(texture5, pass_TEXCOORD1).xyz;
        _1133 = surfaceGlow.xyz * (_1126 * ((_1126 * ((_1126 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1133 = surfaceGlow.xyz;
    }
    vec3 _1137 = (_995 + _1133) * exposure;
    vec3 _1210;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1210 = _1137;
            break;
        }
        vec3 _1145 = pass_TEXCOORD0 - viewPos;
        float _1147 = max(length(_1145), 0.001000000047497451305389404296875);
        float _1149 = dot(_1145, sunDirection) / _1147;
        float _1152 = airAhead * airAhead;
        float _1158 = inversesqrt(max((1.0 + _1152) - ((2.0 * airAhead) * _1149), 9.9999997473787516355514526367188e-05));
        float _1187 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1190 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1191 = _1190 - _1187;
        float _1205;
        if (abs(_1191) > 0.001000000047497451305389404296875)
        {
            _1205 = (exp(-_1187) - exp(-_1190)) / _1191;
        }
        else
        {
            _1205 = exp(-_1187);
        }
        _1210 = mix(((airEven * (1.0 + (_1149 * _1149))) + (airForward * ((((1.0 - _1152) * _1158) * _1158) * _1158))) + airAround, _1137, exp((-airHides) * (_1147 * _1205)));
        break;
    } while(false);
    vec3 _1248;
    if (isUnbounded != 0)
    {
        _1248 = _1210;
    }
    else
    {
        vec3 _1247;
        do
        {
            float _1223 = max(_1210.x, max(_1210.y, _1210.z));
            if (_1223 < 0.7599999904632568359375)
            {
                _1247 = _1210;
                break;
            }
            float _1229 = 1.0 - (0.0576000027358531951904296875 / (_1223 + (-0.519999980926513671875)));
            _1247 = mix(mix(vec3(_1229), (_1210 * _1229) / vec3(_1223), vec3(1.0 / ((0.1500000059604644775390625 * (_1223 - _1229)) + 1.0))), mix(_1210, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1210, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1210)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1248 = _1247;
    }
    bool _1253;
    vec3 _1271;
    do
    {
        _1253 = mistAhead.w <= 0.0;
        if (_1253)
        {
            _1271 = viewPos;
            break;
        }
        vec3 _1258 = pass_TEXCOORD0 - mistEye;
        _1271 = mistEye + (_1258 * min(1.0 / max(dot(_1258, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1343;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1343 = _1248;
            break;
        }
        vec3 _1279 = pass_TEXCOORD0 - _1271;
        float _1284 = sqrt(dot(_1279, _1279) * dot(sunDirection.xz, sunDirection.xz));
        float _1293;
        if (_1284 > 9.9999997473787516355514526367188e-05)
        {
            _1293 = clamp(dot(_1279.xz, sunDirection.xz) / _1284, 0.0, 1.0);
        }
        else
        {
            _1293 = 0.0;
        }
        float _1320 = max((_1271.y - fogFloor) * fogThinning, -4.0);
        float _1323 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1324 = _1323 - _1320;
        float _1338;
        if (abs(_1324) > 0.001000000047497451305389404296875)
        {
            _1338 = (exp(-_1320) - exp(-_1323)) / _1324;
        }
        else
        {
            _1338 = exp(-_1320);
        }
        _1343 = mix(mix(fogColor, fogSunColor, vec3(_1293)) + (fogGlow * pow(clamp(dot(normalize(_1279), sunDirection), 0.0, 1.0), 12.0)), _1248, vec3(exp(((-fogThickness) * length(_1279)) * _1338)));
        break;
    } while(false);
    vec3 _1477;
    do
    {
        if (_1253)
        {
            _1477 = _1343;
            break;
        }
        vec3 _1350 = pass_TEXCOORD0 - mistEye;
        float _1354 = dot(_1350, mistAhead.xyz);
        vec2 _1368 = vec2(0.5) + ((vec2(dot(_1350, mistAcross.xyz), dot(_1350, mistUpward.xyz)) * 0.5) / vec2(max(_1354, 9.9999997473787516355514526367188e-05)));
        float _1376 = sqrt(clamp(_1354 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1379 = floor(_1376 + (-0.5));
        float _1380 = (_1376 - 1.0) - _1379;
        float _1381 = _1379 - 1.0;
        vec4 _1406;
        do
        {
            if (_1381 < 0.0)
            {
                _1406 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1396 = mistTile.xy * 0.5;
            _1406 = textureLod(mistMap, (vec2(_1381 - mistTile.z * trunc(_1381 / mistTile.z), floor(_1381 / mistTile.z)) + clamp(_1368, _1396, vec2(1.0) - _1396)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1407 = 0.5 - _1380;
        float _1413 = min(_1379 + 1.0, mistUpward.w - 1.0);
        vec4 _1438;
        do
        {
            if (_1413 < 0.0)
            {
                _1438 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1428 = mistTile.xy * 0.5;
            _1438 = textureLod(mistMap, (vec2(_1413 - mistTile.z * trunc(_1413 / mistTile.z), floor(_1413 / mistTile.z)) + clamp(_1368, _1428, vec2(1.0) - _1428)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1439 = 0.5 + _1380;
        vec4 _1467;
        do
        {
            if (_1379 < 0.0)
            {
                _1467 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1457 = mistTile.xy * 0.5;
            _1467 = textureLod(mistMap, (vec2(_1379 - mistTile.z * trunc(_1379 / mistTile.z), floor(_1379 / mistTile.z)) + clamp(_1368, _1457, vec2(1.0) - _1457)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1472 = ((_1406 * ((0.5 * _1407) * _1407)) + (_1467 * (0.75 - (_1380 * _1380)))) + (_1438 * ((0.5 * _1439) * _1439));
        _1477 = (_1343 * _1472.w) + _1472.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1477, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _239);
}
