// Made from lit_plain_mist_capsules_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 44b3c23ab526296c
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
    vec4 _230 = texture(texture0, pass_TEXCOORD1);
    vec4 _235 = (_230 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _236 = _235.w;
    if (_236 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _242 = _235.xyz;
    vec3 _247 = _242 * ((_242 * ((_242 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _252 = normalize(pass_TEXCOORD3);
    vec3 _256 = normalize(viewPos - pass_TEXCOORD0);
    float _269;
    if ((surfaceMaps & 1) != 0)
    {
        _269 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _269 = surfaceNumbers.x;
    }
    float _280;
    if ((surfaceMaps & 4) != 0)
    {
        _280 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _280 = surfaceNumbers.y;
    }
    float _290;
    if ((surfaceMaps & 8) != 0)
    {
        _290 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _290 = 1.0;
    }
    vec3 _342;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _305 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _306 = dFdx(pass_TEXCOORD1);
        vec2 _307 = dFdy(pass_TEXCOORD1);
        vec3 _308 = dFdx(pass_TEXCOORD0);
        vec3 _310 = cross(dFdy(pass_TEXCOORD0), _252);
        vec3 _311 = cross(_252, _308);
        vec3 _316 = (_310 * _306.x) + (_311 * _307.x);
        vec3 _321 = (_310 * _306.y) + (_311 * _307.y);
        float _330 = inversesqrt(max(max(dot(_316, _316), dot(_321, _321)), 9.9999996826552253889678874634872e-21)) * ((dot(_308, _310) < 0.0) ? (-1.0) : 1.0);
        _342 = normalize((((_316 * _330) * _305.x) - ((_321 * _330) * _305.y)) + (_252 * _305.z));
    }
    else
    {
        _342 = _252;
    }
    float _343 = clamp(_280, 0.07999999821186065673828125, 1.0);
    vec3 _344 = dFdx(_342);
    vec3 _345 = dFdy(_342);
    float _350 = _343 * _343;
    float _356 = sqrt(sqrt(clamp((_350 * _350) + min(0.25 * (dot(_344, _344) + dot(_345, _345)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _358 = _247 * (1.0 - _269);
    vec3 _365 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _247, vec3(_269));
    vec3 _370 = normalize(sunDirection);
    float _371 = _356 * _356;
    float _372 = max(_371, 0.02999999932944774627685546875);
    vec3 _373 = _342 * _342;
    float _379 = _373.x;
    float _386 = _373.y;
    float _394 = _373.z;
    vec3 _397 = (((ambientCube[int(_342.x < 0.0)] * _379) + (ambientCube[(_342.y < 0.0) ? 3 : 2] * _386)) + (ambientCube[(_342.z < 0.0) ? 5 : 4] * _394)).xyz;
    float _445;
    vec3 _446;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _406 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _411 = _252 * _252;
        vec3 _439 = ((_406 * _406) * bakedRange) * clamp(_397 / max((((ambientCube[int(_252.x < 0.0)] * _411.x) + (ambientCube[(_252.y < 0.0) ? 3 : 2] * _411.y)) + (ambientCube[(_252.z < 0.0) ? 5 : 4] * _411.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _445 = clamp(dot(_439, vec3(0.333000004291534423828125)) / max(dot(_397, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _446 = _439;
    }
    else
    {
        _445 = 1.0;
        _446 = _397;
    }
    vec3 _452 = reflect(-_256, _342);
    vec4 _454 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _356) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _455 = _454.x;
    vec2 _465 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_455 * _455, exp2((-9.27999973297119140625) * max(dot(_342, _256), 0.001000000047497451305389404296875))) * _455) + _454.y)) + _454.zw;
    float _476;
    _476 = 0.0;
    float _477;
    int _479 = 0;
    for (;;)
    {
        bool _489;
        if (_479 < 16)
        {
            _489 = _479 < capsuleCount;
        }
        else
        {
            _489 = false;
        }
        if (_489)
        {
            vec3 _494 = capsuleBodies[_479].xyz - pass_TEXCOORD0;
            if (dot(_494, _494) > (capsuleBodies[_479].w * capsuleBodies[_479].w))
            {
                _477 = _476;
                int _480 = _479 + 1;
                _476 = _477;
                _479 = _480;
                continue;
            }
            int _504 = int(capsuleParts[_479].x);
            int _507 = int(capsuleParts[_479].y);
            float _509;
            _509 = _476;
            float _510;
            int _512 = _504;
            for (;;)
            {
                bool _521;
                if (_512 < (_504 + _507))
                {
                    _521 = _512 < 96;
                }
                else
                {
                    _521 = false;
                }
                if (_521)
                {
                    vec3 _531 = ((capsuleFrom[_512].xyz + capsuleTo[_512].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_531, _531) < (capsuleTo[_512].w * capsuleTo[_512].w))
                    {
                        vec3 _540 = capsuleFrom[_512].xyz - pass_TEXCOORD0;
                        vec3 _541 = capsuleTo[_512].xyz - pass_TEXCOORD0;
                        vec3 _542 = _541 - _540;
                        float _544 = max(dot(_542, _542), 9.9999999392252902907785028219223e-09);
                        float _547 = (-dot(_540, _542)) / _544;
                        vec3 _550 = _540 + (_542 * clamp(_547, 0.0, 1.0));
                        float _552 = max(length(_550), capsuleFrom[_512].w);
                        float _557 = inversesqrt(_544);
                        vec3 _558 = _542 * _557;
                        float _560 = max(length(_540), capsuleFrom[_512].w);
                        float _562 = max(length(_541), capsuleFrom[_512].w);
                        float _588 = capsuleTo[_512].w - ((0.5 * _544) * _557);
                        _510 = _509 + ((clamp((((dot(_342, _540) / _560) + (dot(_342, _541) / _562)) + ((2.0 * dot(_342, _550)) / _552)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _552) * _552) / max(_588 * _588, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_512].w * capsuleFrom[_512].w) / (_552 * _552)) + (((0.6366198062896728515625 * capsuleFrom[_512].w) / max(length(_540 + (_542 * _547)), capsuleFrom[_512].w)) * abs((dot(_541, _558) / _562) - (dot(_540, _558) / _560)))));
                    }
                    else
                    {
                        _510 = _509;
                    }
                    _509 = _510;
                    _512++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _477 = _509;
            int _480 = _479 + 1;
            _476 = _477;
            _479 = _480;
            continue;
        }
        else
        {
            break;
        }
    }
    float _602 = _290 * exp(-_476);
    vec3 _652;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _611 = _452 * _452;
            _652 = (((ambientCube[int(_452.x < 0.0)] * _611.x) + (ambientCube[(_452.y < 0.0) ? 3 : 2] * _611.y)) + (ambientCube[(_452.z < 0.0) ? 5 : 4] * _611.z)).xyz;
            break;
        }
        float _640 = _452.y;
        _652 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_640, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _371, 0.0199999995529651641845703125 + _371, _640)));
        break;
    } while(false);
    vec3 _656 = (((_446 * (1.0 + surfaceMoreSky)) * _358) + ((_652 * _445) * ((_365 * _465.x) + vec3(_465.y * clamp(50.0 * _365.y, 0.0, 1.0))))) * _602;
    vec3 _688;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _662 = -_342;
        _688 = _656 + ((((((ambientCube[int(_662.x < 0.0)] * _379) + (ambientCube[(_662.y < 0.0) ? 3 : 2] * _386)) + (ambientCube[(_662.z < 0.0) ? 5 : 4] * _394)).xyz * surfaceGlow.w) * _358) * _602);
    }
    else
    {
        _688 = _656;
    }
    vec3 _1179;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _703;
        int _707;
        float _934;
        do
        {
            _703 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _704 = dFdx(_703);
            vec3 _705 = dFdy(_703);
            _707 = shadowsEnabled;
            if (_707 == 0)
            {
                _934 = 0.0;
                break;
            }
            float _711 = dot(_252, _370);
            if (_711 <= 0.0)
            {
                _934 = 1.0;
                break;
            }
            if (_703.z > 1.0)
            {
                _934 = 0.0;
                break;
            }
            float _722 = 1.0 - (32.0 * shadowTexel);
            vec2 _726 = _703.xy - vec2(0.5);
            vec2 _731 = abs((_726 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _735 = max(_731.x, _731.y) * 2.0;
            bool _742;
            if (_735 >= _722)
            {
                _742 = shadowCount > 1;
            }
            else
            {
                _742 = false;
            }
            int _743 = int(_742);
            bool _744 = false;
            bool _745 = true;
            float _761;
            if (!_742)
            {
                _761 = _735;
            }
            else
            {
                vec2 _756 = abs((_726 * shadowAreas[1].x) + shadowAreas[1].yz);
                _761 = max(_756.x, _756.y) * 2.0;
            }
            if (_761 >= _722)
            {
                _934 = 0.0;
                break;
            }
            float _770 = _704.x;
            float _771 = _705.y;
            float _773 = _704.y;
            float _774 = _705.x;
            float _777 = _704.z;
            float _779 = _705.z;
            vec3 _809 = vec3(_704.xy * shadowAreas[_743].x, _777);
            vec3 _814 = vec3(_705.xy * shadowAreas[_743].x, _779);
            int _817 = 0;
            int _818 = 0;
            float _824 = shadowTexel * 0.75;
            float _825 = _703.z - ((shadowTexelDepth / shadowAreas[_743].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_711 * _711, 1.0)) / _711, ((length(vec2((_777 * _771) - (_773 * _779), (_770 * _779) - (_777 * _774))) / max(abs((_770 * _771) - (_773 * _774)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _831 = abs(_809.xy) + abs(_814.xy);
            float _835 = max(max(_831.x, _831.y), 1.0000000116860974230803549289703e-07);
            float _838 = min(1.0, (10.0 * shadowTexel) / _835);
            float _839 = 0.560000002384185791015625 * _838;
            vec3 _840 = _809 * _839;
            float _841 = 0.189999997615814208984375 * _838;
            vec3 _842 = _809 * _841;
            vec3 _843 = _814 * _839;
            vec3 _844 = _814 * _841;
            float _846 = shadowTexel * (-0.75);
            vec3 _848 = (_842 + _843) + vec3(_846, _846, 0.0);
            vec2 _852 = vec2(float(_743 - 2 * (_743 / 2)), 0.0) + vec3(((_726 * shadowAreas[_743].x) + vec2(0.5)) + shadowAreas[_743].yz, _825).xy;
            vec3 _865 = (_840 - _844) + vec3(_824, _846, 0.0);
            vec3 _879 = (_844 - _840) + vec3(_846, _824, 0.0);
            vec3 _893 = (vec3(_824, _824, 0.0) - _842) - _843;
            float _906 = 2.5 * shadowTexel;
            float _917 = clamp(((((((textureLod(shadowMap, vec3((_852 + _848.xy) * shadowSpace, _825 + min(_848.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_852 + _865.xy) * shadowSpace, _825 + min(_865.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_852 + _879.xy) * shadowSpace, _825 + min(_879.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_852 + _893.xy) * shadowSpace, _825 + min(_893.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _906 / clamp(1.5 * _835, shadowTexel * 0.3125, _906), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _918 = 2;
            int _919 = 1;
            float _933;
            if ((_742 ? 2 : 1) < shadowCount)
            {
                _933 = 1.0 - _917;
            }
            else
            {
                _933 = (1.0 - _917) * clamp((_722 - _761) * 8.3333339691162109375, 0.0, 1.0);
            }
            _934 = _933;
            break;
        } while(false);
        float _935 = 1.0 - _934;
        bool _942;
        if (_707 != 0)
        {
            _942 = shadowCount == 0;
        }
        else
        {
            _942 = true;
        }
        bool _948;
        if (!_942)
        {
            _948 = _703.z > 1.0;
        }
        else
        {
            _948 = true;
        }
        bool _973;
        if (!_948)
        {
            int _954 = shadowCount - 1;
            vec2 _963 = abs(((_703.xy - vec2(0.5)) * shadowAreas[_954].x) + shadowAreas[_954].yz);
            _973 = (max(_963.x, _963.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _973 = true;
        }
        float _1097;
        if (_973)
        {
            float _979 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _981;
            _981 = 1.0;
            float _982;
            int _984 = 0;
            for (;;)
            {
                bool _994;
                if (_984 < 16)
                {
                    _994 = _984 < capsuleCount;
                }
                else
                {
                    _994 = false;
                }
                if (_994)
                {
                    vec3 _999 = capsuleBodies[_984].xyz - pass_TEXCOORD0;
                    vec3 _1003 = _999 - (_370 * clamp(dot(_999, _370), 0.0, 10000.0));
                    if (dot(_1003, _1003) > (capsuleParts[_984].z * capsuleParts[_984].z))
                    {
                        _982 = _981;
                        int _985 = _984 + 1;
                        _981 = _982;
                        _984 = _985;
                        continue;
                    }
                    int _1013 = int(capsuleParts[_984].x);
                    int _1016 = int(capsuleParts[_984].y);
                    float _1018;
                    _1018 = _981;
                    float _1019;
                    int _1021 = _1013;
                    for (;;)
                    {
                        bool _1030;
                        if (_1021 < (_1013 + _1016))
                        {
                            _1030 = _1021 < 96;
                        }
                        else
                        {
                            _1030 = false;
                        }
                        if (_1030)
                        {
                            float _1095;
                            do
                            {
                                vec3 _1038 = capsuleFrom[_1021].xyz - pass_TEXCOORD0;
                                vec3 _1042 = capsuleTo[_1021].xyz - capsuleFrom[_1021].xyz;
                                float _1044 = max(dot(_1042, _1042), 9.9999999392252902907785028219223e-09);
                                float _1045 = dot(_370, _1042);
                                float _1047 = dot(_1042, _1038);
                                float _1049 = _1044 - (_1045 * _1045);
                                vec3 _1054 = _1038 + (_1042 * clamp((-_1047) / _1044, 0.0, 1.0));
                                if (dot(_1054, _1054) < ((2.25 * capsuleFrom[_1021].w) * capsuleFrom[_1021].w))
                                {
                                    _1095 = 1.0;
                                    break;
                                }
                                float _1070;
                                if (_1049 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1070 = clamp(((dot(_370, _1038) * _1044) - (_1045 * _1047)) / _1049, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1070 = 0.0;
                                }
                                vec3 _1076 = _1038 + (_1042 * clamp(((_1045 * _1070) - _1047) / _1044, 0.0, 1.0));
                                float _1078 = clamp(dot(_370, _1076), 0.0, 10000.0);
                                float _1079 = max(_1078, capsuleFrom[_1021].w);
                                float _1083 = length(_1076 - (_370 * _1078)) / _1079;
                                float _1084 = capsuleFrom[_1021].w / _1079;
                                _1095 = 1.0 - clamp((min(_1083 + _1084, _979) - max(_1083 - _1084, -_979)) / (2.0 * _979), 0.0, 1.0);
                                break;
                            } while(false);
                            _1019 = _1018 * _1095;
                            _1018 = _1019;
                            _1021++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _982 = _1018;
                    int _985 = _984 + 1;
                    _981 = _982;
                    _984 = _985;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1097 = _935 * _981;
        }
        else
        {
            _1097 = _935;
        }
        float _1098 = dot(_342, _370);
        vec3 _1101 = normalize(_370 + _256);
        vec3 _1102 = cross(_342, _1101);
        float _1104 = clamp(dot(_370, _1101), 0.0, 1.0);
        float _1107 = clamp(dot(_342, _1101), 0.0, 1.0) * _372;
        float _1111 = _372 / (dot(_1102, _1102) + (_1107 * _1107));
        float _1175;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1175 = 1.0;
                break;
            }
            vec2 _1152 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1154 = abs(_1152 - vec2(0.5));
            _1175 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1152, 0.0).x, clamp((0.5 - max(_1154.x, _1154.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1179 = _688 + ((((sunColor * clamp(_1098, 0.0, 1.0)) * (_358 + (_365 * min((_1111 * _1111) / (max(_1104 * _1104, 0.100000001490116119384765625) * ((_372 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _358) * (surfaceGlow.w * clamp(-_1098, 0.0, 1.0)))) * (_1097 * _1175));
    }
    else
    {
        _1179 = _688;
    }
    vec3 _1181;
    _1181 = _1179;
    vec3 _1182;
    int _1184 = 0;
    for (;;)
    {
        bool _1194;
        if (_1184 < 32)
        {
            _1194 = _1184 < lightCount;
        }
        else
        {
            _1194 = false;
        }
        if (_1194)
        {
            vec3 _1199 = lightPlace[_1184].xyz - pass_TEXCOORD0;
            float _1200 = dot(_1199, _1199);
            float _1203 = lightPlace[_1184].w * lightPlace[_1184].w;
            if (_1200 < _1203)
            {
                int _1215 = int(lightColor[_1184].w) & 3;
                vec3 _1228;
                if (_1215 >= 2)
                {
                    _1228 = _1199 + (lightSide[_1184].xyz * clamp((-dot(_1199, lightSide[_1184].xyz)) / max(dot(lightSide[_1184].xyz, lightSide[_1184].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1228 = _1199;
                }
                float _1229 = dot(_1228, _1228);
                vec3 _1232 = _1228 * inversesqrt(max(_1229, 9.9999999747524270787835121154785e-07));
                float _1233 = _1200 / _1203;
                float _1236 = clamp(1.0 - (_1233 * _1233), 0.0, 1.0);
                float _1242 = (_1236 * _1236) / max(_1229, max(lightAim[_1184].w * lightAim[_1184].w, 0.00999999977648258209228515625));
                float _1266;
                if (_1215 == 1)
                {
                    float _1254 = clamp((dot(-_1232, lightAim[_1184].xyz) - lightSide[_1184].x) * lightSide[_1184].y, 0.0, 1.0);
                    _1266 = _1242 * (_1254 * _1254);
                }
                else
                {
                    float _1265;
                    if (_1215 == 2)
                    {
                        _1265 = _1242 * clamp(-dot(_1232, lightAim[_1184].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1265 = _1242;
                    }
                    _1266 = _1265;
                }
                bvec3 _1275 = bvec3((int(lightColor[_1184].w) & 64) != 0);
                vec3 _1280 = normalize(_1232 + _256);
                vec3 _1281 = cross(_342, _1280);
                float _1283 = clamp(dot(_1232, _1280), 0.0, 1.0);
                float _1286 = clamp(dot(_342, _1280), 0.0, 1.0) * _372;
                float _1290 = _372 / (dot(_1281, _1281) + (_1286 * _1286));
                vec3 _1302 = (min(lightColor[_1184].xyz * _1266, vec3(1000.0)) * clamp(dot(_342, _1232), 0.0, 1.0)) * (vec3(_1275.x ? vec3(0.0).x : _358.x, _1275.y ? vec3(0.0).y : _358.y, _1275.z ? vec3(0.0).z : _358.z) + (_365 * min((_1290 * _1290) / (max(_1283 * _1283, 0.100000001490116119384765625) * ((_372 * 4.0) + 2.0)), 64.0)));
                bool _1308;
                if (lightColor[_1184].w >= 128.0)
                {
                    _1308 = any(greaterThan(_1302, vec3(0.0)));
                }
                else
                {
                    _1308 = false;
                }
                vec3 _1437;
                if (_1308)
                {
                    float _1312 = max(length(_1199), 0.001000000047497451305389404296875);
                    vec3 _1314 = _1199 / vec3(_1312);
                    float _1319 = max(max(lightAim[_1184].w, 0.0199999995529651641845703125) / _1312, 0.00200000009499490261077880859375);
                    float _1321;
                    _1321 = 1.0;
                    float _1322;
                    int _1324 = 0;
                    for (;;)
                    {
                        bool _1334;
                        if (_1324 < 16)
                        {
                            _1334 = _1324 < capsuleCount;
                        }
                        else
                        {
                            _1334 = false;
                        }
                        if (_1334)
                        {
                            vec3 _1339 = capsuleBodies[_1324].xyz - pass_TEXCOORD0;
                            vec3 _1343 = _1339 - (_1314 * clamp(dot(_1339, _1314), 0.0, _1312));
                            if (dot(_1343, _1343) > (capsuleParts[_1324].z * capsuleParts[_1324].z))
                            {
                                _1322 = _1321;
                                int _1325 = _1324 + 1;
                                _1321 = _1322;
                                _1324 = _1325;
                                continue;
                            }
                            int _1353 = int(capsuleParts[_1324].x);
                            int _1356 = int(capsuleParts[_1324].y);
                            float _1358;
                            _1358 = _1321;
                            float _1359;
                            int _1361 = _1353;
                            for (;;)
                            {
                                bool _1370;
                                if (_1361 < (_1353 + _1356))
                                {
                                    _1370 = _1361 < 96;
                                }
                                else
                                {
                                    _1370 = false;
                                }
                                if (_1370)
                                {
                                    float _1435;
                                    do
                                    {
                                        vec3 _1378 = capsuleFrom[_1361].xyz - pass_TEXCOORD0;
                                        vec3 _1382 = capsuleTo[_1361].xyz - capsuleFrom[_1361].xyz;
                                        float _1384 = max(dot(_1382, _1382), 9.9999999392252902907785028219223e-09);
                                        float _1385 = dot(_1314, _1382);
                                        float _1387 = dot(_1382, _1378);
                                        float _1389 = _1384 - (_1385 * _1385);
                                        vec3 _1394 = _1378 + (_1382 * clamp((-_1387) / _1384, 0.0, 1.0));
                                        if (dot(_1394, _1394) < ((2.25 * capsuleFrom[_1361].w) * capsuleFrom[_1361].w))
                                        {
                                            _1435 = 1.0;
                                            break;
                                        }
                                        float _1410;
                                        if (_1389 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1410 = clamp(((dot(_1314, _1378) * _1384) - (_1385 * _1387)) / _1389, 0.0, _1312);
                                        }
                                        else
                                        {
                                            _1410 = 0.0;
                                        }
                                        vec3 _1416 = _1378 + (_1382 * clamp(((_1385 * _1410) - _1387) / _1384, 0.0, 1.0));
                                        float _1418 = clamp(dot(_1314, _1416), 0.0, _1312);
                                        float _1419 = max(_1418, capsuleFrom[_1361].w);
                                        float _1423 = length(_1416 - (_1314 * _1418)) / _1419;
                                        float _1424 = capsuleFrom[_1361].w / _1419;
                                        _1435 = 1.0 - clamp((min(_1423 + _1424, _1319) - max(_1423 - _1424, -_1319)) / (2.0 * _1319), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1359 = _1358 * _1435;
                                    _1358 = _1359;
                                    _1361++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1322 = _1358;
                            int _1325 = _1324 + 1;
                            _1321 = _1322;
                            _1324 = _1325;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1437 = _1302 * _1321;
                }
                else
                {
                    _1437 = _1302;
                }
                _1182 = _1181 + _1437;
            }
            else
            {
                _1182 = _1181;
            }
            _1181 = _1182;
            _1184++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1457;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1450 = texture(texture5, pass_TEXCOORD1).xyz;
        _1457 = surfaceGlow.xyz * (_1450 * ((_1450 * ((_1450 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1457 = surfaceGlow.xyz;
    }
    vec3 _1461 = (_1181 + _1457) * exposure;
    vec3 _1534;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1534 = _1461;
            break;
        }
        vec3 _1469 = pass_TEXCOORD0 - viewPos;
        float _1471 = max(length(_1469), 0.001000000047497451305389404296875);
        float _1473 = dot(_1469, sunDirection) / _1471;
        float _1476 = airAhead * airAhead;
        float _1482 = inversesqrt(max((1.0 + _1476) - ((2.0 * airAhead) * _1473), 9.9999997473787516355514526367188e-05));
        float _1511 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1514 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1515 = _1514 - _1511;
        float _1529;
        if (abs(_1515) > 0.001000000047497451305389404296875)
        {
            _1529 = (exp(-_1511) - exp(-_1514)) / _1515;
        }
        else
        {
            _1529 = exp(-_1511);
        }
        _1534 = mix(((airEven * (1.0 + (_1473 * _1473))) + (airForward * ((((1.0 - _1476) * _1482) * _1482) * _1482))) + airAround, _1461, exp((-airHides) * (_1471 * _1529)));
        break;
    } while(false);
    vec3 _1572;
    if (isUnbounded != 0)
    {
        _1572 = _1534;
    }
    else
    {
        vec3 _1571;
        do
        {
            float _1547 = max(_1534.x, max(_1534.y, _1534.z));
            if (_1547 < 0.7599999904632568359375)
            {
                _1571 = _1534;
                break;
            }
            float _1553 = 1.0 - (0.0576000027358531951904296875 / (_1547 + (-0.519999980926513671875)));
            _1571 = mix(mix(vec3(_1553), (_1534 * _1553) / vec3(_1547), vec3(1.0 / ((0.1500000059604644775390625 * (_1547 - _1553)) + 1.0))), mix(_1534, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1534, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1534)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1572 = _1571;
    }
    bool _1577;
    vec3 _1595;
    do
    {
        _1577 = mistAhead.w <= 0.0;
        if (_1577)
        {
            _1595 = viewPos;
            break;
        }
        vec3 _1582 = pass_TEXCOORD0 - mistEye;
        _1595 = mistEye + (_1582 * min(1.0 / max(dot(_1582, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1667;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1667 = _1572;
            break;
        }
        vec3 _1603 = pass_TEXCOORD0 - _1595;
        float _1608 = sqrt(dot(_1603, _1603) * dot(sunDirection.xz, sunDirection.xz));
        float _1617;
        if (_1608 > 9.9999997473787516355514526367188e-05)
        {
            _1617 = clamp(dot(_1603.xz, sunDirection.xz) / _1608, 0.0, 1.0);
        }
        else
        {
            _1617 = 0.0;
        }
        float _1644 = max((_1595.y - fogFloor) * fogThinning, -4.0);
        float _1647 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1648 = _1647 - _1644;
        float _1662;
        if (abs(_1648) > 0.001000000047497451305389404296875)
        {
            _1662 = (exp(-_1644) - exp(-_1647)) / _1648;
        }
        else
        {
            _1662 = exp(-_1644);
        }
        _1667 = mix(mix(fogColor, fogSunColor, vec3(_1617)) + (fogGlow * pow(clamp(dot(normalize(_1603), sunDirection), 0.0, 1.0), 12.0)), _1572, vec3(exp(((-fogThickness) * length(_1603)) * _1662)));
        break;
    } while(false);
    vec3 _1801;
    do
    {
        if (_1577)
        {
            _1801 = _1667;
            break;
        }
        vec3 _1674 = pass_TEXCOORD0 - mistEye;
        float _1678 = dot(_1674, mistAhead.xyz);
        vec2 _1692 = vec2(0.5) + ((vec2(dot(_1674, mistAcross.xyz), dot(_1674, mistUpward.xyz)) * 0.5) / vec2(max(_1678, 9.9999997473787516355514526367188e-05)));
        float _1700 = sqrt(clamp(_1678 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1703 = floor(_1700 + (-0.5));
        float _1704 = (_1700 - 1.0) - _1703;
        float _1705 = _1703 - 1.0;
        vec4 _1730;
        do
        {
            if (_1705 < 0.0)
            {
                _1730 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1720 = mistTile.xy * 0.5;
            _1730 = textureLod(mistMap, (vec2(_1705 - mistTile.z * trunc(_1705 / mistTile.z), floor(_1705 / mistTile.z)) + clamp(_1692, _1720, vec2(1.0) - _1720)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1731 = 0.5 - _1704;
        float _1737 = min(_1703 + 1.0, mistUpward.w - 1.0);
        vec4 _1762;
        do
        {
            if (_1737 < 0.0)
            {
                _1762 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1752 = mistTile.xy * 0.5;
            _1762 = textureLod(mistMap, (vec2(_1737 - mistTile.z * trunc(_1737 / mistTile.z), floor(_1737 / mistTile.z)) + clamp(_1692, _1752, vec2(1.0) - _1752)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1763 = 0.5 + _1704;
        vec4 _1791;
        do
        {
            if (_1703 < 0.0)
            {
                _1791 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1781 = mistTile.xy * 0.5;
            _1791 = textureLod(mistMap, (vec2(_1703 - mistTile.z * trunc(_1703 / mistTile.z), floor(_1703 / mistTile.z)) + clamp(_1692, _1781, vec2(1.0) - _1781)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1796 = ((_1730 * ((0.5 * _1731) * _1731)) + (_1791 * (0.75 - (_1704 * _1704)))) + (_1762 * ((0.5 * _1763) * _1763));
        _1801 = (_1667 * _1796.w) + _1796.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1801, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _236);
}
