// Made from lit_plain_mist_capsules_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. be8d7e6829941c3b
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
    vec4 _242 = texture(texture0, pass_TEXCOORD1);
    vec4 _247 = (_242 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _248 = _247.w;
    if (_248 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _254 = _247.xyz;
    vec3 _259 = _254 * ((_254 * ((_254 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _264 = normalize(pass_TEXCOORD3);
    vec3 _268 = normalize(viewPos - pass_TEXCOORD0);
    float _281;
    if ((surfaceMaps & 1) != 0)
    {
        _281 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _281 = surfaceNumbers.x;
    }
    float _292;
    if ((surfaceMaps & 4) != 0)
    {
        _292 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _292 = surfaceNumbers.y;
    }
    float _302;
    if ((surfaceMaps & 8) != 0)
    {
        _302 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _302 = 1.0;
    }
    vec3 _354;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _317 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _318 = dFdx(pass_TEXCOORD1);
        vec2 _319 = dFdy(pass_TEXCOORD1);
        vec3 _320 = dFdx(pass_TEXCOORD0);
        vec3 _322 = cross(dFdy(pass_TEXCOORD0), _264);
        vec3 _323 = cross(_264, _320);
        vec3 _328 = (_322 * _318.x) + (_323 * _319.x);
        vec3 _333 = (_322 * _318.y) + (_323 * _319.y);
        float _342 = inversesqrt(max(max(dot(_328, _328), dot(_333, _333)), 9.9999996826552253889678874634872e-21)) * ((dot(_320, _322) < 0.0) ? (-1.0) : 1.0);
        _354 = normalize((((_328 * _342) * _317.x) - ((_333 * _342) * _317.y)) + (_264 * _317.z));
    }
    else
    {
        _354 = _264;
    }
    vec3 _402;
    float _403;
    if (surfaceWetness > 0.0)
    {
        vec3 _360 = pass_TEXCOORD0 * 9.0;
        float _361 = _360.x;
        float _362 = _360.z;
        float _370 = _360.y;
        float _395 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_361 + (2.099999904632568359375 * sin(_362 * 0.699999988079071044921875))) + sin((_362 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_361 * 0.800000011920928955078125) + _370)))) + (0.5 * sin(((_361 + _362) * 2.900000095367431640625) + (_370 * 2.0)))) * 0.01200000010430812835693359375)));
        _402 = _259 * mix(1.0, 0.5, _395 * (1.0 - _281));
        _403 = mix(_292, min(_292, 0.180000007152557373046875), _395);
    }
    else
    {
        _402 = _259;
        _403 = _292;
    }
    float _404 = clamp(_403, 0.07999999821186065673828125, 1.0);
    vec3 _405 = dFdx(_354);
    vec3 _406 = dFdy(_354);
    float _411 = _404 * _404;
    float _417 = sqrt(sqrt(clamp((_411 * _411) + min(0.25 * (dot(_405, _405) + dot(_406, _406)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _419 = _402 * (1.0 - _281);
    vec3 _426 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _402, vec3(_281));
    vec3 _431 = normalize(sunDirection);
    float _432 = _417 * _417;
    float _433 = max(_432, 0.02999999932944774627685546875);
    vec3 _434 = _354 * _354;
    float _440 = _434.x;
    float _447 = _434.y;
    float _455 = _434.z;
    vec3 _458 = (((ambientCube[int(_354.x < 0.0)] * _440) + (ambientCube[(_354.y < 0.0) ? 3 : 2] * _447)) + (ambientCube[(_354.z < 0.0) ? 5 : 4] * _455)).xyz;
    float _506;
    vec3 _507;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _467 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _472 = _264 * _264;
        vec3 _500 = ((_467 * _467) * bakedRange) * clamp(_458 / max((((ambientCube[int(_264.x < 0.0)] * _472.x) + (ambientCube[(_264.y < 0.0) ? 3 : 2] * _472.y)) + (ambientCube[(_264.z < 0.0) ? 5 : 4] * _472.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _506 = clamp(dot(_500, vec3(0.333000004291534423828125)) / max(dot(_458, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _507 = _500;
    }
    else
    {
        _506 = 1.0;
        _507 = _458;
    }
    vec3 _513 = reflect(-_268, _354);
    vec4 _515 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _417) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _516 = _515.x;
    vec2 _526 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_516 * _516, exp2((-9.27999973297119140625) * max(dot(_354, _268), 0.001000000047497451305389404296875))) * _516) + _515.y)) + _515.zw;
    float _537;
    _537 = 0.0;
    float _538;
    int _540 = 0;
    for (;;)
    {
        bool _550;
        if (_540 < 16)
        {
            _550 = _540 < capsuleCount;
        }
        else
        {
            _550 = false;
        }
        if (_550)
        {
            vec3 _555 = capsuleBodies[_540].xyz - pass_TEXCOORD0;
            if (dot(_555, _555) > (capsuleBodies[_540].w * capsuleBodies[_540].w))
            {
                _538 = _537;
                int _541 = _540 + 1;
                _537 = _538;
                _540 = _541;
                continue;
            }
            int _565 = int(capsuleParts[_540].x);
            int _568 = int(capsuleParts[_540].y);
            float _570;
            _570 = _537;
            float _571;
            int _573 = _565;
            for (;;)
            {
                bool _582;
                if (_573 < (_565 + _568))
                {
                    _582 = _573 < 96;
                }
                else
                {
                    _582 = false;
                }
                if (_582)
                {
                    vec3 _592 = ((capsuleFrom[_573].xyz + capsuleTo[_573].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_592, _592) < (capsuleTo[_573].w * capsuleTo[_573].w))
                    {
                        vec3 _601 = capsuleFrom[_573].xyz - pass_TEXCOORD0;
                        vec3 _602 = capsuleTo[_573].xyz - pass_TEXCOORD0;
                        vec3 _603 = _602 - _601;
                        float _605 = max(dot(_603, _603), 9.9999999392252902907785028219223e-09);
                        float _608 = (-dot(_601, _603)) / _605;
                        vec3 _611 = _601 + (_603 * clamp(_608, 0.0, 1.0));
                        float _613 = max(length(_611), capsuleFrom[_573].w);
                        float _618 = inversesqrt(_605);
                        vec3 _619 = _603 * _618;
                        float _621 = max(length(_601), capsuleFrom[_573].w);
                        float _623 = max(length(_602), capsuleFrom[_573].w);
                        float _649 = capsuleTo[_573].w - ((0.5 * _605) * _618);
                        _571 = _570 + ((clamp((((dot(_354, _601) / _621) + (dot(_354, _602) / _623)) + ((2.0 * dot(_354, _611)) / _613)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _613) * _613) / max(_649 * _649, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_573].w * capsuleFrom[_573].w) / (_613 * _613)) + (((0.6366198062896728515625 * capsuleFrom[_573].w) / max(length(_601 + (_603 * _608)), capsuleFrom[_573].w)) * abs((dot(_602, _619) / _623) - (dot(_601, _619) / _621)))));
                    }
                    else
                    {
                        _571 = _570;
                    }
                    _570 = _571;
                    _573++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _538 = _570;
            int _541 = _540 + 1;
            _537 = _538;
            _540 = _541;
            continue;
        }
        else
        {
            break;
        }
    }
    float _663 = _302 * exp(-_537);
    vec3 _713;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _672 = _513 * _513;
            _713 = (((ambientCube[int(_513.x < 0.0)] * _672.x) + (ambientCube[(_513.y < 0.0) ? 3 : 2] * _672.y)) + (ambientCube[(_513.z < 0.0) ? 5 : 4] * _672.z)).xyz;
            break;
        }
        float _701 = _513.y;
        _713 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_701, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _432, 0.0199999995529651641845703125 + _432, _701)));
        break;
    } while(false);
    vec3 _717 = (((_507 * (1.0 + surfaceMoreSky)) * _419) + ((_713 * _506) * ((_426 * _526.x) + vec3(_526.y * clamp(50.0 * _426.y, 0.0, 1.0))))) * _663;
    vec3 _749;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _723 = -_354;
        _749 = _717 + ((((((ambientCube[int(_723.x < 0.0)] * _440) + (ambientCube[(_723.y < 0.0) ? 3 : 2] * _447)) + (ambientCube[(_723.z < 0.0) ? 5 : 4] * _455)).xyz * surfaceGlow.w) * _419) * _663);
    }
    else
    {
        _749 = _717;
    }
    vec3 _1240;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _764;
        int _768;
        float _995;
        do
        {
            _764 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _765 = dFdx(_764);
            vec3 _766 = dFdy(_764);
            _768 = shadowsEnabled;
            if (_768 == 0)
            {
                _995 = 0.0;
                break;
            }
            float _772 = dot(_264, _431);
            if (_772 <= 0.0)
            {
                _995 = 1.0;
                break;
            }
            if (_764.z > 1.0)
            {
                _995 = 0.0;
                break;
            }
            float _783 = 1.0 - (32.0 * shadowTexel);
            vec2 _787 = _764.xy - vec2(0.5);
            vec2 _792 = abs((_787 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _796 = max(_792.x, _792.y) * 2.0;
            bool _803;
            if (_796 >= _783)
            {
                _803 = shadowCount > 1;
            }
            else
            {
                _803 = false;
            }
            int _804 = int(_803);
            bool _805 = false;
            bool _806 = true;
            float _822;
            if (!_803)
            {
                _822 = _796;
            }
            else
            {
                vec2 _817 = abs((_787 * shadowAreas[1].x) + shadowAreas[1].yz);
                _822 = max(_817.x, _817.y) * 2.0;
            }
            if (_822 >= _783)
            {
                _995 = 0.0;
                break;
            }
            float _831 = _765.x;
            float _832 = _766.y;
            float _834 = _765.y;
            float _835 = _766.x;
            float _838 = _765.z;
            float _840 = _766.z;
            vec3 _870 = vec3(_765.xy * shadowAreas[_804].x, _838);
            vec3 _875 = vec3(_766.xy * shadowAreas[_804].x, _840);
            int _878 = 0;
            int _879 = 0;
            float _885 = shadowTexel * 0.75;
            float _886 = _764.z - ((shadowTexelDepth / shadowAreas[_804].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_772 * _772, 1.0)) / _772, ((length(vec2((_838 * _832) - (_834 * _840), (_831 * _840) - (_838 * _835))) / max(abs((_831 * _832) - (_834 * _835)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _892 = abs(_870.xy) + abs(_875.xy);
            float _896 = max(max(_892.x, _892.y), 1.0000000116860974230803549289703e-07);
            float _899 = min(1.0, (10.0 * shadowTexel) / _896);
            float _900 = 0.560000002384185791015625 * _899;
            vec3 _901 = _870 * _900;
            float _902 = 0.189999997615814208984375 * _899;
            vec3 _903 = _870 * _902;
            vec3 _904 = _875 * _900;
            vec3 _905 = _875 * _902;
            float _907 = shadowTexel * (-0.75);
            vec3 _909 = (_903 + _904) + vec3(_907, _907, 0.0);
            vec2 _913 = vec2(float(_804 - 2 * (_804 / 2)), 0.0) + vec3(((_787 * shadowAreas[_804].x) + vec2(0.5)) + shadowAreas[_804].yz, _886).xy;
            vec3 _926 = (_901 - _905) + vec3(_885, _907, 0.0);
            vec3 _940 = (_905 - _901) + vec3(_907, _885, 0.0);
            vec3 _954 = (vec3(_885, _885, 0.0) - _903) - _904;
            float _967 = 2.5 * shadowTexel;
            float _978 = clamp(((((((textureLod(shadowMap, vec3((_913 + _909.xy) * shadowSpace, _886 + min(_909.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_913 + _926.xy) * shadowSpace, _886 + min(_926.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_913 + _940.xy) * shadowSpace, _886 + min(_940.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_913 + _954.xy) * shadowSpace, _886 + min(_954.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _967 / clamp(1.5 * _896, shadowTexel * 0.3125, _967), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _979 = 2;
            int _980 = 1;
            float _994;
            if ((_803 ? 2 : 1) < shadowCount)
            {
                _994 = 1.0 - _978;
            }
            else
            {
                _994 = (1.0 - _978) * clamp((_783 - _822) * 8.3333339691162109375, 0.0, 1.0);
            }
            _995 = _994;
            break;
        } while(false);
        float _996 = 1.0 - _995;
        bool _1003;
        if (_768 != 0)
        {
            _1003 = shadowCount == 0;
        }
        else
        {
            _1003 = true;
        }
        bool _1009;
        if (!_1003)
        {
            _1009 = _764.z > 1.0;
        }
        else
        {
            _1009 = true;
        }
        bool _1034;
        if (!_1009)
        {
            int _1015 = shadowCount - 1;
            vec2 _1024 = abs(((_764.xy - vec2(0.5)) * shadowAreas[_1015].x) + shadowAreas[_1015].yz);
            _1034 = (max(_1024.x, _1024.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1034 = true;
        }
        float _1158;
        if (_1034)
        {
            float _1040 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1042;
            _1042 = 1.0;
            float _1043;
            int _1045 = 0;
            for (;;)
            {
                bool _1055;
                if (_1045 < 16)
                {
                    _1055 = _1045 < capsuleCount;
                }
                else
                {
                    _1055 = false;
                }
                if (_1055)
                {
                    vec3 _1060 = capsuleBodies[_1045].xyz - pass_TEXCOORD0;
                    vec3 _1064 = _1060 - (_431 * clamp(dot(_1060, _431), 0.0, 10000.0));
                    if (dot(_1064, _1064) > (capsuleParts[_1045].z * capsuleParts[_1045].z))
                    {
                        _1043 = _1042;
                        int _1046 = _1045 + 1;
                        _1042 = _1043;
                        _1045 = _1046;
                        continue;
                    }
                    int _1074 = int(capsuleParts[_1045].x);
                    int _1077 = int(capsuleParts[_1045].y);
                    float _1079;
                    _1079 = _1042;
                    float _1080;
                    int _1082 = _1074;
                    for (;;)
                    {
                        bool _1091;
                        if (_1082 < (_1074 + _1077))
                        {
                            _1091 = _1082 < 96;
                        }
                        else
                        {
                            _1091 = false;
                        }
                        if (_1091)
                        {
                            float _1156;
                            do
                            {
                                vec3 _1099 = capsuleFrom[_1082].xyz - pass_TEXCOORD0;
                                vec3 _1103 = capsuleTo[_1082].xyz - capsuleFrom[_1082].xyz;
                                float _1105 = max(dot(_1103, _1103), 9.9999999392252902907785028219223e-09);
                                float _1106 = dot(_431, _1103);
                                float _1108 = dot(_1103, _1099);
                                float _1110 = _1105 - (_1106 * _1106);
                                vec3 _1115 = _1099 + (_1103 * clamp((-_1108) / _1105, 0.0, 1.0));
                                if (dot(_1115, _1115) < ((2.25 * capsuleFrom[_1082].w) * capsuleFrom[_1082].w))
                                {
                                    _1156 = 1.0;
                                    break;
                                }
                                float _1131;
                                if (_1110 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1131 = clamp(((dot(_431, _1099) * _1105) - (_1106 * _1108)) / _1110, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1131 = 0.0;
                                }
                                vec3 _1137 = _1099 + (_1103 * clamp(((_1106 * _1131) - _1108) / _1105, 0.0, 1.0));
                                float _1139 = clamp(dot(_431, _1137), 0.0, 10000.0);
                                float _1140 = max(_1139, capsuleFrom[_1082].w);
                                float _1144 = length(_1137 - (_431 * _1139)) / _1140;
                                float _1145 = capsuleFrom[_1082].w / _1140;
                                _1156 = 1.0 - clamp((min(_1144 + _1145, _1040) - max(_1144 - _1145, -_1040)) / (2.0 * _1040), 0.0, 1.0);
                                break;
                            } while(false);
                            _1080 = _1079 * _1156;
                            _1079 = _1080;
                            _1082++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1043 = _1079;
                    int _1046 = _1045 + 1;
                    _1042 = _1043;
                    _1045 = _1046;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1158 = _996 * _1042;
        }
        else
        {
            _1158 = _996;
        }
        float _1159 = dot(_354, _431);
        vec3 _1162 = normalize(_431 + _268);
        vec3 _1163 = cross(_354, _1162);
        float _1165 = clamp(dot(_431, _1162), 0.0, 1.0);
        float _1168 = clamp(dot(_354, _1162), 0.0, 1.0) * _433;
        float _1172 = _433 / (dot(_1163, _1163) + (_1168 * _1168));
        float _1236;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1236 = 1.0;
                break;
            }
            vec2 _1213 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1215 = abs(_1213 - vec2(0.5));
            _1236 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1213, 0.0).x, clamp((0.5 - max(_1215.x, _1215.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1240 = _749 + ((((sunColor * clamp(_1159, 0.0, 1.0)) * (_419 + (_426 * min((_1172 * _1172) / (max(_1165 * _1165, 0.100000001490116119384765625) * ((_433 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _419) * (surfaceGlow.w * clamp(-_1159, 0.0, 1.0)))) * (_1158 * _1236));
    }
    else
    {
        _1240 = _749;
    }
    vec3 _1242;
    _1242 = _1240;
    vec3 _1243;
    int _1245 = 0;
    for (;;)
    {
        bool _1255;
        if (_1245 < 32)
        {
            _1255 = _1245 < lightCount;
        }
        else
        {
            _1255 = false;
        }
        if (_1255)
        {
            vec3 _1260 = lightPlace[_1245].xyz - pass_TEXCOORD0;
            float _1261 = dot(_1260, _1260);
            float _1264 = lightPlace[_1245].w * lightPlace[_1245].w;
            if (_1261 < _1264)
            {
                int _1276 = int(lightColor[_1245].w) & 3;
                vec3 _1289;
                if (_1276 >= 2)
                {
                    _1289 = _1260 + (lightSide[_1245].xyz * clamp((-dot(_1260, lightSide[_1245].xyz)) / max(dot(lightSide[_1245].xyz, lightSide[_1245].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1289 = _1260;
                }
                float _1290 = dot(_1289, _1289);
                vec3 _1293 = _1289 * inversesqrt(max(_1290, 9.9999999747524270787835121154785e-07));
                float _1294 = _1261 / _1264;
                float _1297 = clamp(1.0 - (_1294 * _1294), 0.0, 1.0);
                float _1303 = (_1297 * _1297) / max(_1290, max(lightAim[_1245].w * lightAim[_1245].w, 0.00999999977648258209228515625));
                float _1327;
                if (_1276 == 1)
                {
                    float _1315 = clamp((dot(-_1293, lightAim[_1245].xyz) - lightSide[_1245].x) * lightSide[_1245].y, 0.0, 1.0);
                    _1327 = _1303 * (_1315 * _1315);
                }
                else
                {
                    float _1326;
                    if (_1276 == 2)
                    {
                        _1326 = _1303 * clamp(-dot(_1293, lightAim[_1245].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1326 = _1303;
                    }
                    _1327 = _1326;
                }
                bvec3 _1336 = bvec3((int(lightColor[_1245].w) & 64) != 0);
                vec3 _1341 = normalize(_1293 + _268);
                vec3 _1342 = cross(_354, _1341);
                float _1344 = clamp(dot(_1293, _1341), 0.0, 1.0);
                float _1347 = clamp(dot(_354, _1341), 0.0, 1.0) * _433;
                float _1351 = _433 / (dot(_1342, _1342) + (_1347 * _1347));
                vec3 _1363 = (min(lightColor[_1245].xyz * _1327, vec3(1000.0)) * clamp(dot(_354, _1293), 0.0, 1.0)) * (vec3(_1336.x ? vec3(0.0).x : _419.x, _1336.y ? vec3(0.0).y : _419.y, _1336.z ? vec3(0.0).z : _419.z) + (_426 * min((_1351 * _1351) / (max(_1344 * _1344, 0.100000001490116119384765625) * ((_433 * 4.0) + 2.0)), 64.0)));
                bool _1369;
                if (lightColor[_1245].w >= 128.0)
                {
                    _1369 = any(greaterThan(_1363, vec3(0.0)));
                }
                else
                {
                    _1369 = false;
                }
                vec3 _1498;
                if (_1369)
                {
                    float _1373 = max(length(_1260), 0.001000000047497451305389404296875);
                    vec3 _1375 = _1260 / vec3(_1373);
                    float _1380 = max(max(lightAim[_1245].w, 0.0199999995529651641845703125) / _1373, 0.00200000009499490261077880859375);
                    float _1382;
                    _1382 = 1.0;
                    float _1383;
                    int _1385 = 0;
                    for (;;)
                    {
                        bool _1395;
                        if (_1385 < 16)
                        {
                            _1395 = _1385 < capsuleCount;
                        }
                        else
                        {
                            _1395 = false;
                        }
                        if (_1395)
                        {
                            vec3 _1400 = capsuleBodies[_1385].xyz - pass_TEXCOORD0;
                            vec3 _1404 = _1400 - (_1375 * clamp(dot(_1400, _1375), 0.0, _1373));
                            if (dot(_1404, _1404) > (capsuleParts[_1385].z * capsuleParts[_1385].z))
                            {
                                _1383 = _1382;
                                int _1386 = _1385 + 1;
                                _1382 = _1383;
                                _1385 = _1386;
                                continue;
                            }
                            int _1414 = int(capsuleParts[_1385].x);
                            int _1417 = int(capsuleParts[_1385].y);
                            float _1419;
                            _1419 = _1382;
                            float _1420;
                            int _1422 = _1414;
                            for (;;)
                            {
                                bool _1431;
                                if (_1422 < (_1414 + _1417))
                                {
                                    _1431 = _1422 < 96;
                                }
                                else
                                {
                                    _1431 = false;
                                }
                                if (_1431)
                                {
                                    float _1496;
                                    do
                                    {
                                        vec3 _1439 = capsuleFrom[_1422].xyz - pass_TEXCOORD0;
                                        vec3 _1443 = capsuleTo[_1422].xyz - capsuleFrom[_1422].xyz;
                                        float _1445 = max(dot(_1443, _1443), 9.9999999392252902907785028219223e-09);
                                        float _1446 = dot(_1375, _1443);
                                        float _1448 = dot(_1443, _1439);
                                        float _1450 = _1445 - (_1446 * _1446);
                                        vec3 _1455 = _1439 + (_1443 * clamp((-_1448) / _1445, 0.0, 1.0));
                                        if (dot(_1455, _1455) < ((2.25 * capsuleFrom[_1422].w) * capsuleFrom[_1422].w))
                                        {
                                            _1496 = 1.0;
                                            break;
                                        }
                                        float _1471;
                                        if (_1450 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1471 = clamp(((dot(_1375, _1439) * _1445) - (_1446 * _1448)) / _1450, 0.0, _1373);
                                        }
                                        else
                                        {
                                            _1471 = 0.0;
                                        }
                                        vec3 _1477 = _1439 + (_1443 * clamp(((_1446 * _1471) - _1448) / _1445, 0.0, 1.0));
                                        float _1479 = clamp(dot(_1375, _1477), 0.0, _1373);
                                        float _1480 = max(_1479, capsuleFrom[_1422].w);
                                        float _1484 = length(_1477 - (_1375 * _1479)) / _1480;
                                        float _1485 = capsuleFrom[_1422].w / _1480;
                                        _1496 = 1.0 - clamp((min(_1484 + _1485, _1380) - max(_1484 - _1485, -_1380)) / (2.0 * _1380), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1420 = _1419 * _1496;
                                    _1419 = _1420;
                                    _1422++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1383 = _1419;
                            int _1386 = _1385 + 1;
                            _1382 = _1383;
                            _1385 = _1386;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1498 = _1363 * _1382;
                }
                else
                {
                    _1498 = _1363;
                }
                _1243 = _1242 + _1498;
            }
            else
            {
                _1243 = _1242;
            }
            _1242 = _1243;
            _1245++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1518;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1511 = texture(texture5, pass_TEXCOORD1).xyz;
        _1518 = surfaceGlow.xyz * (_1511 * ((_1511 * ((_1511 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1518 = surfaceGlow.xyz;
    }
    vec3 _1522 = (_1242 + _1518) * exposure;
    vec3 _1595;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1595 = _1522;
            break;
        }
        vec3 _1530 = pass_TEXCOORD0 - viewPos;
        float _1532 = max(length(_1530), 0.001000000047497451305389404296875);
        float _1534 = dot(_1530, sunDirection) / _1532;
        float _1537 = airAhead * airAhead;
        float _1543 = inversesqrt(max((1.0 + _1537) - ((2.0 * airAhead) * _1534), 9.9999997473787516355514526367188e-05));
        float _1572 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1575 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1576 = _1575 - _1572;
        float _1590;
        if (abs(_1576) > 0.001000000047497451305389404296875)
        {
            _1590 = (exp(-_1572) - exp(-_1575)) / _1576;
        }
        else
        {
            _1590 = exp(-_1572);
        }
        _1595 = mix(((airEven * (1.0 + (_1534 * _1534))) + (airForward * ((((1.0 - _1537) * _1543) * _1543) * _1543))) + airAround, _1522, exp((-airHides) * (_1532 * _1590)));
        break;
    } while(false);
    vec3 _1633;
    if (isUnbounded != 0)
    {
        _1633 = _1595;
    }
    else
    {
        vec3 _1632;
        do
        {
            float _1608 = max(_1595.x, max(_1595.y, _1595.z));
            if (_1608 < 0.7599999904632568359375)
            {
                _1632 = _1595;
                break;
            }
            float _1614 = 1.0 - (0.0576000027358531951904296875 / (_1608 + (-0.519999980926513671875)));
            _1632 = mix(mix(vec3(_1614), (_1595 * _1614) / vec3(_1608), vec3(1.0 / ((0.1500000059604644775390625 * (_1608 - _1614)) + 1.0))), mix(_1595, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1595, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1595)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1633 = _1632;
    }
    bool _1638;
    vec3 _1656;
    do
    {
        _1638 = mistAhead.w <= 0.0;
        if (_1638)
        {
            _1656 = viewPos;
            break;
        }
        vec3 _1643 = pass_TEXCOORD0 - mistEye;
        _1656 = mistEye + (_1643 * min(1.0 / max(dot(_1643, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1728;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1728 = _1633;
            break;
        }
        vec3 _1664 = pass_TEXCOORD0 - _1656;
        float _1669 = sqrt(dot(_1664, _1664) * dot(sunDirection.xz, sunDirection.xz));
        float _1678;
        if (_1669 > 9.9999997473787516355514526367188e-05)
        {
            _1678 = clamp(dot(_1664.xz, sunDirection.xz) / _1669, 0.0, 1.0);
        }
        else
        {
            _1678 = 0.0;
        }
        float _1705 = max((_1656.y - fogFloor) * fogThinning, -4.0);
        float _1708 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1709 = _1708 - _1705;
        float _1723;
        if (abs(_1709) > 0.001000000047497451305389404296875)
        {
            _1723 = (exp(-_1705) - exp(-_1708)) / _1709;
        }
        else
        {
            _1723 = exp(-_1705);
        }
        _1728 = mix(mix(fogColor, fogSunColor, vec3(_1678)) + (fogGlow * pow(clamp(dot(normalize(_1664), sunDirection), 0.0, 1.0), 12.0)), _1633, vec3(exp(((-fogThickness) * length(_1664)) * _1723)));
        break;
    } while(false);
    vec3 _1862;
    do
    {
        if (_1638)
        {
            _1862 = _1728;
            break;
        }
        vec3 _1735 = pass_TEXCOORD0 - mistEye;
        float _1739 = dot(_1735, mistAhead.xyz);
        vec2 _1753 = vec2(0.5) + ((vec2(dot(_1735, mistAcross.xyz), dot(_1735, mistUpward.xyz)) * 0.5) / vec2(max(_1739, 9.9999997473787516355514526367188e-05)));
        float _1761 = sqrt(clamp(_1739 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1764 = floor(_1761 + (-0.5));
        float _1765 = (_1761 - 1.0) - _1764;
        float _1766 = _1764 - 1.0;
        vec4 _1791;
        do
        {
            if (_1766 < 0.0)
            {
                _1791 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1781 = mistTile.xy * 0.5;
            _1791 = textureLod(mistMap, (vec2(_1766 - mistTile.z * trunc(_1766 / mistTile.z), floor(_1766 / mistTile.z)) + clamp(_1753, _1781, vec2(1.0) - _1781)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1792 = 0.5 - _1765;
        float _1798 = min(_1764 + 1.0, mistUpward.w - 1.0);
        vec4 _1823;
        do
        {
            if (_1798 < 0.0)
            {
                _1823 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1813 = mistTile.xy * 0.5;
            _1823 = textureLod(mistMap, (vec2(_1798 - mistTile.z * trunc(_1798 / mistTile.z), floor(_1798 / mistTile.z)) + clamp(_1753, _1813, vec2(1.0) - _1813)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1824 = 0.5 + _1765;
        vec4 _1852;
        do
        {
            if (_1764 < 0.0)
            {
                _1852 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1842 = mistTile.xy * 0.5;
            _1852 = textureLod(mistMap, (vec2(_1764 - mistTile.z * trunc(_1764 / mistTile.z), floor(_1764 / mistTile.z)) + clamp(_1753, _1842, vec2(1.0) - _1842)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1857 = ((_1791 * ((0.5 * _1792) * _1792)) + (_1852 * (0.75 - (_1765 * _1765)))) + (_1823 * ((0.5 * _1824) * _1824));
        _1862 = (_1728 * _1857.w) + _1857.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1862, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _248);
}
