// Made from lit_plain_mist_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. b6ede618a338ab1b
uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec4 surfaceGlow;
uniform vec4 paintLayers[5];
uniform vec4 paintLook;
uniform vec4 paintSand[2];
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
uniform sampler2D texture2;
uniform sampler2D texture3;
uniform sampler2D texture4;
uniform sampler2D texture5;
uniform sampler2D bakedMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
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
    vec3 _294 = normalize(pass_TEXCOORD3);
    vec3 _295 = dFdx(pass_TEXCOORD0);
    vec3 _296 = dFdy(pass_TEXCOORD0);
    vec3 _297 = cross(_295, _296);
    vec3 _304;
    if (dot(_297, _294) < 0.0)
    {
        _304 = -_297;
    }
    else
    {
        _304 = _297;
    }
    vec2 _309 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _310 = _295.xz;
    vec2 _311 = _310 * paintLook.x;
    vec2 _312 = _296.xz;
    vec2 _313 = _312 * paintLook.x;
    float _314 = _294.x;
    float _316 = _294.z;
    bool _318 = abs(_314) > abs(_316);
    vec2 _324;
    if (_318)
    {
        _324 = pass_TEXCOORD0.zy;
    }
    else
    {
        _324 = pass_TEXCOORD0.xy;
    }
    vec2 _325 = _324 * paintLook.x;
    vec2 _331;
    if (_318)
    {
        _331 = _295.zy;
    }
    else
    {
        _331 = _295.xy;
    }
    vec2 _332 = _331 * paintLook.x;
    vec2 _338;
    if (_318)
    {
        _338 = _296.zy;
    }
    else
    {
        _338 = _296.xy;
    }
    vec2 _339 = _338 * paintLook.x;
    float _340 = _294.y;
    float _341 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _340);
    float _342 = 1.0 - _341;
    float _343 = _309.x;
    float _345 = _309.y;
    vec2 _352 = vec2((_343 * 0.800000011920928955078125) - (_345 * 0.60000002384185791015625), (_343 * 0.60000002384185791015625) + (_345 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _353 = _311.x;
    float _355 = _311.y;
    vec2 _362 = vec2((_353 * 0.800000011920928955078125) - (_355 * 0.60000002384185791015625), (_353 * 0.60000002384185791015625) + (_355 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _363 = _313.x;
    float _365 = _313.y;
    vec2 _372 = vec2((_363 * 0.800000011920928955078125) - (_365 * 0.60000002384185791015625), (_363 * 0.60000002384185791015625) + (_365 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _284[5];
    _284[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _284[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _284[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _284[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _284[0] = clamp((((1.0 - _284[1]) - _284[2]) - _284[3]) - _284[4], 0.0, 1.0);
    float _402;
    float _405;
    _402 = paintLayers[3].w;
    _405 = 0.0;
    vec4 _285[5];
    vec3 _286[5];
    vec3 _287[5];
    float _403;
    float _406;
    for (int _407 = 0; _407 < 5; _402 = _403, _405 = _406, _407++)
    {
        _285[_407] = vec4(0.0);
        _286[_407] = vec3(0.0);
        _287[_407] = vec3(1.0);
        if (_284[_407] > 0.0040000001899898052215576171875)
        {
            vec4 _459;
            if (_342 < 1.0)
            {
                vec4 _458;
                do
                {
                    if (_407 == 0)
                    {
                        _458 = textureGrad(texture0, _309, _311, _313);
                        break;
                    }
                    if (_407 == 1)
                    {
                        _458 = textureGrad(texture1, _309, _311, _313);
                        break;
                    }
                    if (_407 == 2)
                    {
                        _458 = textureGrad(texture2, _309, _311, _313);
                        break;
                    }
                    if (_407 == 3)
                    {
                        _458 = textureGrad(texture3, _309, _311, _313);
                        break;
                    }
                    _458 = textureGrad(texture4, _309, _311, _313);
                    break;
                } while(false);
                _459 = _458;
            }
            else
            {
                _459 = vec4(0.0);
            }
            vec4 _499;
            if (_342 > 0.0)
            {
                vec4 _498;
                do
                {
                    if (_407 == 0)
                    {
                        _498 = textureGrad(texture0, _325, _332, _339);
                        break;
                    }
                    if (_407 == 1)
                    {
                        _498 = textureGrad(texture1, _325, _332, _339);
                        break;
                    }
                    if (_407 == 2)
                    {
                        _498 = textureGrad(texture2, _325, _332, _339);
                        break;
                    }
                    if (_407 == 3)
                    {
                        _498 = textureGrad(texture3, _325, _332, _339);
                        break;
                    }
                    _498 = textureGrad(texture4, _325, _332, _339);
                    break;
                } while(false);
                _499 = _498;
            }
            else
            {
                _499 = vec4(0.0);
            }
            _285[_407] = mix(_459, _499, vec4(_342));
            vec4 _536;
            do
            {
                if (_407 == 0)
                {
                    _536 = textureGrad(texture0, _352, _362, _372);
                    break;
                }
                if (_407 == 1)
                {
                    _536 = textureGrad(texture1, _352, _362, _372);
                    break;
                }
                if (_407 == 2)
                {
                    _536 = textureGrad(texture2, _352, _362, _372);
                    break;
                }
                if (_407 == 3)
                {
                    _536 = textureGrad(texture3, _352, _362, _372);
                    break;
                }
                _536 = textureGrad(texture4, _352, _362, _372);
                break;
            } while(false);
            _285[_407].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _536.z));
            vec2 _547 = ((_459.xy * 2.0) - vec2(1.0)) * (_341 * 2.0);
            vec2 _552 = ((_499.xy * 2.0) - vec2(1.0)) * (_342 * 2.0);
            vec3 _565;
            if (_318)
            {
                _565 = vec3(0.0, _552.yx);
            }
            else
            {
                _565 = vec3(_552, 0.0);
            }
            _286[_407] = vec3(_547.x, 0.0, _547.y) + _565;
            float _1300;
            if (_407 == 3)
            {
                float _570 = length(_295);
                float _571 = length(_296);
                float _575 = max(min(_570, _571), max(_570, _571) * 0.300000011920928955078125);
                vec2 _579 = pass_TEXCOORD0.xz - paintSand[0].xy;
                vec3 _603;
                if (paintSand[1].x > 0.0)
                {
                    vec2 _587 = abs(_579 - paintSand[0].zw);
                    _603 = textureLod(texture5, _579 * paintSand[1].x, 0.0).xyz * (1.0 - smoothstep(0.85000002384185791015625, 1.0, max(_587.x, _587.y) / paintSand[1].y));
                }
                else
                {
                    _603 = vec3(0.0);
                }
                float _605 = smoothstep(0.0500000007450580596923828125, 0.60000002384185791015625, _603.x);
                float _607 = (1.0 - _605) * _341;
                vec2 _1012;
                float _1013;
                if (_607 > 0.0)
                {
                    vec3 _1004;
                    do
                    {
                        vec2 _616 = pass_TEXCOORD0.xz * 1.0499999523162841796875;
                        vec2 _617 = floor(_616);
                        ivec2 _618 = ivec2(_617);
                        vec2 _619 = _616 - _617;
                        vec2 _623 = (_619 * _619) * (vec2(3.0) - (_619 * 2.0));
                        uint _634 = ((uint(_618.x) * 73856093u) ^ (uint(_618.y) * 19349663u)) ^ 250478373u;
                        uint _637 = (_634 ^ (_634 >> 15u)) * 2246822519u;
                        uint _640 = (_637 ^ (_637 >> 13u)) * 3266489917u;
                        float _645 = float((_640 ^ (_640 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _646 = _618 + ivec2(1, 0);
                        uint _654 = ((uint(_646.x) * 73856093u) ^ (uint(_646.y) * 19349663u)) ^ 250478373u;
                        uint _657 = (_654 ^ (_654 >> 15u)) * 2246822519u;
                        uint _660 = (_657 ^ (_657 >> 13u)) * 3266489917u;
                        float _665 = float((_660 ^ (_660 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _666 = _618 + ivec2(0, 1);
                        uint _674 = ((uint(_666.x) * 73856093u) ^ (uint(_666.y) * 19349663u)) ^ 250478373u;
                        uint _677 = (_674 ^ (_674 >> 15u)) * 2246822519u;
                        uint _680 = (_677 ^ (_677 >> 13u)) * 3266489917u;
                        float _685 = float((_680 ^ (_680 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _688 = _618 + ivec2(1);
                        uint _696 = ((uint(_688.x) * 73856093u) ^ (uint(_688.y) * 19349663u)) ^ 250478373u;
                        uint _699 = (_696 ^ (_696 >> 15u)) * 2246822519u;
                        uint _702 = (_699 ^ (_699 >> 13u)) * 3266489917u;
                        float _708 = ((_645 - _665) - _685) + (float((_702 ^ (_702 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _709 = _665 - _645;
                        float _710 = _685 - _645;
                        float _717 = _623.x;
                        float _720 = _623.y;
                        float _727 = ((((_645 + (_709 * _717)) + (_710 * _720)) + ((_708 * _717) * _720)) * 2.0) - 1.0;
                        vec2 _731 = pass_TEXCOORD0.xz * 3.099999904632568359375;
                        vec2 _732 = floor(_731);
                        ivec2 _733 = ivec2(_732);
                        vec2 _734 = _731 - _732;
                        vec2 _738 = (_734 * _734) * (vec2(3.0) - (_734 * 2.0));
                        uint _749 = ((uint(_733.x) * 73856093u) ^ (uint(_733.y) * 19349663u)) ^ 417463955u;
                        uint _752 = (_749 ^ (_749 >> 15u)) * 2246822519u;
                        uint _755 = (_752 ^ (_752 >> 13u)) * 3266489917u;
                        float _760 = float((_755 ^ (_755 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _761 = _733 + ivec2(1, 0);
                        uint _769 = ((uint(_761.x) * 73856093u) ^ (uint(_761.y) * 19349663u)) ^ 417463955u;
                        uint _772 = (_769 ^ (_769 >> 15u)) * 2246822519u;
                        uint _775 = (_772 ^ (_772 >> 13u)) * 3266489917u;
                        float _780 = float((_775 ^ (_775 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _781 = _733 + ivec2(0, 1);
                        uint _789 = ((uint(_781.x) * 73856093u) ^ (uint(_781.y) * 19349663u)) ^ 417463955u;
                        uint _792 = (_789 ^ (_789 >> 15u)) * 2246822519u;
                        uint _795 = (_792 ^ (_792 >> 13u)) * 3266489917u;
                        float _800 = float((_795 ^ (_795 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _803 = _733 + ivec2(1);
                        uint _811 = ((uint(_803.x) * 73856093u) ^ (uint(_803.y) * 19349663u)) ^ 417463955u;
                        uint _814 = (_811 ^ (_811 >> 15u)) * 2246822519u;
                        uint _817 = (_814 ^ (_814 >> 13u)) * 3266489917u;
                        float _823 = ((_760 - _780) - _800) + (float((_817 ^ (_817 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _824 = _780 - _760;
                        float _825 = _800 - _760;
                        float _832 = _738.x;
                        float _835 = _738.y;
                        float _842 = ((((_760 + (_824 * _832)) + (_825 * _835)) + ((_823 * _832) * _835)) * 2.0) - 1.0;
                        vec2 _858 = ((paintSand[1].zw * vec2(10.5263156890869140625)) + (vec3((((_619 * 6.0) * (vec2(1.0) - _619)) * (vec2(_709, _710) + (_623.yx * _708))) * 2.0, _727).xy * 1.5750000476837158203125)) + (vec3((((_734 * 6.0) * (vec2(1.0) - _734)) * (vec2(_824, _825) + (_738.yx * _823))) * 2.0, _842).xy * 0.99199998378753662109375);
                        float _863 = abs(dot(_858, _310)) + abs(dot(_858, _312));
                        float _865 = 1.0 - smoothstep(0.25, 0.699999988079071044921875, _863);
                        if (_865 <= 0.0)
                        {
                            _1004 = vec3(0.0, 0.0, 0.4000000059604644775390625);
                            break;
                        }
                        vec2 _869 = pass_TEXCOORD0.xz * 0.800000011920928955078125;
                        vec2 _870 = floor(_869);
                        ivec2 _871 = ivec2(_870);
                        vec2 _872 = _869 - _870;
                        vec2 _876 = (_872 * _872) * (vec2(3.0) - (_872 * 2.0));
                        uint _884 = ((uint(_871.x) * 73856093u) ^ (uint(_871.y) * 19349663u)) ^ 584449537u;
                        uint _887 = (_884 ^ (_884 >> 15u)) * 2246822519u;
                        uint _890 = (_887 ^ (_887 >> 13u)) * 3266489917u;
                        float _895 = float((_890 ^ (_890 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _896 = _871 + ivec2(1, 0);
                        uint _904 = ((uint(_896.x) * 73856093u) ^ (uint(_896.y) * 19349663u)) ^ 584449537u;
                        uint _907 = (_904 ^ (_904 >> 15u)) * 2246822519u;
                        uint _910 = (_907 ^ (_907 >> 13u)) * 3266489917u;
                        float _915 = float((_910 ^ (_910 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _916 = _871 + ivec2(0, 1);
                        uint _924 = ((uint(_916.x) * 73856093u) ^ (uint(_916.y) * 19349663u)) ^ 584449537u;
                        uint _927 = (_924 ^ (_924 >> 15u)) * 2246822519u;
                        uint _930 = (_927 ^ (_927 >> 13u)) * 3266489917u;
                        float _935 = float((_930 ^ (_930 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _938 = _871 + ivec2(1);
                        uint _946 = ((uint(_938.x) * 73856093u) ^ (uint(_938.y) * 19349663u)) ^ 584449537u;
                        uint _949 = (_946 ^ (_946 >> 15u)) * 2246822519u;
                        uint _952 = (_949 ^ (_949 >> 13u)) * 3266489917u;
                        float _960 = _876.x;
                        float _964 = _876.y;
                        float _976 = 0.4000000059604644775390625 + (0.60000002384185791015625 * clamp(((((((_895 + ((_915 - _895) * _960)) + ((_935 - _895) * _964)) + (((((_895 - _915) - _935) + (float((_952 ^ (_952 >> 16u)) >> 8u) * 5.9604644775390625e-08)) * _960) * _964)) * 2.0) - 1.0) * 0.89999997615814208984375) + 0.550000011920928955078125, 0.0, 1.0));
                        float _977 = fract(((dot(pass_TEXCOORD0.xz, paintSand[1].zw) * 10.5263156890869140625) + (_727 * 1.5)) + (_842 * 0.319999992847442626953125));
                        float _979 = clamp(_977 * 1.470588207244873046875, 0.0, 1.0);
                        float _984 = max(0.0500000007450580596923828125, _863 * 0.5);
                        float _987 = smoothstep(0.680000007152557373046875 - _984, 0.680000007152557373046875 + _984, _977);
                        float _989 = 1.0 - clamp((_977 - 0.680000007152557373046875) * 3.125, 0.0, 1.0);
                        vec2 _998 = _858 * (((mix(_979 * 2.94117641448974609375, _989 * (-6.25), _987) * 0.0089999996125698089599609375) * _976) * _865);
                        _1004 = vec3(_998, mix(0.4000000059604644775390625, mix(_979 * _979, _989 * _989, _987), _976 * _865));
                        break;
                    } while(false);
                    vec3 _1005 = _1004 * _607;
                    _1012 = _1005.xy;
                    _1013 = 1.0 + ((_1005.z - (0.4000000059604644775390625 * _607)) * 0.119999997317790985107421875);
                }
                else
                {
                    _1012 = vec2(0.0);
                    _1013 = 1.0;
                }
                float _1017 = (_605 * mix(0.25, 1.0, _603.y)) * _340;
                float _1020 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _575 * 33.33333587646484375);
                vec3 _1141;
                if (_1020 > 0.0)
                {
                    vec2 _1025 = pass_TEXCOORD0.xz * vec2(33.33333587646484375);
                    vec2 _1026 = floor(_1025);
                    ivec2 _1027 = ivec2(_1026);
                    vec2 _1028 = _1025 - _1026;
                    vec2 _1032 = (_1028 * _1028) * (vec2(3.0) - (_1028 * 2.0));
                    uint _1043 = ((uint(_1027.x) * 73856093u) ^ (uint(_1027.y) * 19349663u)) ^ 918420701u;
                    uint _1046 = (_1043 ^ (_1043 >> 15u)) * 2246822519u;
                    uint _1049 = (_1046 ^ (_1046 >> 13u)) * 3266489917u;
                    float _1054 = float((_1049 ^ (_1049 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1055 = _1027 + ivec2(1, 0);
                    uint _1063 = ((uint(_1055.x) * 73856093u) ^ (uint(_1055.y) * 19349663u)) ^ 918420701u;
                    uint _1066 = (_1063 ^ (_1063 >> 15u)) * 2246822519u;
                    uint _1069 = (_1066 ^ (_1066 >> 13u)) * 3266489917u;
                    float _1074 = float((_1069 ^ (_1069 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1075 = _1027 + ivec2(0, 1);
                    uint _1083 = ((uint(_1075.x) * 73856093u) ^ (uint(_1075.y) * 19349663u)) ^ 918420701u;
                    uint _1086 = (_1083 ^ (_1083 >> 15u)) * 2246822519u;
                    uint _1089 = (_1086 ^ (_1086 >> 13u)) * 3266489917u;
                    float _1094 = float((_1089 ^ (_1089 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1097 = _1027 + ivec2(1);
                    uint _1105 = ((uint(_1097.x) * 73856093u) ^ (uint(_1097.y) * 19349663u)) ^ 918420701u;
                    uint _1108 = (_1105 ^ (_1105 >> 15u)) * 2246822519u;
                    uint _1111 = (_1108 ^ (_1108 >> 13u)) * 3266489917u;
                    float _1117 = ((_1054 - _1074) - _1094) + (float((_1111 ^ (_1111 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1118 = _1074 - _1054;
                    float _1119 = _1094 - _1054;
                    float _1126 = _1032.x;
                    float _1129 = _1032.y;
                    _1141 = vec3((((_1028 * 6.0) * (vec2(1.0) - _1028)) * (vec2(_1118, _1119) + (_1032.yx * _1117))) * 2.0, ((((_1054 + (_1118 * _1126)) + (_1119 * _1129)) + ((_1117 * _1126) * _1129)) * 2.0) - 1.0) * _1020;
                }
                else
                {
                    _1141 = vec3(0.0);
                }
                float _1148 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _575 * 249.9999847412109375);
                vec3 _1269;
                if (_1148 > 0.0)
                {
                    vec2 _1153 = pass_TEXCOORD0.xz * vec2(249.9999847412109375);
                    vec2 _1154 = floor(_1153);
                    ivec2 _1155 = ivec2(_1154);
                    vec2 _1156 = _1153 - _1154;
                    vec2 _1160 = (_1156 * _1156) * (vec2(3.0) - (_1156 * 2.0));
                    uint _1171 = ((uint(_1155.x) * 73856093u) ^ (uint(_1155.y) * 19349663u)) ^ 1419377447u;
                    uint _1174 = (_1171 ^ (_1171 >> 15u)) * 2246822519u;
                    uint _1177 = (_1174 ^ (_1174 >> 13u)) * 3266489917u;
                    float _1182 = float((_1177 ^ (_1177 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1183 = _1155 + ivec2(1, 0);
                    uint _1191 = ((uint(_1183.x) * 73856093u) ^ (uint(_1183.y) * 19349663u)) ^ 1419377447u;
                    uint _1194 = (_1191 ^ (_1191 >> 15u)) * 2246822519u;
                    uint _1197 = (_1194 ^ (_1194 >> 13u)) * 3266489917u;
                    float _1202 = float((_1197 ^ (_1197 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1203 = _1155 + ivec2(0, 1);
                    uint _1211 = ((uint(_1203.x) * 73856093u) ^ (uint(_1203.y) * 19349663u)) ^ 1419377447u;
                    uint _1214 = (_1211 ^ (_1211 >> 15u)) * 2246822519u;
                    uint _1217 = (_1214 ^ (_1214 >> 13u)) * 3266489917u;
                    float _1222 = float((_1217 ^ (_1217 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1225 = _1155 + ivec2(1);
                    uint _1233 = ((uint(_1225.x) * 73856093u) ^ (uint(_1225.y) * 19349663u)) ^ 1419377447u;
                    uint _1236 = (_1233 ^ (_1233 >> 15u)) * 2246822519u;
                    uint _1239 = (_1236 ^ (_1236 >> 13u)) * 3266489917u;
                    float _1245 = ((_1182 - _1202) - _1222) + (float((_1239 ^ (_1239 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1246 = _1202 - _1182;
                    float _1247 = _1222 - _1182;
                    float _1254 = _1160.x;
                    float _1257 = _1160.y;
                    _1269 = vec3((((_1156 * 6.0) * (vec2(1.0) - _1156)) * (vec2(_1246, _1247) + (_1160.yx * _1245))) * 2.0, ((((_1182 + (_1246 * _1254)) + (_1247 * _1257)) + ((_1245 * _1254) * _1257)) * 2.0) - 1.0) * _1148;
                }
                else
                {
                    _1269 = vec3(0.0);
                }
                vec2 _1272 = (_1012 + (_1141.xy * mix(0.02999999932944774627685546875, 0.119999997317790985107421875, _1017))) + (_1269.xy * 0.100000001490116119384765625);
                float _1283 = smoothstep(0.0500000007450580596923828125, 0.75, _603.y + ((_1141.z * 0.1500000059604644775390625) * _603.y));
                _287[_407] = (mix(vec3(1.0), vec3(0.4699999988079071044921875, 0.439999997615814208984375, 0.4199999868869781494140625), vec3(_1283)) * (_1013 + ((_1269.z * 0.0500000007450580596923828125) + (_1141.z * mix(0.014999999664723873138427734375, 0.0500000007450580596923828125, _1017))))) * mix(1.0, 0.87999999523162841796875, _603.z);
                _286[_407] += (vec3(_1272.x, 0.0, _1272.y) * (1.0 - (0.800000011920928955078125 * _603.z)));
                _1300 = mix(mix(paintLayers[3].w, 0.62000000476837158203125, _1283), 0.119999997317790985107421875, _603.z);
            }
            else
            {
                _1300 = _402;
            }
            _403 = _1300;
            _406 = max(_405, _285[_407].w + (_284[_407] * 1.60000002384185791015625));
        }
        else
        {
            _403 = _402;
            _406 = _405;
        }
    }
    vec2 _1308;
    vec3 _1311;
    vec3 _1313;
    float _1315;
    _1308 = vec2(0.0);
    _1311 = vec3(0.0);
    _1313 = vec3(0.0);
    _1315 = 0.0;
    vec2 _1309;
    vec3 _1312;
    vec3 _1314;
    float _1316;
    for (int _1317 = 0; _1317 < 5; _1308 = _1309, _1311 = _1312, _1313 = _1314, _1315 = _1316, _1317++)
    {
        float _1336;
        if (_284[_1317] > 0.0040000001899898052215576171875)
        {
            _1336 = max(((_285[_1317].w + (_284[_1317] * 1.60000002384185791015625)) - _405) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _1336 = 0.0;
        }
        _1312 = _1311 + ((paintLayers[_1317].xyz * _287[_1317]) * ((_285[_1317].z * 2.0) * _1336));
        _1314 = _1313 + (_286[_1317] * _1336);
        float _1357;
        if (_1317 == 3)
        {
            _1357 = _402;
        }
        else
        {
            _1357 = paintLayers[_1317].w;
        }
        _1309 = _1308 + (vec2(_1357, _285[_1317].w) * _1336);
        _1316 = _1315 + _1336;
    }
    float _1362 = max(_1315, 9.9999997473787516355514526367188e-05);
    float _1365 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _1366 = vec3(_1362);
    float _1368 = 1.0 - _1365;
    vec3 _1371 = normalize(_294 - ((_1313 / _1366) * _1368));
    float _1380 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _1308.y / _1362)), 1.0, _1365);
    float _1389;
    if (_284[0] > 0.0040000001899898052215576171875)
    {
        _1389 = 0.5 + _285[0].z;
    }
    else
    {
        _1389 = 1.0;
    }
    vec3 _1391;
    _1391 = vec3(0.0);
    for (int _1394 = 0; _1394 < 5; )
    {
        _1391 += (max((pow(max(paintLayers[_1394].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _284[_1394]);
        _1394++;
        continue;
    }
    vec3 _1419 = clamp((pass_TEXCOORD2.xyz - (_1391 * _1368)) / vec3(max(_1365, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _1427 = mix(_1311 / _1366, (_1419 * ((_1419 * ((_1419 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _1389, vec3(_1365));
    vec3 _1433 = normalize(viewPos - pass_TEXCOORD0);
    float _1446;
    if ((surfaceMaps & 1) != 0)
    {
        _1446 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _1446 = surfaceNumbers.x;
    }
    float _1447 = clamp(mix(_1308.x / _1362, 1.0, _1365), 0.07999999821186065673828125, 1.0);
    vec3 _1448 = dFdx(_1371);
    vec3 _1449 = dFdy(_1371);
    float _1454 = _1447 * _1447;
    float _1460 = sqrt(sqrt(clamp((_1454 * _1454) + min(0.25 * (dot(_1448, _1448) + dot(_1449, _1449)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1462 = _1427 * (1.0 - _1446);
    vec3 _1470 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1427, vec3(_1446)) * _1368;
    vec3 _1475 = normalize(sunDirection);
    float _1476 = _1460 * _1460;
    float _1477 = max(_1476, 0.02999999932944774627685546875);
    vec3 _1478 = _1371 * _1371;
    float _1484 = _1478.x;
    float _1491 = _1478.y;
    float _1499 = _1478.z;
    vec3 _1502 = (((ambientCube[int(_1371.x < 0.0)] * _1484) + (ambientCube[(_1371.y < 0.0) ? 3 : 2] * _1491)) + (ambientCube[(_1371.z < 0.0) ? 5 : 4] * _1499)).xyz;
    float _1547;
    vec3 _1548;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1511 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1516 = _294 * _294;
        vec3 _1541 = ((_1511 * _1511) * bakedRange) * clamp(_1502 / max((((ambientCube[int(_314 < 0.0)] * _1516.x) + (ambientCube[(_340 < 0.0) ? 3 : 2] * _1516.y)) + (ambientCube[(_316 < 0.0) ? 5 : 4] * _1516.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1547 = clamp(dot(_1541, vec3(0.333000004291534423828125)) / max(dot(_1502, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1548 = _1541;
    }
    else
    {
        _1547 = 1.0;
        _1548 = _1502;
    }
    vec3 _1557 = -_1371;
    vec3 _1578 = (((ambientCube[int(_1557.x < 0.0)] * _1484) + (ambientCube[(_1557.y < 0.0) ? 3 : 2] * _1491)) + (ambientCube[(_1557.z < 0.0) ? 5 : 4] * _1499)).xyz;
    vec3 _1585 = reflect(-_1433, _1371);
    vec4 _1587 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1460) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1588 = _1587.x;
    vec2 _1598 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1588 * _1588, exp2((-9.27999973297119140625) * max(dot(_1371, _1433), 0.001000000047497451305389404296875))) * _1588) + _1587.y)) + _1587.zw;
    vec3 _1657;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1616 = _1585 * _1585;
            _1657 = (((ambientCube[int(_1585.x < 0.0)] * _1616.x) + (ambientCube[(_1585.y < 0.0) ? 3 : 2] * _1616.y)) + (ambientCube[(_1585.z < 0.0) ? 5 : 4] * _1616.z)).xyz;
            break;
        }
        float _1645 = _1585.y;
        _1657 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1645, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1476, 0.0199999995529651641845703125 + _1476, _1645)));
        break;
    } while(false);
    vec3 _1661 = ((((_1548 * (1.0 + (surfaceMoreSky + (_1365 * paintLook.z)))) + (_1578 * (_1365 * paintLook.w))) * _1462) + ((_1657 * _1547) * ((_1470 * _1598.x) + vec3(_1598.y * clamp(50.0 * _1470.y, 0.0, 1.0))))) * _1380;
    vec3 _1671;
    if (surfaceGlow.w > 0.0)
    {
        _1671 = _1661 + (((_1578 * surfaceGlow.w) * _1462) * _1380);
    }
    else
    {
        _1671 = _1661;
    }
    vec3 _2013;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1920;
        do
        {
            vec3 _1686 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1687 = dFdx(_1686);
            vec3 _1688 = dFdy(_1686);
            if (shadowsEnabled == 0)
            {
                _1920 = 0.0;
                break;
            }
            float _1694 = dot(_294, _1475);
            if (_1694 <= 0.0)
            {
                _1920 = 1.0;
                break;
            }
            float _1698 = _1686.z;
            if (_1698 > 1.0)
            {
                _1920 = 0.0;
                break;
            }
            float _1705 = 1.0 - (32.0 * shadowTexel);
            vec2 _1709 = _1686.xy - vec2(0.5);
            vec2 _1714 = abs((_1709 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1718 = max(_1714.x, _1714.y) * 2.0;
            bool _1725;
            if (_1718 >= _1705)
            {
                _1725 = shadowCount > 1;
            }
            else
            {
                _1725 = false;
            }
            int _1726 = int(_1725);
            bool _1727 = false;
            bool _1728 = true;
            float _1744;
            if (!_1725)
            {
                _1744 = _1718;
            }
            else
            {
                vec2 _1739 = abs((_1709 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1744 = max(_1739.x, _1739.y) * 2.0;
            }
            if (_1744 >= _1705)
            {
                _1920 = 0.0;
                break;
            }
            float _1752 = sqrt(1.0 - min(_1694 * _1694, 1.0)) / _1694;
            float _1753 = _1687.x;
            float _1754 = _1688.y;
            float _1756 = _1687.y;
            float _1757 = _1688.x;
            float _1760 = _1687.z;
            float _1762 = _1688.z;
            vec3 _1795 = vec3(_1687.xy * shadowAreas[_1726].x, _1760);
            vec3 _1800 = vec3(_1688.xy * shadowAreas[_1726].x, _1762);
            int _1803 = 0;
            int _1804 = 0;
            float _1810 = shadowTexel * 0.75;
            float _1811 = _1698 - ((shadowTexelDepth / shadowAreas[_1726].x) * (1.0 + (2.5 * min(max(_1752, min(((length(vec2((_1760 * _1754) - (_1756 * _1762), (_1753 * _1762) - (_1760 * _1757))) / max(abs((_1753 * _1754) - (_1756 * _1757)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_1752 * 1.5) + 1.0)), 5.0))));
            vec2 _1817 = abs(_1795.xy) + abs(_1800.xy);
            float _1821 = max(max(_1817.x, _1817.y), 1.0000000116860974230803549289703e-07);
            float _1824 = min(1.0, (10.0 * shadowTexel) / _1821);
            float _1825 = 0.560000002384185791015625 * _1824;
            vec3 _1826 = _1795 * _1825;
            float _1827 = 0.189999997615814208984375 * _1824;
            vec3 _1828 = _1795 * _1827;
            vec3 _1829 = _1800 * _1825;
            vec3 _1830 = _1800 * _1827;
            float _1832 = shadowTexel * (-0.75);
            vec3 _1834 = (_1828 + _1829) + vec3(_1832, _1832, 0.0);
            vec2 _1838 = vec2(float(_1726 - 2 * (_1726 / 2)), 0.0) + vec3(((_1709 * shadowAreas[_1726].x) + vec2(0.5)) + shadowAreas[_1726].yz, _1811).xy;
            vec3 _1851 = (_1826 - _1830) + vec3(_1810, _1832, 0.0);
            vec3 _1865 = (_1830 - _1826) + vec3(_1832, _1810, 0.0);
            vec3 _1879 = (vec3(_1810, _1810, 0.0) - _1828) - _1829;
            float _1892 = 2.5 * shadowTexel;
            float _1903 = clamp(((((((textureLod(shadowMap, vec3((_1838 + _1834.xy) * shadowSpace, _1811 + min(_1834.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1838 + _1851.xy) * shadowSpace, _1811 + min(_1851.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1838 + _1865.xy) * shadowSpace, _1811 + min(_1865.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1838 + _1879.xy) * shadowSpace, _1811 + min(_1879.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1892 / clamp(1.5 * _1821, shadowTexel * 0.3125, _1892), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1904 = 2;
            int _1905 = 1;
            float _1919;
            if ((_1725 ? 2 : 1) < shadowCount)
            {
                _1919 = 1.0 - _1903;
            }
            else
            {
                _1919 = (1.0 - _1903) * clamp((_1705 - _1744) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1920 = _1919;
            break;
        } while(false);
        float _1925 = max(min(0.20000000298023223876953125, _1475.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _1933 = dot(_1371, _1475);
        vec3 _1936 = normalize(_1475 + _1433);
        vec3 _1937 = cross(_1371, _1936);
        float _1939 = clamp(dot(_1475, _1936), 0.0, 1.0);
        float _1942 = clamp(dot(_1371, _1936), 0.0, 1.0) * _1477;
        float _1946 = _1477 / (dot(_1937, _1937) + (_1942 * _1942));
        float _2009;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2009 = 1.0;
                break;
            }
            vec2 _1986 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1988 = abs(_1986 - vec2(0.5));
            _2009 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1986, 0.0).x, clamp((0.5 - max(_1988.x, _1988.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2013 = _1671 + ((((sunColor * clamp(_1933, 0.0, 1.0)) * (_1462 + (_1470 * min((_1946 * _1946) / (max(_1939 * _1939, 0.100000001490116119384765625) * ((_1477 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1462) * (surfaceGlow.w * clamp(-_1933, 0.0, 1.0)))) * (((1.0 - _1920) * (smoothstep(0.0, _1925, dot(_294, _1475)) * smoothstep(0.0, _1925 * 0.5, dot(normalize(_304), _1475)))) * _2009));
    }
    else
    {
        _2013 = _1671;
    }
    vec3 _2015;
    _2015 = _2013;
    vec3 _2016;
    int _2018 = 0;
    for (;;)
    {
        bool _2028;
        if (_2018 < 32)
        {
            _2028 = _2018 < lightCount;
        }
        else
        {
            _2028 = false;
        }
        if (_2028)
        {
            vec3 _2033 = lightPlace[_2018].xyz - pass_TEXCOORD0;
            float _2034 = dot(_2033, _2033);
            float _2037 = lightPlace[_2018].w * lightPlace[_2018].w;
            if (_2034 < _2037)
            {
                int _2049 = int(lightColor[_2018].w) & 3;
                vec3 _2062;
                if (_2049 >= 2)
                {
                    _2062 = _2033 + (lightSide[_2018].xyz * clamp((-dot(_2033, lightSide[_2018].xyz)) / max(dot(lightSide[_2018].xyz, lightSide[_2018].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2062 = _2033;
                }
                float _2063 = dot(_2062, _2062);
                vec3 _2066 = _2062 * inversesqrt(max(_2063, 9.9999999747524270787835121154785e-07));
                float _2067 = _2034 / _2037;
                float _2070 = clamp(1.0 - (_2067 * _2067), 0.0, 1.0);
                float _2076 = (_2070 * _2070) / max(_2063, max(lightAim[_2018].w * lightAim[_2018].w, 0.00999999977648258209228515625));
                float _2100;
                if (_2049 == 1)
                {
                    float _2088 = clamp((dot(-_2066, lightAim[_2018].xyz) - lightSide[_2018].x) * lightSide[_2018].y, 0.0, 1.0);
                    _2100 = _2076 * (_2088 * _2088);
                }
                else
                {
                    float _2099;
                    if (_2049 == 2)
                    {
                        _2099 = _2076 * clamp(-dot(_2066, lightAim[_2018].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2099 = _2076;
                    }
                    _2100 = _2099;
                }
                bvec3 _2109 = bvec3((int(lightColor[_2018].w) & 64) != 0);
                vec3 _2114 = normalize(_2066 + _1433);
                vec3 _2115 = cross(_1371, _2114);
                float _2117 = clamp(dot(_2066, _2114), 0.0, 1.0);
                float _2120 = clamp(dot(_1371, _2114), 0.0, 1.0) * _1477;
                float _2124 = _1477 / (dot(_2115, _2115) + (_2120 * _2120));
                _2016 = _2015 + ((min(lightColor[_2018].xyz * _2100, vec3(1000.0)) * clamp(dot(_1371, _2066), 0.0, 1.0)) * (vec3(_2109.x ? vec3(0.0).x : _1462.x, _2109.y ? vec3(0.0).y : _1462.y, _2109.z ? vec3(0.0).z : _1462.z) + (_1470 * min((_2124 * _2124) / (max(_2117 * _2117, 0.100000001490116119384765625) * ((_1477 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _2016 = _2015;
            }
            _2015 = _2016;
            _2018++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2156;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2149 = texture(texture5, pass_TEXCOORD1).xyz;
        _2156 = surfaceGlow.xyz * (_2149 * ((_2149 * ((_2149 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2156 = surfaceGlow.xyz;
    }
    vec3 _2160 = (_2015 + _2156) * exposure;
    vec3 _2233;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2233 = _2160;
            break;
        }
        vec3 _2168 = pass_TEXCOORD0 - viewPos;
        float _2170 = max(length(_2168), 0.001000000047497451305389404296875);
        float _2172 = dot(_2168, sunDirection) / _2170;
        float _2175 = airAhead * airAhead;
        float _2181 = inversesqrt(max((1.0 + _2175) - ((2.0 * airAhead) * _2172), 9.9999997473787516355514526367188e-05));
        float _2210 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2213 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2214 = _2213 - _2210;
        float _2228;
        if (abs(_2214) > 0.001000000047497451305389404296875)
        {
            _2228 = (exp(-_2210) - exp(-_2213)) / _2214;
        }
        else
        {
            _2228 = exp(-_2210);
        }
        _2233 = mix(((airEven * (1.0 + (_2172 * _2172))) + (airForward * ((((1.0 - _2175) * _2181) * _2181) * _2181))) + airAround, _2160, exp((-airHides) * (_2170 * _2228)));
        break;
    } while(false);
    vec3 _2271;
    if (isUnbounded != 0)
    {
        _2271 = _2233;
    }
    else
    {
        vec3 _2270;
        do
        {
            float _2246 = max(_2233.x, max(_2233.y, _2233.z));
            if (_2246 < 0.7599999904632568359375)
            {
                _2270 = _2233;
                break;
            }
            float _2252 = 1.0 - (0.0576000027358531951904296875 / (_2246 + (-0.519999980926513671875)));
            _2270 = mix(mix(vec3(_2252), (_2233 * _2252) / vec3(_2246), vec3(1.0 / ((0.1500000059604644775390625 * (_2246 - _2252)) + 1.0))), mix(_2233, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2233, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2233)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2271 = _2270;
    }
    bool _2276;
    vec3 _2294;
    do
    {
        _2276 = mistAhead.w <= 0.0;
        if (_2276)
        {
            _2294 = viewPos;
            break;
        }
        vec3 _2281 = pass_TEXCOORD0 - mistEye;
        _2294 = mistEye + (_2281 * min(1.0 / max(dot(_2281, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2366;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2366 = _2271;
            break;
        }
        vec3 _2302 = pass_TEXCOORD0 - _2294;
        float _2307 = sqrt(dot(_2302, _2302) * dot(sunDirection.xz, sunDirection.xz));
        float _2316;
        if (_2307 > 9.9999997473787516355514526367188e-05)
        {
            _2316 = clamp(dot(_2302.xz, sunDirection.xz) / _2307, 0.0, 1.0);
        }
        else
        {
            _2316 = 0.0;
        }
        float _2343 = max((_2294.y - fogFloor) * fogThinning, -4.0);
        float _2346 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2347 = _2346 - _2343;
        float _2361;
        if (abs(_2347) > 0.001000000047497451305389404296875)
        {
            _2361 = (exp(-_2343) - exp(-_2346)) / _2347;
        }
        else
        {
            _2361 = exp(-_2343);
        }
        _2366 = mix(mix(fogColor, fogSunColor, vec3(_2316)) + (fogGlow * pow(clamp(dot(normalize(_2302), sunDirection), 0.0, 1.0), 12.0)), _2271, vec3(exp(((-fogThickness) * length(_2302)) * _2361)));
        break;
    } while(false);
    vec3 _2500;
    do
    {
        if (_2276)
        {
            _2500 = _2366;
            break;
        }
        vec3 _2373 = pass_TEXCOORD0 - mistEye;
        float _2377 = dot(_2373, mistAhead.xyz);
        vec2 _2391 = vec2(0.5) + ((vec2(dot(_2373, mistAcross.xyz), dot(_2373, mistUpward.xyz)) * 0.5) / vec2(max(_2377, 9.9999997473787516355514526367188e-05)));
        float _2399 = sqrt(clamp(_2377 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2402 = floor(_2399 + (-0.5));
        float _2403 = (_2399 - 1.0) - _2402;
        float _2404 = _2402 - 1.0;
        vec4 _2429;
        do
        {
            if (_2404 < 0.0)
            {
                _2429 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2419 = mistTile.xy * 0.5;
            _2429 = textureLod(mistMap, (vec2(_2404 - mistTile.z * trunc(_2404 / mistTile.z), floor(_2404 / mistTile.z)) + clamp(_2391, _2419, vec2(1.0) - _2419)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2430 = 0.5 - _2403;
        float _2436 = min(_2402 + 1.0, mistUpward.w - 1.0);
        vec4 _2461;
        do
        {
            if (_2436 < 0.0)
            {
                _2461 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2451 = mistTile.xy * 0.5;
            _2461 = textureLod(mistMap, (vec2(_2436 - mistTile.z * trunc(_2436 / mistTile.z), floor(_2436 / mistTile.z)) + clamp(_2391, _2451, vec2(1.0) - _2451)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2462 = 0.5 + _2403;
        vec4 _2490;
        do
        {
            if (_2402 < 0.0)
            {
                _2490 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2480 = mistTile.xy * 0.5;
            _2490 = textureLod(mistMap, (vec2(_2402 - mistTile.z * trunc(_2402 / mistTile.z), floor(_2402 / mistTile.z)) + clamp(_2391, _2480, vec2(1.0) - _2480)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2495 = ((_2429 * ((0.5 * _2430) * _2430)) + (_2490 * (0.75 - (_2403 * _2403)))) + (_2461 * ((0.5 * _2462) * _2462));
        _2500 = (_2366 * _2495.w) + _2495.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2500, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
