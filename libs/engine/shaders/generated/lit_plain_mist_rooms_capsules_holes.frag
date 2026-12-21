// Made from lit_plain_mist_rooms_capsules_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 655a25d4f0dc8835
vec3 _224;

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
    vec4 _244 = texture(texture0, pass_TEXCOORD1);
    vec4 _249 = (_244 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _250 = _249.w;
    if (_250 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _256 = _249.xyz;
    vec3 _261 = _256 * ((_256 * ((_256 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _266 = normalize(pass_TEXCOORD3);
    vec3 _270 = normalize(viewPos - pass_TEXCOORD0);
    float _283;
    if ((surfaceMaps & 1) != 0)
    {
        _283 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _283 = surfaceNumbers.x;
    }
    float _294;
    if ((surfaceMaps & 4) != 0)
    {
        _294 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _294 = surfaceNumbers.y;
    }
    float _304;
    if ((surfaceMaps & 8) != 0)
    {
        _304 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _304 = 1.0;
    }
    vec3 _356;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _319 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _320 = dFdx(pass_TEXCOORD0);
        vec2 _322 = dFdx(pass_TEXCOORD1);
        vec2 _323 = dFdy(pass_TEXCOORD1);
        vec3 _324 = cross(dFdy(pass_TEXCOORD0), _266);
        vec3 _325 = cross(_266, _320);
        vec3 _330 = (_324 * _322.x) + (_325 * _323.x);
        vec3 _335 = (_324 * _322.y) + (_325 * _323.y);
        float _344 = inversesqrt(max(max(dot(_330, _330), dot(_335, _335)), 9.9999996826552253889678874634872e-21)) * ((dot(_320, _324) < 0.0) ? (-1.0) : 1.0);
        _356 = normalize((((_330 * _344) * _319.x) - ((_335 * _344) * _319.y)) + (_266 * _319.z));
    }
    else
    {
        _356 = _266;
    }
    float _357 = clamp(_294, 0.07999999821186065673828125, 1.0);
    vec3 _358 = dFdx(_356);
    vec3 _359 = dFdy(_356);
    float _364 = _357 * _357;
    float _370 = sqrt(sqrt(clamp((_364 * _364) + min(0.25 * (dot(_358, _358) + dot(_359, _359)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _372 = _261 * (1.0 - _283);
    vec3 _374 = mix(vec3(0.039999999105930328369140625), _261, vec3(_283));
    vec3 _379 = normalize(sunDirection);
    float _380 = _370 * _370;
    float _381 = max(_380, 0.02999999932944774627685546875);
    vec3 _382 = _356 * _356;
    vec3 _406 = (((ambientCube[int(_356.x < 0.0)] * _382.x) + (ambientCube[(_356.y < 0.0) ? 3 : 2] * _382.y)) + (ambientCube[(_356.z < 0.0) ? 5 : 4] * _382.z)).xyz;
    float _454;
    vec3 _455;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _415 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _420 = _266 * _266;
        vec3 _448 = ((_415 * _415) * bakedRange) * clamp(_406 / max((((ambientCube[int(_266.x < 0.0)] * _420.x) + (ambientCube[(_266.y < 0.0) ? 3 : 2] * _420.y)) + (ambientCube[(_266.z < 0.0) ? 5 : 4] * _420.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _454 = clamp(dot(_448, vec3(0.333000004291534423828125)) / max(dot(_406, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _455 = _448;
    }
    else
    {
        _454 = 1.0;
        _455 = _406;
    }
    vec3 _457 = reflect(-_270, _356);
    vec4 _459 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _370) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _460 = _459.x;
    vec2 _470 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_460 * _460, exp2((-9.27999973297119140625) * max(dot(_356, _270), 0.001000000047497451305389404296875))) * _460) + _459.y)) + _459.zw;
    float _481;
    _481 = 0.0;
    float _482;
    int _484 = 0;
    for (;;)
    {
        bool _494;
        if (_484 < 16)
        {
            _494 = _484 < capsuleCount;
        }
        else
        {
            _494 = false;
        }
        if (_494)
        {
            vec3 _499 = capsuleBodies[_484].xyz - pass_TEXCOORD0;
            if (dot(_499, _499) > (capsuleBodies[_484].w * capsuleBodies[_484].w))
            {
                _482 = _481;
                int _485 = _484 + 1;
                _481 = _482;
                _484 = _485;
                continue;
            }
            int _509 = int(capsuleParts[_484].x);
            int _512 = int(capsuleParts[_484].y);
            float _514;
            _514 = _481;
            float _515;
            int _517 = _509;
            for (;;)
            {
                bool _526;
                if (_517 < (_509 + _512))
                {
                    _526 = _517 < 96;
                }
                else
                {
                    _526 = false;
                }
                if (_526)
                {
                    vec3 _536 = ((capsuleFrom[_517].xyz + capsuleTo[_517].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_536, _536) < (capsuleTo[_517].w * capsuleTo[_517].w))
                    {
                        vec3 _545 = capsuleFrom[_517].xyz - pass_TEXCOORD0;
                        vec3 _546 = capsuleTo[_517].xyz - pass_TEXCOORD0;
                        vec3 _547 = _546 - _545;
                        float _549 = max(dot(_547, _547), 9.9999999392252902907785028219223e-09);
                        float _552 = (-dot(_545, _547)) / _549;
                        vec3 _555 = _545 + (_547 * clamp(_552, 0.0, 1.0));
                        float _557 = max(length(_555), capsuleFrom[_517].w);
                        float _562 = inversesqrt(_549);
                        vec3 _563 = _547 * _562;
                        float _565 = max(length(_545), capsuleFrom[_517].w);
                        float _567 = max(length(_546), capsuleFrom[_517].w);
                        float _593 = capsuleTo[_517].w - ((0.5 * _549) * _562);
                        _515 = _514 + ((clamp((((dot(_356, _545) / _565) + (dot(_356, _546) / _567)) + ((2.0 * dot(_356, _555)) / _557)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _557) * _557) / max(_593 * _593, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_517].w * capsuleFrom[_517].w) / (_557 * _557)) + (((0.6366198062896728515625 * capsuleFrom[_517].w) / max(length(_545 + (_547 * _552)), capsuleFrom[_517].w)) * abs((dot(_546, _563) / _567) - (dot(_545, _563) / _565)))));
                    }
                    else
                    {
                        _515 = _514;
                    }
                    _514 = _515;
                    _517++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _482 = _514;
            int _485 = _484 + 1;
            _481 = _482;
            _484 = _485;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _806;
    do
    {
        vec3 _753;
        bool _754;
        int _612 = 0;
        for (;;)
        {
            bool _623;
            if (_612 < 4)
            {
                _623 = _612 < roomCount;
            }
            else
            {
                _623 = false;
            }
            if (_623)
            {
                bool _639;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_612].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _639 = all(lessThan(pass_TEXCOORD0, roomHigh[_612].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _639 = false;
                }
                if (_639)
                {
                    float _646 = _457.x;
                    float _653;
                    if (_646 < 0.0)
                    {
                        _653 = min(_646, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _653 = max(_646, 9.9999997473787516355514526367188e-06);
                    }
                    float _654 = _457.y;
                    float _661;
                    if (_654 < 0.0)
                    {
                        _661 = min(_654, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _661 = max(_654, 9.9999997473787516355514526367188e-06);
                    }
                    float _662 = _457.z;
                    float _669;
                    if (_662 < 0.0)
                    {
                        _669 = min(_662, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _669 = max(_662, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _670 = vec3(_653, _661, _669);
                    vec3 _678 = max((roomLow[_612].xyz - pass_TEXCOORD0) / _670, (roomHigh[_612].xyz - pass_TEXCOORD0) / _670);
                    vec3 _691 = normalize((pass_TEXCOORD0 + (_670 * max(min(_678.x, min(_678.y, _678.z)), 0.0))) - roomPlace[_612].xyz);
                    float _695 = exp2(-floor((clamp((_370 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _701 = reflectionSize * _695;
                    vec3 _711 = _691 / vec3((abs(_691.x) + abs(_691.y)) + abs(_691.z));
                    vec2 _729;
                    if (_711.y >= 0.0)
                    {
                        _729 = _711.xz;
                    }
                    else
                    {
                        _729 = (vec2(1.0) - abs(_711.zx)) * vec2((_711.x < 0.0) ? (-1.0) : 1.0, (_711.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _753 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _695), float(_612)) + ((((((_729 * 0.5) + vec2(0.5)) * (_701 - 2.0)) + vec2(1.0)) / vec2(_701)) * _695)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _454, clamp(_370 * 2.0, 0.0, 1.0));
                    _754 = true;
                    break;
                }
                _612++;
                continue;
            }
            else
            {
                _753 = _224;
                _754 = false;
                break;
            }
        }
        if (_754)
        {
            _806 = _753;
            break;
        }
        vec3 _804;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _763 = _457 * _457;
                _804 = (((ambientCube[int(_457.x < 0.0)] * _763.x) + (ambientCube[(_457.y < 0.0) ? 3 : 2] * _763.y)) + (ambientCube[(_457.z < 0.0) ? 5 : 4] * _763.z)).xyz;
                break;
            }
            float _792 = _457.y;
            _804 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_792, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _380, 0.0199999995529651641845703125 + _380, _792)));
            break;
        } while(false);
        _806 = _804 * _454;
        break;
    } while(false);
    vec3 _809 = ((_455 * _372) + (_806 * ((_374 * _470.x) + vec3(_470.y * clamp(50.0 * _374.y, 0.0, 1.0))))) * (_304 * exp(-_481));
    vec3 _1294;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _824;
        int _828;
        float _1055;
        do
        {
            _824 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _825 = dFdx(_824);
            vec3 _826 = dFdy(_824);
            _828 = shadowsEnabled;
            if (_828 == 0)
            {
                _1055 = 0.0;
                break;
            }
            float _832 = dot(_266, _379);
            if (_832 <= 0.0)
            {
                _1055 = 1.0;
                break;
            }
            if (_824.z > 1.0)
            {
                _1055 = 0.0;
                break;
            }
            float _843 = 1.0 - (32.0 * shadowTexel);
            vec2 _847 = _824.xy - vec2(0.5);
            vec2 _852 = abs((_847 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _856 = max(_852.x, _852.y) * 2.0;
            bool _863;
            if (_856 >= _843)
            {
                _863 = shadowCount > 1;
            }
            else
            {
                _863 = false;
            }
            int _864 = int(_863);
            bool _865 = false;
            bool _866 = true;
            float _882;
            if (!_863)
            {
                _882 = _856;
            }
            else
            {
                vec2 _877 = abs((_847 * shadowAreas[1].x) + shadowAreas[1].yz);
                _882 = max(_877.x, _877.y) * 2.0;
            }
            if (_882 >= _843)
            {
                _1055 = 0.0;
                break;
            }
            float _891 = _825.x;
            float _892 = _826.y;
            float _894 = _825.y;
            float _895 = _826.x;
            float _898 = _825.z;
            float _900 = _826.z;
            vec3 _930 = vec3(_825.xy * shadowAreas[_864].x, _898);
            vec3 _935 = vec3(_826.xy * shadowAreas[_864].x, _900);
            int _938 = 0;
            int _939 = 0;
            float _945 = shadowTexel * 0.75;
            float _946 = _824.z - ((shadowTexelDepth / shadowAreas[_864].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_832 * _832, 1.0)) / _832, ((length(vec2((_898 * _892) - (_894 * _900), (_891 * _900) - (_898 * _895))) / max(abs((_891 * _892) - (_894 * _895)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _952 = abs(_930.xy) + abs(_935.xy);
            float _956 = max(max(_952.x, _952.y), 1.0000000116860974230803549289703e-07);
            float _959 = min(1.0, (10.0 * shadowTexel) / _956);
            float _960 = 0.560000002384185791015625 * _959;
            vec3 _961 = _930 * _960;
            float _962 = 0.189999997615814208984375 * _959;
            vec3 _963 = _930 * _962;
            vec3 _964 = _935 * _960;
            vec3 _965 = _935 * _962;
            float _967 = shadowTexel * (-0.75);
            vec3 _969 = (_963 + _964) + vec3(_967, _967, 0.0);
            vec2 _973 = vec2(float(_864 - 2 * (_864 / 2)), 0.0) + vec3(((_847 * shadowAreas[_864].x) + vec2(0.5)) + shadowAreas[_864].yz, _946).xy;
            vec3 _986 = (_961 - _965) + vec3(_945, _967, 0.0);
            vec3 _1000 = (_965 - _961) + vec3(_967, _945, 0.0);
            vec3 _1014 = (vec3(_945, _945, 0.0) - _963) - _964;
            float _1027 = 2.5 * shadowTexel;
            float _1038 = clamp(((((((textureLod(shadowMap, vec3((_973 + _969.xy) * shadowSpace, _946 + min(_969.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_973 + _986.xy) * shadowSpace, _946 + min(_986.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_973 + _1000.xy) * shadowSpace, _946 + min(_1000.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_973 + _1014.xy) * shadowSpace, _946 + min(_1014.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1027 / clamp(1.5 * _956, shadowTexel * 0.3125, _1027), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1039 = 2;
            int _1040 = 1;
            float _1054;
            if ((_863 ? 2 : 1) < shadowCount)
            {
                _1054 = 1.0 - _1038;
            }
            else
            {
                _1054 = (1.0 - _1038) * clamp((_843 - _882) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1055 = _1054;
            break;
        } while(false);
        float _1056 = 1.0 - _1055;
        bool _1063;
        if (_828 != 0)
        {
            _1063 = shadowCount == 0;
        }
        else
        {
            _1063 = true;
        }
        bool _1069;
        if (!_1063)
        {
            _1069 = _824.z > 1.0;
        }
        else
        {
            _1069 = true;
        }
        bool _1094;
        if (!_1069)
        {
            int _1075 = shadowCount - 1;
            vec2 _1084 = abs(((_824.xy - vec2(0.5)) * shadowAreas[_1075].x) + shadowAreas[_1075].yz);
            _1094 = (max(_1084.x, _1084.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1094 = true;
        }
        float _1218;
        if (_1094)
        {
            float _1100 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1102;
            _1102 = 1.0;
            float _1103;
            int _1105 = 0;
            for (;;)
            {
                bool _1115;
                if (_1105 < 16)
                {
                    _1115 = _1105 < capsuleCount;
                }
                else
                {
                    _1115 = false;
                }
                if (_1115)
                {
                    vec3 _1120 = capsuleBodies[_1105].xyz - pass_TEXCOORD0;
                    vec3 _1124 = _1120 - (_379 * clamp(dot(_1120, _379), 0.0, 10000.0));
                    if (dot(_1124, _1124) > (capsuleParts[_1105].z * capsuleParts[_1105].z))
                    {
                        _1103 = _1102;
                        int _1106 = _1105 + 1;
                        _1102 = _1103;
                        _1105 = _1106;
                        continue;
                    }
                    int _1134 = int(capsuleParts[_1105].x);
                    int _1137 = int(capsuleParts[_1105].y);
                    float _1139;
                    _1139 = _1102;
                    float _1140;
                    int _1142 = _1134;
                    for (;;)
                    {
                        bool _1151;
                        if (_1142 < (_1134 + _1137))
                        {
                            _1151 = _1142 < 96;
                        }
                        else
                        {
                            _1151 = false;
                        }
                        if (_1151)
                        {
                            float _1216;
                            do
                            {
                                vec3 _1159 = capsuleFrom[_1142].xyz - pass_TEXCOORD0;
                                vec3 _1163 = capsuleTo[_1142].xyz - capsuleFrom[_1142].xyz;
                                float _1165 = max(dot(_1163, _1163), 9.9999999392252902907785028219223e-09);
                                float _1166 = dot(_379, _1163);
                                float _1168 = dot(_1163, _1159);
                                float _1170 = _1165 - (_1166 * _1166);
                                vec3 _1175 = _1159 + (_1163 * clamp((-_1168) / _1165, 0.0, 1.0));
                                if (dot(_1175, _1175) < ((2.25 * capsuleFrom[_1142].w) * capsuleFrom[_1142].w))
                                {
                                    _1216 = 1.0;
                                    break;
                                }
                                float _1191;
                                if (_1170 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1191 = clamp(((dot(_379, _1159) * _1165) - (_1166 * _1168)) / _1170, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1191 = 0.0;
                                }
                                vec3 _1197 = _1159 + (_1163 * clamp(((_1166 * _1191) - _1168) / _1165, 0.0, 1.0));
                                float _1199 = clamp(dot(_379, _1197), 0.0, 10000.0);
                                float _1200 = max(_1199, capsuleFrom[_1142].w);
                                float _1204 = length(_1197 - (_379 * _1199)) / _1200;
                                float _1205 = capsuleFrom[_1142].w / _1200;
                                _1216 = 1.0 - clamp((min(_1204 + _1205, _1100) - max(_1204 - _1205, -_1100)) / (2.0 * _1100), 0.0, 1.0);
                                break;
                            } while(false);
                            _1140 = _1139 * _1216;
                            _1139 = _1140;
                            _1142++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1103 = _1139;
                    int _1106 = _1105 + 1;
                    _1102 = _1103;
                    _1105 = _1106;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1218 = _1056 * _1102;
        }
        else
        {
            _1218 = _1056;
        }
        vec3 _1222 = normalize(_379 + _270);
        vec3 _1223 = cross(_356, _1222);
        float _1225 = clamp(dot(_379, _1222), 0.0, 1.0);
        float _1228 = clamp(dot(_356, _1222), 0.0, 1.0) * _381;
        float _1232 = _381 / (dot(_1223, _1223) + (_1228 * _1228));
        float _1290;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1290 = 1.0;
                break;
            }
            vec2 _1267 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1269 = abs(_1267 - vec2(0.5));
            _1290 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1267, 0.0).x, clamp((0.5 - max(_1269.x, _1269.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1294 = _809 + (((sunColor * clamp(dot(_356, _379), 0.0, 1.0)) * (_372 + (_374 * min((_1232 * _1232) / (max(_1225 * _1225, 0.100000001490116119384765625) * ((_381 * 4.0) + 2.0)), 64.0)))) * (_1218 * _1290));
    }
    else
    {
        _1294 = _809;
    }
    vec3 _1296;
    _1296 = _1294;
    vec3 _1297;
    int _1299 = 0;
    for (;;)
    {
        bool _1309;
        if (_1299 < 32)
        {
            _1309 = _1299 < lightCount;
        }
        else
        {
            _1309 = false;
        }
        if (_1309)
        {
            vec3 _1314 = lightPlace[_1299].xyz - pass_TEXCOORD0;
            float _1315 = dot(_1314, _1314);
            float _1318 = lightPlace[_1299].w * lightPlace[_1299].w;
            if (_1315 < _1318)
            {
                int _1329 = int(lightColor[_1299].w);
                int _1330 = _1329 & 3;
                vec3 _1343;
                if (_1330 >= 2)
                {
                    _1343 = _1314 + (lightSide[_1299].xyz * clamp((-dot(_1314, lightSide[_1299].xyz)) / max(dot(lightSide[_1299].xyz, lightSide[_1299].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1343 = _1314;
                }
                float _1344 = dot(_1343, _1343);
                vec3 _1347 = _1343 * inversesqrt(max(_1344, 9.9999999747524270787835121154785e-07));
                float _1348 = _1315 / _1318;
                float _1351 = clamp(1.0 - (_1348 * _1348), 0.0, 1.0);
                float _1357 = (_1351 * _1351) / max(_1344, max(lightAim[_1299].w * lightAim[_1299].w, 0.00999999977648258209228515625));
                float _1381;
                if (_1330 == 1)
                {
                    float _1369 = clamp((dot(-_1347, lightAim[_1299].xyz) - lightSide[_1299].x) * lightSide[_1299].y, 0.0, 1.0);
                    _1381 = _1357 * (_1369 * _1369);
                }
                else
                {
                    float _1380;
                    if (_1330 == 2)
                    {
                        _1380 = _1357 * clamp(-dot(_1347, lightAim[_1299].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1380 = _1357;
                    }
                    _1381 = _1380;
                }
                bvec3 _1384 = bvec3((_1329 & 64) != 0);
                vec3 _1392 = normalize(_1347 + _270);
                vec3 _1393 = cross(_356, _1392);
                float _1395 = clamp(dot(_1347, _1392), 0.0, 1.0);
                float _1398 = clamp(dot(_356, _1392), 0.0, 1.0) * _381;
                float _1402 = _381 / (dot(_1393, _1393) + (_1398 * _1398));
                vec3 _1414 = (min(lightColor[_1299].xyz * _1381, vec3(1000.0)) * clamp(dot(_356, _1347), 0.0, 1.0)) * (vec3(_1384.x ? vec3(0.0).x : _372.x, _1384.y ? vec3(0.0).y : _372.y, _1384.z ? vec3(0.0).z : _372.z) + (_374 * min((_1402 * _1402) / (max(_1395 * _1395, 0.100000001490116119384765625) * ((_381 * 4.0) + 2.0)), 64.0)));
                bool _1422;
                if (lightColor[_1299].w >= 128.0)
                {
                    _1422 = any(greaterThan(_1414, vec3(0.0)));
                }
                else
                {
                    _1422 = false;
                }
                vec3 _1551;
                if (_1422)
                {
                    float _1426 = max(length(_1314), 0.001000000047497451305389404296875);
                    vec3 _1428 = _1314 / vec3(_1426);
                    float _1433 = max(max(lightAim[_1299].w, 0.0199999995529651641845703125) / _1426, 0.00200000009499490261077880859375);
                    float _1435;
                    _1435 = 1.0;
                    float _1436;
                    int _1438 = 0;
                    for (;;)
                    {
                        bool _1448;
                        if (_1438 < 16)
                        {
                            _1448 = _1438 < capsuleCount;
                        }
                        else
                        {
                            _1448 = false;
                        }
                        if (_1448)
                        {
                            vec3 _1453 = capsuleBodies[_1438].xyz - pass_TEXCOORD0;
                            vec3 _1457 = _1453 - (_1428 * clamp(dot(_1453, _1428), 0.0, _1426));
                            if (dot(_1457, _1457) > (capsuleParts[_1438].z * capsuleParts[_1438].z))
                            {
                                _1436 = _1435;
                                int _1439 = _1438 + 1;
                                _1435 = _1436;
                                _1438 = _1439;
                                continue;
                            }
                            int _1467 = int(capsuleParts[_1438].x);
                            int _1470 = int(capsuleParts[_1438].y);
                            float _1472;
                            _1472 = _1435;
                            float _1473;
                            int _1475 = _1467;
                            for (;;)
                            {
                                bool _1484;
                                if (_1475 < (_1467 + _1470))
                                {
                                    _1484 = _1475 < 96;
                                }
                                else
                                {
                                    _1484 = false;
                                }
                                if (_1484)
                                {
                                    float _1549;
                                    do
                                    {
                                        vec3 _1492 = capsuleFrom[_1475].xyz - pass_TEXCOORD0;
                                        vec3 _1496 = capsuleTo[_1475].xyz - capsuleFrom[_1475].xyz;
                                        float _1498 = max(dot(_1496, _1496), 9.9999999392252902907785028219223e-09);
                                        float _1499 = dot(_1428, _1496);
                                        float _1501 = dot(_1496, _1492);
                                        float _1503 = _1498 - (_1499 * _1499);
                                        vec3 _1508 = _1492 + (_1496 * clamp((-_1501) / _1498, 0.0, 1.0));
                                        if (dot(_1508, _1508) < ((2.25 * capsuleFrom[_1475].w) * capsuleFrom[_1475].w))
                                        {
                                            _1549 = 1.0;
                                            break;
                                        }
                                        float _1524;
                                        if (_1503 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1524 = clamp(((dot(_1428, _1492) * _1498) - (_1499 * _1501)) / _1503, 0.0, _1426);
                                        }
                                        else
                                        {
                                            _1524 = 0.0;
                                        }
                                        vec3 _1530 = _1492 + (_1496 * clamp(((_1499 * _1524) - _1501) / _1498, 0.0, 1.0));
                                        float _1532 = clamp(dot(_1428, _1530), 0.0, _1426);
                                        float _1533 = max(_1532, capsuleFrom[_1475].w);
                                        float _1537 = length(_1530 - (_1428 * _1532)) / _1533;
                                        float _1538 = capsuleFrom[_1475].w / _1533;
                                        _1549 = 1.0 - clamp((min(_1537 + _1538, _1433) - max(_1537 - _1538, -_1433)) / (2.0 * _1433), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1473 = _1472 * _1549;
                                    _1472 = _1473;
                                    _1475++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1436 = _1472;
                            int _1439 = _1438 + 1;
                            _1435 = _1436;
                            _1438 = _1439;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1551 = _1414 * _1435;
                }
                else
                {
                    _1551 = _1414;
                }
                _1297 = _1296 + _1551;
            }
            else
            {
                _1297 = _1296;
            }
            _1296 = _1297;
            _1299++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1571;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1564 = texture(texture5, pass_TEXCOORD1).xyz;
        _1571 = surfaceGlow.xyz * (_1564 * ((_1564 * ((_1564 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1571 = surfaceGlow.xyz;
    }
    vec3 _1575 = (_1296 + _1571) * exposure;
    vec3 _1648;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1648 = _1575;
            break;
        }
        vec3 _1583 = pass_TEXCOORD0 - viewPos;
        float _1585 = max(length(_1583), 0.001000000047497451305389404296875);
        float _1587 = dot(_1583, sunDirection) / _1585;
        float _1590 = airAhead * airAhead;
        float _1596 = inversesqrt(max((1.0 + _1590) - ((2.0 * airAhead) * _1587), 9.9999997473787516355514526367188e-05));
        float _1625 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1628 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1629 = _1628 - _1625;
        float _1643;
        if (abs(_1629) > 0.001000000047497451305389404296875)
        {
            _1643 = (exp(-_1625) - exp(-_1628)) / _1629;
        }
        else
        {
            _1643 = exp(-_1625);
        }
        _1648 = mix(((airEven * (1.0 + (_1587 * _1587))) + (airForward * ((((1.0 - _1590) * _1596) * _1596) * _1596))) + airAround, _1575, exp((-airHides) * (_1585 * _1643)));
        break;
    } while(false);
    vec3 _1686;
    if (isUnbounded != 0)
    {
        _1686 = _1648;
    }
    else
    {
        vec3 _1685;
        do
        {
            float _1661 = max(_1648.x, max(_1648.y, _1648.z));
            if (_1661 < 0.7599999904632568359375)
            {
                _1685 = _1648;
                break;
            }
            float _1667 = 1.0 - (0.0576000027358531951904296875 / (_1661 + (-0.519999980926513671875)));
            _1685 = mix(mix(vec3(_1667), (_1648 * _1667) / vec3(_1661), vec3(1.0 / ((0.1500000059604644775390625 * (_1661 - _1667)) + 1.0))), mix(_1648, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1648, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1648)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1686 = _1685;
    }
    bool _1691;
    vec3 _1709;
    do
    {
        _1691 = mistAhead.w <= 0.0;
        if (_1691)
        {
            _1709 = viewPos;
            break;
        }
        vec3 _1696 = pass_TEXCOORD0 - mistEye;
        _1709 = mistEye + (_1696 * min(1.0 / max(dot(_1696, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1781;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1781 = _1686;
            break;
        }
        vec3 _1717 = pass_TEXCOORD0 - _1709;
        float _1722 = sqrt(dot(_1717, _1717) * dot(sunDirection.xz, sunDirection.xz));
        float _1731;
        if (_1722 > 9.9999997473787516355514526367188e-05)
        {
            _1731 = clamp(dot(_1717.xz, sunDirection.xz) / _1722, 0.0, 1.0);
        }
        else
        {
            _1731 = 0.0;
        }
        float _1758 = max((_1709.y - fogFloor) * fogThinning, -4.0);
        float _1761 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1762 = _1761 - _1758;
        float _1776;
        if (abs(_1762) > 0.001000000047497451305389404296875)
        {
            _1776 = (exp(-_1758) - exp(-_1761)) / _1762;
        }
        else
        {
            _1776 = exp(-_1758);
        }
        _1781 = mix(mix(fogColor, fogSunColor, vec3(_1731)) + (fogGlow * pow(clamp(dot(normalize(_1717), sunDirection), 0.0, 1.0), 12.0)), _1686, vec3(exp(((-fogThickness) * length(_1717)) * _1776)));
        break;
    } while(false);
    vec3 _1915;
    do
    {
        if (_1691)
        {
            _1915 = _1781;
            break;
        }
        vec3 _1788 = pass_TEXCOORD0 - mistEye;
        float _1792 = dot(_1788, mistAhead.xyz);
        vec2 _1806 = vec2(0.5) + ((vec2(dot(_1788, mistAcross.xyz), dot(_1788, mistUpward.xyz)) * 0.5) / vec2(max(_1792, 9.9999997473787516355514526367188e-05)));
        float _1814 = sqrt(clamp(_1792 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1817 = floor(_1814 + (-0.5));
        float _1818 = (_1814 - 1.0) - _1817;
        float _1819 = _1817 - 1.0;
        vec4 _1844;
        do
        {
            if (_1819 < 0.0)
            {
                _1844 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1834 = mistTile.xy * 0.5;
            _1844 = textureLod(mistMap, (vec2(_1819 - mistTile.z * trunc(_1819 / mistTile.z), floor(_1819 / mistTile.z)) + clamp(_1806, _1834, vec2(1.0) - _1834)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1845 = 0.5 - _1818;
        float _1851 = min(_1817 + 1.0, mistUpward.w - 1.0);
        vec4 _1876;
        do
        {
            if (_1851 < 0.0)
            {
                _1876 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1866 = mistTile.xy * 0.5;
            _1876 = textureLod(mistMap, (vec2(_1851 - mistTile.z * trunc(_1851 / mistTile.z), floor(_1851 / mistTile.z)) + clamp(_1806, _1866, vec2(1.0) - _1866)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1877 = 0.5 + _1818;
        vec4 _1905;
        do
        {
            if (_1817 < 0.0)
            {
                _1905 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1895 = mistTile.xy * 0.5;
            _1905 = textureLod(mistMap, (vec2(_1817 - mistTile.z * trunc(_1817 / mistTile.z), floor(_1817 / mistTile.z)) + clamp(_1806, _1895, vec2(1.0) - _1895)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1910 = ((_1844 * ((0.5 * _1845) * _1845)) + (_1905 * (0.75 - (_1818 * _1818)))) + (_1876 * ((0.5 * _1877) * _1877));
        _1915 = (_1781 * _1910.w) + _1910.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1915, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _250);
}
