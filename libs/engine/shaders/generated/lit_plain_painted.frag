// Made from lit_plain_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 39444bd8fc1998d7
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
uniform sampler2D texture2;
uniform sampler2D texture3;
uniform sampler2D texture4;
uniform sampler2D texture5;
uniform sampler2D bakedMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;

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
    float _1374 = mix(_1308.x / _1362, 1.0, _1365);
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
    vec3 _1494;
    float _1495;
    if (surfaceWetness > 0.0)
    {
        vec3 _1452 = pass_TEXCOORD0 * 9.0;
        float _1453 = _1452.x;
        float _1454 = _1452.z;
        float _1462 = _1452.y;
        float _1487 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_1453 + (2.099999904632568359375 * sin(_1454 * 0.699999988079071044921875))) + sin((_1454 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_1453 * 0.800000011920928955078125) + _1462)))) + (0.5 * sin(((_1453 + _1454) * 2.900000095367431640625) + (_1462 * 2.0)))) * 0.01200000010430812835693359375)));
        _1494 = _1427 * mix(1.0, 0.5, _1487 * (1.0 - _1446));
        _1495 = mix(_1374, min(_1374, 0.180000007152557373046875), _1487);
    }
    else
    {
        _1494 = _1427;
        _1495 = _1374;
    }
    float _1496 = clamp(_1495, 0.07999999821186065673828125, 1.0);
    vec3 _1497 = dFdx(_1371);
    vec3 _1498 = dFdy(_1371);
    float _1503 = _1496 * _1496;
    float _1509 = sqrt(sqrt(clamp((_1503 * _1503) + min(0.25 * (dot(_1497, _1497) + dot(_1498, _1498)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1511 = _1494 * (1.0 - _1446);
    vec3 _1519 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1494, vec3(_1446)) * _1368;
    vec3 _1524 = normalize(sunDirection);
    float _1525 = _1509 * _1509;
    float _1526 = max(_1525, 0.02999999932944774627685546875);
    vec3 _1527 = _1371 * _1371;
    float _1533 = _1527.x;
    float _1540 = _1527.y;
    float _1548 = _1527.z;
    vec3 _1551 = (((ambientCube[int(_1371.x < 0.0)] * _1533) + (ambientCube[(_1371.y < 0.0) ? 3 : 2] * _1540)) + (ambientCube[(_1371.z < 0.0) ? 5 : 4] * _1548)).xyz;
    float _1596;
    vec3 _1597;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1560 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1565 = _294 * _294;
        vec3 _1590 = ((_1560 * _1560) * bakedRange) * clamp(_1551 / max((((ambientCube[int(_314 < 0.0)] * _1565.x) + (ambientCube[(_340 < 0.0) ? 3 : 2] * _1565.y)) + (ambientCube[(_316 < 0.0) ? 5 : 4] * _1565.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1596 = clamp(dot(_1590, vec3(0.333000004291534423828125)) / max(dot(_1551, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1597 = _1590;
    }
    else
    {
        _1596 = 1.0;
        _1597 = _1551;
    }
    vec3 _1606 = -_1371;
    vec3 _1627 = (((ambientCube[int(_1606.x < 0.0)] * _1533) + (ambientCube[(_1606.y < 0.0) ? 3 : 2] * _1540)) + (ambientCube[(_1606.z < 0.0) ? 5 : 4] * _1548)).xyz;
    vec3 _1634 = reflect(-_1433, _1371);
    vec4 _1636 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1509) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1637 = _1636.x;
    vec2 _1647 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1637 * _1637, exp2((-9.27999973297119140625) * max(dot(_1371, _1433), 0.001000000047497451305389404296875))) * _1637) + _1636.y)) + _1636.zw;
    vec3 _1706;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1665 = _1634 * _1634;
            _1706 = (((ambientCube[int(_1634.x < 0.0)] * _1665.x) + (ambientCube[(_1634.y < 0.0) ? 3 : 2] * _1665.y)) + (ambientCube[(_1634.z < 0.0) ? 5 : 4] * _1665.z)).xyz;
            break;
        }
        float _1694 = _1634.y;
        _1706 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1694, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1525, 0.0199999995529651641845703125 + _1525, _1694)));
        break;
    } while(false);
    vec3 _1710 = ((((_1597 * (1.0 + (surfaceMoreSky + (_1365 * paintLook.z)))) + (_1627 * (_1365 * paintLook.w))) * _1511) + ((_1706 * _1596) * ((_1519 * _1647.x) + vec3(_1647.y * clamp(50.0 * _1519.y, 0.0, 1.0))))) * _1380;
    vec3 _1720;
    if (surfaceGlow.w > 0.0)
    {
        _1720 = _1710 + (((_1627 * surfaceGlow.w) * _1511) * _1380);
    }
    else
    {
        _1720 = _1710;
    }
    vec3 _2062;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1969;
        do
        {
            vec3 _1735 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1736 = dFdx(_1735);
            vec3 _1737 = dFdy(_1735);
            if (shadowsEnabled == 0)
            {
                _1969 = 0.0;
                break;
            }
            float _1743 = dot(_294, _1524);
            if (_1743 <= 0.0)
            {
                _1969 = 1.0;
                break;
            }
            float _1747 = _1735.z;
            if (_1747 > 1.0)
            {
                _1969 = 0.0;
                break;
            }
            float _1754 = 1.0 - (32.0 * shadowTexel);
            vec2 _1758 = _1735.xy - vec2(0.5);
            vec2 _1763 = abs((_1758 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1767 = max(_1763.x, _1763.y) * 2.0;
            bool _1774;
            if (_1767 >= _1754)
            {
                _1774 = shadowCount > 1;
            }
            else
            {
                _1774 = false;
            }
            int _1775 = int(_1774);
            bool _1776 = false;
            bool _1777 = true;
            float _1793;
            if (!_1774)
            {
                _1793 = _1767;
            }
            else
            {
                vec2 _1788 = abs((_1758 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1793 = max(_1788.x, _1788.y) * 2.0;
            }
            if (_1793 >= _1754)
            {
                _1969 = 0.0;
                break;
            }
            float _1801 = sqrt(1.0 - min(_1743 * _1743, 1.0)) / _1743;
            float _1802 = _1736.x;
            float _1803 = _1737.y;
            float _1805 = _1736.y;
            float _1806 = _1737.x;
            float _1809 = _1736.z;
            float _1811 = _1737.z;
            vec3 _1844 = vec3(_1736.xy * shadowAreas[_1775].x, _1809);
            vec3 _1849 = vec3(_1737.xy * shadowAreas[_1775].x, _1811);
            int _1852 = 0;
            int _1853 = 0;
            float _1859 = shadowTexel * 0.75;
            float _1860 = _1747 - ((shadowTexelDepth / shadowAreas[_1775].x) * (1.0 + (2.5 * min(max(_1801, min(((length(vec2((_1809 * _1803) - (_1805 * _1811), (_1802 * _1811) - (_1809 * _1806))) / max(abs((_1802 * _1803) - (_1805 * _1806)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_1801 * 1.5) + 1.0)), 5.0))));
            vec2 _1866 = abs(_1844.xy) + abs(_1849.xy);
            float _1870 = max(max(_1866.x, _1866.y), 1.0000000116860974230803549289703e-07);
            float _1873 = min(1.0, (10.0 * shadowTexel) / _1870);
            float _1874 = 0.560000002384185791015625 * _1873;
            vec3 _1875 = _1844 * _1874;
            float _1876 = 0.189999997615814208984375 * _1873;
            vec3 _1877 = _1844 * _1876;
            vec3 _1878 = _1849 * _1874;
            vec3 _1879 = _1849 * _1876;
            float _1881 = shadowTexel * (-0.75);
            vec3 _1883 = (_1877 + _1878) + vec3(_1881, _1881, 0.0);
            vec2 _1887 = vec2(float(_1775 - 2 * (_1775 / 2)), 0.0) + vec3(((_1758 * shadowAreas[_1775].x) + vec2(0.5)) + shadowAreas[_1775].yz, _1860).xy;
            vec3 _1900 = (_1875 - _1879) + vec3(_1859, _1881, 0.0);
            vec3 _1914 = (_1879 - _1875) + vec3(_1881, _1859, 0.0);
            vec3 _1928 = (vec3(_1859, _1859, 0.0) - _1877) - _1878;
            float _1941 = 2.5 * shadowTexel;
            float _1952 = clamp(((((((textureLod(shadowMap, vec3((_1887 + _1883.xy) * shadowSpace, _1860 + min(_1883.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1887 + _1900.xy) * shadowSpace, _1860 + min(_1900.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1887 + _1914.xy) * shadowSpace, _1860 + min(_1914.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1887 + _1928.xy) * shadowSpace, _1860 + min(_1928.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1941 / clamp(1.5 * _1870, shadowTexel * 0.3125, _1941), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1953 = 2;
            int _1954 = 1;
            float _1968;
            if ((_1774 ? 2 : 1) < shadowCount)
            {
                _1968 = 1.0 - _1952;
            }
            else
            {
                _1968 = (1.0 - _1952) * clamp((_1754 - _1793) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1969 = _1968;
            break;
        } while(false);
        float _1974 = max(min(0.20000000298023223876953125, _1524.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _1982 = dot(_1371, _1524);
        vec3 _1985 = normalize(_1524 + _1433);
        vec3 _1986 = cross(_1371, _1985);
        float _1988 = clamp(dot(_1524, _1985), 0.0, 1.0);
        float _1991 = clamp(dot(_1371, _1985), 0.0, 1.0) * _1526;
        float _1995 = _1526 / (dot(_1986, _1986) + (_1991 * _1991));
        float _2058;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2058 = 1.0;
                break;
            }
            vec2 _2035 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2037 = abs(_2035 - vec2(0.5));
            _2058 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2035, 0.0).x, clamp((0.5 - max(_2037.x, _2037.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2062 = _1720 + ((((sunColor * clamp(_1982, 0.0, 1.0)) * (_1511 + (_1519 * min((_1995 * _1995) / (max(_1988 * _1988, 0.100000001490116119384765625) * ((_1526 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1511) * (surfaceGlow.w * clamp(-_1982, 0.0, 1.0)))) * (((1.0 - _1969) * (smoothstep(0.0, _1974, dot(_294, _1524)) * smoothstep(0.0, _1974 * 0.5, dot(normalize(_304), _1524)))) * _2058));
    }
    else
    {
        _2062 = _1720;
    }
    vec3 _2064;
    _2064 = _2062;
    vec3 _2065;
    int _2067 = 0;
    for (;;)
    {
        bool _2077;
        if (_2067 < 32)
        {
            _2077 = _2067 < lightCount;
        }
        else
        {
            _2077 = false;
        }
        if (_2077)
        {
            vec3 _2082 = lightPlace[_2067].xyz - pass_TEXCOORD0;
            float _2083 = dot(_2082, _2082);
            float _2086 = lightPlace[_2067].w * lightPlace[_2067].w;
            if (_2083 < _2086)
            {
                int _2098 = int(lightColor[_2067].w) & 3;
                vec3 _2111;
                if (_2098 >= 2)
                {
                    _2111 = _2082 + (lightSide[_2067].xyz * clamp((-dot(_2082, lightSide[_2067].xyz)) / max(dot(lightSide[_2067].xyz, lightSide[_2067].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2111 = _2082;
                }
                float _2112 = dot(_2111, _2111);
                vec3 _2115 = _2111 * inversesqrt(max(_2112, 9.9999999747524270787835121154785e-07));
                float _2116 = _2083 / _2086;
                float _2119 = clamp(1.0 - (_2116 * _2116), 0.0, 1.0);
                float _2125 = (_2119 * _2119) / max(_2112, max(lightAim[_2067].w * lightAim[_2067].w, 0.00999999977648258209228515625));
                float _2149;
                if (_2098 == 1)
                {
                    float _2137 = clamp((dot(-_2115, lightAim[_2067].xyz) - lightSide[_2067].x) * lightSide[_2067].y, 0.0, 1.0);
                    _2149 = _2125 * (_2137 * _2137);
                }
                else
                {
                    float _2148;
                    if (_2098 == 2)
                    {
                        _2148 = _2125 * clamp(-dot(_2115, lightAim[_2067].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2148 = _2125;
                    }
                    _2149 = _2148;
                }
                bvec3 _2158 = bvec3((int(lightColor[_2067].w) & 64) != 0);
                vec3 _2163 = normalize(_2115 + _1433);
                vec3 _2164 = cross(_1371, _2163);
                float _2166 = clamp(dot(_2115, _2163), 0.0, 1.0);
                float _2169 = clamp(dot(_1371, _2163), 0.0, 1.0) * _1526;
                float _2173 = _1526 / (dot(_2164, _2164) + (_2169 * _2169));
                _2065 = _2064 + ((min(lightColor[_2067].xyz * _2149, vec3(1000.0)) * clamp(dot(_1371, _2115), 0.0, 1.0)) * (vec3(_2158.x ? vec3(0.0).x : _1511.x, _2158.y ? vec3(0.0).y : _1511.y, _2158.z ? vec3(0.0).z : _1511.z) + (_1519 * min((_2173 * _2173) / (max(_2166 * _2166, 0.100000001490116119384765625) * ((_1526 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _2065 = _2064;
            }
            _2064 = _2065;
            _2067++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2205;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2198 = texture(texture5, pass_TEXCOORD1).xyz;
        _2205 = surfaceGlow.xyz * (_2198 * ((_2198 * ((_2198 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2205 = surfaceGlow.xyz;
    }
    vec3 _2209 = (_2064 + _2205) * exposure;
    vec3 _2282;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2282 = _2209;
            break;
        }
        vec3 _2217 = pass_TEXCOORD0 - viewPos;
        float _2219 = max(length(_2217), 0.001000000047497451305389404296875);
        float _2221 = dot(_2217, sunDirection) / _2219;
        float _2224 = airAhead * airAhead;
        float _2230 = inversesqrt(max((1.0 + _2224) - ((2.0 * airAhead) * _2221), 9.9999997473787516355514526367188e-05));
        float _2259 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2262 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2263 = _2262 - _2259;
        float _2277;
        if (abs(_2263) > 0.001000000047497451305389404296875)
        {
            _2277 = (exp(-_2259) - exp(-_2262)) / _2263;
        }
        else
        {
            _2277 = exp(-_2259);
        }
        _2282 = mix(((airEven * (1.0 + (_2221 * _2221))) + (airForward * ((((1.0 - _2224) * _2230) * _2230) * _2230))) + airAround, _2209, exp((-airHides) * (_2219 * _2277)));
        break;
    } while(false);
    vec3 _2320;
    if (isUnbounded != 0)
    {
        _2320 = _2282;
    }
    else
    {
        vec3 _2319;
        do
        {
            float _2295 = max(_2282.x, max(_2282.y, _2282.z));
            if (_2295 < 0.7599999904632568359375)
            {
                _2319 = _2282;
                break;
            }
            float _2301 = 1.0 - (0.0576000027358531951904296875 / (_2295 + (-0.519999980926513671875)));
            _2319 = mix(mix(vec3(_2301), (_2282 * _2301) / vec3(_2295), vec3(1.0 / ((0.1500000059604644775390625 * (_2295 - _2301)) + 1.0))), mix(_2282, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2282, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2282)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2320 = _2319;
    }
    vec3 _2392;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2392 = _2320;
            break;
        }
        vec3 _2328 = pass_TEXCOORD0 - viewPos;
        float _2333 = sqrt(dot(_2328, _2328) * dot(sunDirection.xz, sunDirection.xz));
        float _2342;
        if (_2333 > 9.9999997473787516355514526367188e-05)
        {
            _2342 = clamp(dot(_2328.xz, sunDirection.xz) / _2333, 0.0, 1.0);
        }
        else
        {
            _2342 = 0.0;
        }
        float _2369 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2372 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2373 = _2372 - _2369;
        float _2387;
        if (abs(_2373) > 0.001000000047497451305389404296875)
        {
            _2387 = (exp(-_2369) - exp(-_2372)) / _2373;
        }
        else
        {
            _2387 = exp(-_2369);
        }
        _2392 = mix(mix(fogColor, fogSunColor, vec3(_2342)) + (fogGlow * pow(clamp(dot(normalize(_2328), sunDirection), 0.0, 1.0), 12.0)), _2320, vec3(exp(((-fogThickness) * length(_2328)) * _2387)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2392, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
