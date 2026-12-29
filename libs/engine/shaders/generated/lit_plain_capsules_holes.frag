// Made from lit_plain_capsules_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 3fa95fe457fdd126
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
uniform vec4 surfaceWet;
uniform float surfaceWetness;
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
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2D texture5;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _232 = texture(texture0, pass_TEXCOORD1);
    vec4 _237 = (_232 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _238 = _237.w;
    if (_238 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _244 = _237.xyz;
    vec3 _249 = _244 * ((_244 * ((_244 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _254 = normalize(pass_TEXCOORD3);
    vec3 _258 = normalize(viewPos - pass_TEXCOORD0);
    float _271;
    if ((surfaceMaps & 1) != 0)
    {
        _271 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _271 = surfaceNumbers.x;
    }
    float _282;
    if ((surfaceMaps & 4) != 0)
    {
        _282 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _282 = surfaceNumbers.y;
    }
    float _292;
    if ((surfaceMaps & 8) != 0)
    {
        _292 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _292 = 1.0;
    }
    vec3 _344;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _307 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _308 = dFdx(pass_TEXCOORD1);
        vec2 _309 = dFdy(pass_TEXCOORD1);
        vec3 _310 = dFdx(pass_TEXCOORD0);
        vec3 _312 = cross(dFdy(pass_TEXCOORD0), _254);
        vec3 _313 = cross(_254, _310);
        vec3 _318 = (_312 * _308.x) + (_313 * _309.x);
        vec3 _323 = (_312 * _308.y) + (_313 * _309.y);
        float _332 = inversesqrt(max(max(dot(_318, _318), dot(_323, _323)), 9.9999996826552253889678874634872e-21)) * ((dot(_310, _312) < 0.0) ? (-1.0) : 1.0);
        _344 = normalize((((_318 * _332) * _307.x) - ((_323 * _332) * _307.y)) + (_254 * _307.z));
    }
    else
    {
        _344 = _254;
    }
    vec3 _392;
    float _393;
    if (surfaceWetness > 0.0)
    {
        vec3 _350 = pass_TEXCOORD0 * 9.0;
        float _351 = _350.x;
        float _352 = _350.z;
        float _360 = _350.y;
        float _385 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_351 + (2.099999904632568359375 * sin(_352 * 0.699999988079071044921875))) + sin((_352 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_351 * 0.800000011920928955078125) + _360)))) + (0.5 * sin(((_351 + _352) * 2.900000095367431640625) + (_360 * 2.0)))) * 0.01200000010430812835693359375)));
        _392 = _249 * mix(1.0, 0.5, _385 * (1.0 - _271));
        _393 = mix(_282, min(_282, 0.180000007152557373046875), _385);
    }
    else
    {
        _392 = _249;
        _393 = _282;
    }
    float _394 = clamp(_393, 0.07999999821186065673828125, 1.0);
    vec3 _395 = dFdx(_344);
    vec3 _396 = dFdy(_344);
    float _401 = _394 * _394;
    float _407 = sqrt(sqrt(clamp((_401 * _401) + min(0.25 * (dot(_395, _395) + dot(_396, _396)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _409 = _392 * (1.0 - _271);
    vec3 _416 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _392, vec3(_271));
    vec3 _421 = normalize(sunDirection);
    float _422 = _407 * _407;
    float _423 = max(_422, 0.02999999932944774627685546875);
    vec3 _424 = _344 * _344;
    float _430 = _424.x;
    float _437 = _424.y;
    float _445 = _424.z;
    vec3 _448 = (((ambientCube[int(_344.x < 0.0)] * _430) + (ambientCube[(_344.y < 0.0) ? 3 : 2] * _437)) + (ambientCube[(_344.z < 0.0) ? 5 : 4] * _445)).xyz;
    float _496;
    vec3 _497;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _457 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _462 = _254 * _254;
        vec3 _490 = ((_457 * _457) * bakedRange) * clamp(_448 / max((((ambientCube[int(_254.x < 0.0)] * _462.x) + (ambientCube[(_254.y < 0.0) ? 3 : 2] * _462.y)) + (ambientCube[(_254.z < 0.0) ? 5 : 4] * _462.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _496 = clamp(dot(_490, vec3(0.333000004291534423828125)) / max(dot(_448, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _497 = _490;
    }
    else
    {
        _496 = 1.0;
        _497 = _448;
    }
    vec3 _503 = reflect(-_258, _344);
    vec4 _505 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _407) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _506 = _505.x;
    vec2 _516 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_506 * _506, exp2((-9.27999973297119140625) * max(dot(_344, _258), 0.001000000047497451305389404296875))) * _506) + _505.y)) + _505.zw;
    float _527;
    _527 = 0.0;
    float _528;
    int _530 = 0;
    for (;;)
    {
        bool _540;
        if (_530 < 16)
        {
            _540 = _530 < capsuleCount;
        }
        else
        {
            _540 = false;
        }
        if (_540)
        {
            vec3 _545 = capsuleBodies[_530].xyz - pass_TEXCOORD0;
            if (dot(_545, _545) > (capsuleBodies[_530].w * capsuleBodies[_530].w))
            {
                _528 = _527;
                int _531 = _530 + 1;
                _527 = _528;
                _530 = _531;
                continue;
            }
            int _555 = int(capsuleParts[_530].x);
            int _558 = int(capsuleParts[_530].y);
            float _560;
            _560 = _527;
            float _561;
            int _563 = _555;
            for (;;)
            {
                bool _572;
                if (_563 < (_555 + _558))
                {
                    _572 = _563 < 96;
                }
                else
                {
                    _572 = false;
                }
                if (_572)
                {
                    vec3 _582 = ((capsuleFrom[_563].xyz + capsuleTo[_563].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_582, _582) < (capsuleTo[_563].w * capsuleTo[_563].w))
                    {
                        vec3 _591 = capsuleFrom[_563].xyz - pass_TEXCOORD0;
                        vec3 _592 = capsuleTo[_563].xyz - pass_TEXCOORD0;
                        vec3 _593 = _592 - _591;
                        float _595 = max(dot(_593, _593), 9.9999999392252902907785028219223e-09);
                        float _598 = (-dot(_591, _593)) / _595;
                        vec3 _601 = _591 + (_593 * clamp(_598, 0.0, 1.0));
                        float _603 = max(length(_601), capsuleFrom[_563].w);
                        float _608 = inversesqrt(_595);
                        vec3 _609 = _593 * _608;
                        float _611 = max(length(_591), capsuleFrom[_563].w);
                        float _613 = max(length(_592), capsuleFrom[_563].w);
                        float _639 = capsuleTo[_563].w - ((0.5 * _595) * _608);
                        _561 = _560 + ((clamp((((dot(_344, _591) / _611) + (dot(_344, _592) / _613)) + ((2.0 * dot(_344, _601)) / _603)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _603) * _603) / max(_639 * _639, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_563].w * capsuleFrom[_563].w) / (_603 * _603)) + (((0.6366198062896728515625 * capsuleFrom[_563].w) / max(length(_591 + (_593 * _598)), capsuleFrom[_563].w)) * abs((dot(_592, _609) / _613) - (dot(_591, _609) / _611)))));
                    }
                    else
                    {
                        _561 = _560;
                    }
                    _560 = _561;
                    _563++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _528 = _560;
            int _531 = _530 + 1;
            _527 = _528;
            _530 = _531;
            continue;
        }
        else
        {
            break;
        }
    }
    float _653 = _292 * exp(-_527);
    vec3 _703;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _662 = _503 * _503;
            _703 = (((ambientCube[int(_503.x < 0.0)] * _662.x) + (ambientCube[(_503.y < 0.0) ? 3 : 2] * _662.y)) + (ambientCube[(_503.z < 0.0) ? 5 : 4] * _662.z)).xyz;
            break;
        }
        float _691 = _503.y;
        _703 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_691, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _422, 0.0199999995529651641845703125 + _422, _691)));
        break;
    } while(false);
    vec3 _707 = (((_497 * (1.0 + surfaceMoreSky)) * _409) + ((_703 * _496) * ((_416 * _516.x) + vec3(_516.y * clamp(50.0 * _416.y, 0.0, 1.0))))) * _653;
    vec3 _739;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _713 = -_344;
        _739 = _707 + ((((((ambientCube[int(_713.x < 0.0)] * _430) + (ambientCube[(_713.y < 0.0) ? 3 : 2] * _437)) + (ambientCube[(_713.z < 0.0) ? 5 : 4] * _445)).xyz * surfaceGlow.w) * _409) * _653);
    }
    else
    {
        _739 = _707;
    }
    vec3 _1230;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _754;
        int _758;
        float _985;
        do
        {
            _754 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _755 = dFdx(_754);
            vec3 _756 = dFdy(_754);
            _758 = shadowsEnabled;
            if (_758 == 0)
            {
                _985 = 0.0;
                break;
            }
            float _762 = dot(_254, _421);
            if (_762 <= 0.0)
            {
                _985 = 1.0;
                break;
            }
            if (_754.z > 1.0)
            {
                _985 = 0.0;
                break;
            }
            float _773 = 1.0 - (32.0 * shadowTexel);
            vec2 _777 = _754.xy - vec2(0.5);
            vec2 _782 = abs((_777 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _786 = max(_782.x, _782.y) * 2.0;
            bool _793;
            if (_786 >= _773)
            {
                _793 = shadowCount > 1;
            }
            else
            {
                _793 = false;
            }
            int _794 = int(_793);
            bool _795 = false;
            bool _796 = true;
            float _812;
            if (!_793)
            {
                _812 = _786;
            }
            else
            {
                vec2 _807 = abs((_777 * shadowAreas[1].x) + shadowAreas[1].yz);
                _812 = max(_807.x, _807.y) * 2.0;
            }
            if (_812 >= _773)
            {
                _985 = 0.0;
                break;
            }
            float _821 = _755.x;
            float _822 = _756.y;
            float _824 = _755.y;
            float _825 = _756.x;
            float _828 = _755.z;
            float _830 = _756.z;
            vec3 _860 = vec3(_755.xy * shadowAreas[_794].x, _828);
            vec3 _865 = vec3(_756.xy * shadowAreas[_794].x, _830);
            int _868 = 0;
            int _869 = 0;
            float _875 = shadowTexel * 0.75;
            float _876 = _754.z - ((shadowTexelDepth / shadowAreas[_794].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_762 * _762, 1.0)) / _762, ((length(vec2((_828 * _822) - (_824 * _830), (_821 * _830) - (_828 * _825))) / max(abs((_821 * _822) - (_824 * _825)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _882 = abs(_860.xy) + abs(_865.xy);
            float _886 = max(max(_882.x, _882.y), 1.0000000116860974230803549289703e-07);
            float _889 = min(1.0, (10.0 * shadowTexel) / _886);
            float _890 = 0.560000002384185791015625 * _889;
            vec3 _891 = _860 * _890;
            float _892 = 0.189999997615814208984375 * _889;
            vec3 _893 = _860 * _892;
            vec3 _894 = _865 * _890;
            vec3 _895 = _865 * _892;
            float _897 = shadowTexel * (-0.75);
            vec3 _899 = (_893 + _894) + vec3(_897, _897, 0.0);
            vec2 _903 = vec2(float(_794 - 2 * (_794 / 2)), 0.0) + vec3(((_777 * shadowAreas[_794].x) + vec2(0.5)) + shadowAreas[_794].yz, _876).xy;
            vec3 _916 = (_891 - _895) + vec3(_875, _897, 0.0);
            vec3 _930 = (_895 - _891) + vec3(_897, _875, 0.0);
            vec3 _944 = (vec3(_875, _875, 0.0) - _893) - _894;
            float _957 = 2.5 * shadowTexel;
            float _968 = clamp(((((((textureLod(shadowMap, vec3((_903 + _899.xy) * shadowSpace, _876 + min(_899.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_903 + _916.xy) * shadowSpace, _876 + min(_916.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_903 + _930.xy) * shadowSpace, _876 + min(_930.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_903 + _944.xy) * shadowSpace, _876 + min(_944.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _957 / clamp(1.5 * _886, shadowTexel * 0.3125, _957), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _969 = 2;
            int _970 = 1;
            float _984;
            if ((_793 ? 2 : 1) < shadowCount)
            {
                _984 = 1.0 - _968;
            }
            else
            {
                _984 = (1.0 - _968) * clamp((_773 - _812) * 8.3333339691162109375, 0.0, 1.0);
            }
            _985 = _984;
            break;
        } while(false);
        float _986 = 1.0 - _985;
        bool _993;
        if (_758 != 0)
        {
            _993 = shadowCount == 0;
        }
        else
        {
            _993 = true;
        }
        bool _999;
        if (!_993)
        {
            _999 = _754.z > 1.0;
        }
        else
        {
            _999 = true;
        }
        bool _1024;
        if (!_999)
        {
            int _1005 = shadowCount - 1;
            vec2 _1014 = abs(((_754.xy - vec2(0.5)) * shadowAreas[_1005].x) + shadowAreas[_1005].yz);
            _1024 = (max(_1014.x, _1014.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1024 = true;
        }
        float _1148;
        if (_1024)
        {
            float _1030 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1032;
            _1032 = 1.0;
            float _1033;
            int _1035 = 0;
            for (;;)
            {
                bool _1045;
                if (_1035 < 16)
                {
                    _1045 = _1035 < capsuleCount;
                }
                else
                {
                    _1045 = false;
                }
                if (_1045)
                {
                    vec3 _1050 = capsuleBodies[_1035].xyz - pass_TEXCOORD0;
                    vec3 _1054 = _1050 - (_421 * clamp(dot(_1050, _421), 0.0, 10000.0));
                    if (dot(_1054, _1054) > (capsuleParts[_1035].z * capsuleParts[_1035].z))
                    {
                        _1033 = _1032;
                        int _1036 = _1035 + 1;
                        _1032 = _1033;
                        _1035 = _1036;
                        continue;
                    }
                    int _1064 = int(capsuleParts[_1035].x);
                    int _1067 = int(capsuleParts[_1035].y);
                    float _1069;
                    _1069 = _1032;
                    float _1070;
                    int _1072 = _1064;
                    for (;;)
                    {
                        bool _1081;
                        if (_1072 < (_1064 + _1067))
                        {
                            _1081 = _1072 < 96;
                        }
                        else
                        {
                            _1081 = false;
                        }
                        if (_1081)
                        {
                            float _1146;
                            do
                            {
                                vec3 _1089 = capsuleFrom[_1072].xyz - pass_TEXCOORD0;
                                vec3 _1093 = capsuleTo[_1072].xyz - capsuleFrom[_1072].xyz;
                                float _1095 = max(dot(_1093, _1093), 9.9999999392252902907785028219223e-09);
                                float _1096 = dot(_421, _1093);
                                float _1098 = dot(_1093, _1089);
                                float _1100 = _1095 - (_1096 * _1096);
                                vec3 _1105 = _1089 + (_1093 * clamp((-_1098) / _1095, 0.0, 1.0));
                                if (dot(_1105, _1105) < ((2.25 * capsuleFrom[_1072].w) * capsuleFrom[_1072].w))
                                {
                                    _1146 = 1.0;
                                    break;
                                }
                                float _1121;
                                if (_1100 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1121 = clamp(((dot(_421, _1089) * _1095) - (_1096 * _1098)) / _1100, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1121 = 0.0;
                                }
                                vec3 _1127 = _1089 + (_1093 * clamp(((_1096 * _1121) - _1098) / _1095, 0.0, 1.0));
                                float _1129 = clamp(dot(_421, _1127), 0.0, 10000.0);
                                float _1130 = max(_1129, capsuleFrom[_1072].w);
                                float _1134 = length(_1127 - (_421 * _1129)) / _1130;
                                float _1135 = capsuleFrom[_1072].w / _1130;
                                _1146 = 1.0 - clamp((min(_1134 + _1135, _1030) - max(_1134 - _1135, -_1030)) / (2.0 * _1030), 0.0, 1.0);
                                break;
                            } while(false);
                            _1070 = _1069 * _1146;
                            _1069 = _1070;
                            _1072++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1033 = _1069;
                    int _1036 = _1035 + 1;
                    _1032 = _1033;
                    _1035 = _1036;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1148 = _986 * _1032;
        }
        else
        {
            _1148 = _986;
        }
        float _1149 = dot(_344, _421);
        vec3 _1152 = normalize(_421 + _258);
        vec3 _1153 = cross(_344, _1152);
        float _1155 = clamp(dot(_421, _1152), 0.0, 1.0);
        float _1158 = clamp(dot(_344, _1152), 0.0, 1.0) * _423;
        float _1162 = _423 / (dot(_1153, _1153) + (_1158 * _1158));
        float _1226;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1226 = 1.0;
                break;
            }
            vec2 _1203 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1205 = abs(_1203 - vec2(0.5));
            _1226 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1203, 0.0).x, clamp((0.5 - max(_1205.x, _1205.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1230 = _739 + ((((sunColor * clamp(_1149, 0.0, 1.0)) * (_409 + (_416 * min((_1162 * _1162) / (max(_1155 * _1155, 0.100000001490116119384765625) * ((_423 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _409) * (surfaceGlow.w * clamp(-_1149, 0.0, 1.0)))) * (_1148 * _1226));
    }
    else
    {
        _1230 = _739;
    }
    vec3 _1232;
    _1232 = _1230;
    vec3 _1233;
    int _1235 = 0;
    for (;;)
    {
        bool _1245;
        if (_1235 < 32)
        {
            _1245 = _1235 < lightCount;
        }
        else
        {
            _1245 = false;
        }
        if (_1245)
        {
            vec3 _1250 = lightPlace[_1235].xyz - pass_TEXCOORD0;
            float _1251 = dot(_1250, _1250);
            float _1254 = lightPlace[_1235].w * lightPlace[_1235].w;
            if (_1251 < _1254)
            {
                int _1266 = int(lightColor[_1235].w) & 3;
                vec3 _1279;
                if (_1266 >= 2)
                {
                    _1279 = _1250 + (lightSide[_1235].xyz * clamp((-dot(_1250, lightSide[_1235].xyz)) / max(dot(lightSide[_1235].xyz, lightSide[_1235].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1279 = _1250;
                }
                float _1280 = dot(_1279, _1279);
                vec3 _1283 = _1279 * inversesqrt(max(_1280, 9.9999999747524270787835121154785e-07));
                float _1284 = _1251 / _1254;
                float _1287 = clamp(1.0 - (_1284 * _1284), 0.0, 1.0);
                float _1293 = (_1287 * _1287) / max(_1280, max(lightAim[_1235].w * lightAim[_1235].w, 0.00999999977648258209228515625));
                float _1317;
                if (_1266 == 1)
                {
                    float _1305 = clamp((dot(-_1283, lightAim[_1235].xyz) - lightSide[_1235].x) * lightSide[_1235].y, 0.0, 1.0);
                    _1317 = _1293 * (_1305 * _1305);
                }
                else
                {
                    float _1316;
                    if (_1266 == 2)
                    {
                        _1316 = _1293 * clamp(-dot(_1283, lightAim[_1235].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1316 = _1293;
                    }
                    _1317 = _1316;
                }
                bvec3 _1326 = bvec3((int(lightColor[_1235].w) & 64) != 0);
                vec3 _1331 = normalize(_1283 + _258);
                vec3 _1332 = cross(_344, _1331);
                float _1334 = clamp(dot(_1283, _1331), 0.0, 1.0);
                float _1337 = clamp(dot(_344, _1331), 0.0, 1.0) * _423;
                float _1341 = _423 / (dot(_1332, _1332) + (_1337 * _1337));
                vec3 _1353 = (min(lightColor[_1235].xyz * _1317, vec3(1000.0)) * clamp(dot(_344, _1283), 0.0, 1.0)) * (vec3(_1326.x ? vec3(0.0).x : _409.x, _1326.y ? vec3(0.0).y : _409.y, _1326.z ? vec3(0.0).z : _409.z) + (_416 * min((_1341 * _1341) / (max(_1334 * _1334, 0.100000001490116119384765625) * ((_423 * 4.0) + 2.0)), 64.0)));
                bool _1359;
                if (lightColor[_1235].w >= 128.0)
                {
                    _1359 = any(greaterThan(_1353, vec3(0.0)));
                }
                else
                {
                    _1359 = false;
                }
                vec3 _1488;
                if (_1359)
                {
                    float _1363 = max(length(_1250), 0.001000000047497451305389404296875);
                    vec3 _1365 = _1250 / vec3(_1363);
                    float _1370 = max(max(lightAim[_1235].w, 0.0199999995529651641845703125) / _1363, 0.00200000009499490261077880859375);
                    float _1372;
                    _1372 = 1.0;
                    float _1373;
                    int _1375 = 0;
                    for (;;)
                    {
                        bool _1385;
                        if (_1375 < 16)
                        {
                            _1385 = _1375 < capsuleCount;
                        }
                        else
                        {
                            _1385 = false;
                        }
                        if (_1385)
                        {
                            vec3 _1390 = capsuleBodies[_1375].xyz - pass_TEXCOORD0;
                            vec3 _1394 = _1390 - (_1365 * clamp(dot(_1390, _1365), 0.0, _1363));
                            if (dot(_1394, _1394) > (capsuleParts[_1375].z * capsuleParts[_1375].z))
                            {
                                _1373 = _1372;
                                int _1376 = _1375 + 1;
                                _1372 = _1373;
                                _1375 = _1376;
                                continue;
                            }
                            int _1404 = int(capsuleParts[_1375].x);
                            int _1407 = int(capsuleParts[_1375].y);
                            float _1409;
                            _1409 = _1372;
                            float _1410;
                            int _1412 = _1404;
                            for (;;)
                            {
                                bool _1421;
                                if (_1412 < (_1404 + _1407))
                                {
                                    _1421 = _1412 < 96;
                                }
                                else
                                {
                                    _1421 = false;
                                }
                                if (_1421)
                                {
                                    float _1486;
                                    do
                                    {
                                        vec3 _1429 = capsuleFrom[_1412].xyz - pass_TEXCOORD0;
                                        vec3 _1433 = capsuleTo[_1412].xyz - capsuleFrom[_1412].xyz;
                                        float _1435 = max(dot(_1433, _1433), 9.9999999392252902907785028219223e-09);
                                        float _1436 = dot(_1365, _1433);
                                        float _1438 = dot(_1433, _1429);
                                        float _1440 = _1435 - (_1436 * _1436);
                                        vec3 _1445 = _1429 + (_1433 * clamp((-_1438) / _1435, 0.0, 1.0));
                                        if (dot(_1445, _1445) < ((2.25 * capsuleFrom[_1412].w) * capsuleFrom[_1412].w))
                                        {
                                            _1486 = 1.0;
                                            break;
                                        }
                                        float _1461;
                                        if (_1440 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1461 = clamp(((dot(_1365, _1429) * _1435) - (_1436 * _1438)) / _1440, 0.0, _1363);
                                        }
                                        else
                                        {
                                            _1461 = 0.0;
                                        }
                                        vec3 _1467 = _1429 + (_1433 * clamp(((_1436 * _1461) - _1438) / _1435, 0.0, 1.0));
                                        float _1469 = clamp(dot(_1365, _1467), 0.0, _1363);
                                        float _1470 = max(_1469, capsuleFrom[_1412].w);
                                        float _1474 = length(_1467 - (_1365 * _1469)) / _1470;
                                        float _1475 = capsuleFrom[_1412].w / _1470;
                                        _1486 = 1.0 - clamp((min(_1474 + _1475, _1370) - max(_1474 - _1475, -_1370)) / (2.0 * _1370), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1410 = _1409 * _1486;
                                    _1409 = _1410;
                                    _1412++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1373 = _1409;
                            int _1376 = _1375 + 1;
                            _1372 = _1373;
                            _1375 = _1376;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1488 = _1353 * _1372;
                }
                else
                {
                    _1488 = _1353;
                }
                _1233 = _1232 + _1488;
            }
            else
            {
                _1233 = _1232;
            }
            _1232 = _1233;
            _1235++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1508;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1501 = texture(texture5, pass_TEXCOORD1).xyz;
        _1508 = surfaceGlow.xyz * (_1501 * ((_1501 * ((_1501 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1508 = surfaceGlow.xyz;
    }
    vec3 _1512 = (_1232 + _1508) * exposure;
    vec3 _1585;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1585 = _1512;
            break;
        }
        vec3 _1520 = pass_TEXCOORD0 - viewPos;
        float _1522 = max(length(_1520), 0.001000000047497451305389404296875);
        float _1524 = dot(_1520, sunDirection) / _1522;
        float _1527 = airAhead * airAhead;
        float _1533 = inversesqrt(max((1.0 + _1527) - ((2.0 * airAhead) * _1524), 9.9999997473787516355514526367188e-05));
        float _1562 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1565 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1566 = _1565 - _1562;
        float _1580;
        if (abs(_1566) > 0.001000000047497451305389404296875)
        {
            _1580 = (exp(-_1562) - exp(-_1565)) / _1566;
        }
        else
        {
            _1580 = exp(-_1562);
        }
        _1585 = mix(((airEven * (1.0 + (_1524 * _1524))) + (airForward * ((((1.0 - _1527) * _1533) * _1533) * _1533))) + airAround, _1512, exp((-airHides) * (_1522 * _1580)));
        break;
    } while(false);
    vec3 _1623;
    if (isUnbounded != 0)
    {
        _1623 = _1585;
    }
    else
    {
        vec3 _1622;
        do
        {
            float _1598 = max(_1585.x, max(_1585.y, _1585.z));
            if (_1598 < 0.7599999904632568359375)
            {
                _1622 = _1585;
                break;
            }
            float _1604 = 1.0 - (0.0576000027358531951904296875 / (_1598 + (-0.519999980926513671875)));
            _1622 = mix(mix(vec3(_1604), (_1585 * _1604) / vec3(_1598), vec3(1.0 / ((0.1500000059604644775390625 * (_1598 - _1604)) + 1.0))), mix(_1585, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1585, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1585)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1623 = _1622;
    }
    vec3 _1695;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1695 = _1623;
            break;
        }
        vec3 _1631 = pass_TEXCOORD0 - viewPos;
        float _1636 = sqrt(dot(_1631, _1631) * dot(sunDirection.xz, sunDirection.xz));
        float _1645;
        if (_1636 > 9.9999997473787516355514526367188e-05)
        {
            _1645 = clamp(dot(_1631.xz, sunDirection.xz) / _1636, 0.0, 1.0);
        }
        else
        {
            _1645 = 0.0;
        }
        float _1672 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1675 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1676 = _1675 - _1672;
        float _1690;
        if (abs(_1676) > 0.001000000047497451305389404296875)
        {
            _1690 = (exp(-_1672) - exp(-_1675)) / _1676;
        }
        else
        {
            _1690 = exp(-_1672);
        }
        _1695 = mix(mix(fogColor, fogSunColor, vec3(_1645)) + (fogGlow * pow(clamp(dot(normalize(_1631), sunDirection), 0.0, 1.0), 12.0)), _1623, vec3(exp(((-fogThickness) * length(_1631)) * _1690)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1695, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _238);
}
