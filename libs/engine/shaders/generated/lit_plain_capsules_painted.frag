// Made from lit_plain_capsules_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 26dd305b24e6817a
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

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _297 = normalize(pass_TEXCOORD3);
    vec3 _298 = dFdx(pass_TEXCOORD0);
    vec3 _299 = dFdy(pass_TEXCOORD0);
    vec3 _300 = cross(_298, _299);
    vec3 _307;
    if (dot(_300, _297) < 0.0)
    {
        _307 = -_300;
    }
    else
    {
        _307 = _300;
    }
    vec2 _312 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _313 = _298.xz;
    vec2 _314 = _313 * paintLook.x;
    vec2 _315 = _299.xz;
    vec2 _316 = _315 * paintLook.x;
    float _317 = _297.x;
    float _319 = _297.z;
    bool _321 = abs(_317) > abs(_319);
    vec2 _327;
    if (_321)
    {
        _327 = pass_TEXCOORD0.zy;
    }
    else
    {
        _327 = pass_TEXCOORD0.xy;
    }
    vec2 _328 = _327 * paintLook.x;
    vec2 _334;
    if (_321)
    {
        _334 = _298.zy;
    }
    else
    {
        _334 = _298.xy;
    }
    vec2 _335 = _334 * paintLook.x;
    vec2 _341;
    if (_321)
    {
        _341 = _299.zy;
    }
    else
    {
        _341 = _299.xy;
    }
    vec2 _342 = _341 * paintLook.x;
    float _343 = _297.y;
    float _344 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _343);
    float _345 = 1.0 - _344;
    float _346 = _312.x;
    float _348 = _312.y;
    vec2 _355 = vec2((_346 * 0.800000011920928955078125) - (_348 * 0.60000002384185791015625), (_346 * 0.60000002384185791015625) + (_348 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _356 = _314.x;
    float _358 = _314.y;
    vec2 _365 = vec2((_356 * 0.800000011920928955078125) - (_358 * 0.60000002384185791015625), (_356 * 0.60000002384185791015625) + (_358 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _366 = _316.x;
    float _368 = _316.y;
    vec2 _375 = vec2((_366 * 0.800000011920928955078125) - (_368 * 0.60000002384185791015625), (_366 * 0.60000002384185791015625) + (_368 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _287[5];
    _287[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _287[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _287[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _287[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _287[0] = clamp((((1.0 - _287[1]) - _287[2]) - _287[3]) - _287[4], 0.0, 1.0);
    float _405;
    float _408;
    _405 = paintLayers[3].w;
    _408 = 0.0;
    vec4 _288[5];
    vec3 _289[5];
    vec3 _290[5];
    float _406;
    float _409;
    for (int _410 = 0; _410 < 5; _405 = _406, _408 = _409, _410++)
    {
        _288[_410] = vec4(0.0);
        _289[_410] = vec3(0.0);
        _290[_410] = vec3(1.0);
        if (_287[_410] > 0.0040000001899898052215576171875)
        {
            vec4 _462;
            if (_345 < 1.0)
            {
                vec4 _461;
                do
                {
                    if (_410 == 0)
                    {
                        _461 = textureGrad(texture0, _312, _314, _316);
                        break;
                    }
                    if (_410 == 1)
                    {
                        _461 = textureGrad(texture1, _312, _314, _316);
                        break;
                    }
                    if (_410 == 2)
                    {
                        _461 = textureGrad(texture2, _312, _314, _316);
                        break;
                    }
                    if (_410 == 3)
                    {
                        _461 = textureGrad(texture3, _312, _314, _316);
                        break;
                    }
                    _461 = textureGrad(texture4, _312, _314, _316);
                    break;
                } while(false);
                _462 = _461;
            }
            else
            {
                _462 = vec4(0.0);
            }
            vec4 _502;
            if (_345 > 0.0)
            {
                vec4 _501;
                do
                {
                    if (_410 == 0)
                    {
                        _501 = textureGrad(texture0, _328, _335, _342);
                        break;
                    }
                    if (_410 == 1)
                    {
                        _501 = textureGrad(texture1, _328, _335, _342);
                        break;
                    }
                    if (_410 == 2)
                    {
                        _501 = textureGrad(texture2, _328, _335, _342);
                        break;
                    }
                    if (_410 == 3)
                    {
                        _501 = textureGrad(texture3, _328, _335, _342);
                        break;
                    }
                    _501 = textureGrad(texture4, _328, _335, _342);
                    break;
                } while(false);
                _502 = _501;
            }
            else
            {
                _502 = vec4(0.0);
            }
            _288[_410] = mix(_462, _502, vec4(_345));
            vec4 _539;
            do
            {
                if (_410 == 0)
                {
                    _539 = textureGrad(texture0, _355, _365, _375);
                    break;
                }
                if (_410 == 1)
                {
                    _539 = textureGrad(texture1, _355, _365, _375);
                    break;
                }
                if (_410 == 2)
                {
                    _539 = textureGrad(texture2, _355, _365, _375);
                    break;
                }
                if (_410 == 3)
                {
                    _539 = textureGrad(texture3, _355, _365, _375);
                    break;
                }
                _539 = textureGrad(texture4, _355, _365, _375);
                break;
            } while(false);
            _288[_410].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _539.z));
            vec2 _550 = ((_462.xy * 2.0) - vec2(1.0)) * (_344 * 2.0);
            vec2 _555 = ((_502.xy * 2.0) - vec2(1.0)) * (_345 * 2.0);
            vec3 _568;
            if (_321)
            {
                _568 = vec3(0.0, _555.yx);
            }
            else
            {
                _568 = vec3(_555, 0.0);
            }
            _289[_410] = vec3(_550.x, 0.0, _550.y) + _568;
            float _1303;
            if (_410 == 3)
            {
                float _573 = length(_298);
                float _574 = length(_299);
                float _578 = max(min(_573, _574), max(_573, _574) * 0.300000011920928955078125);
                vec2 _582 = pass_TEXCOORD0.xz - paintSand[0].xy;
                vec3 _606;
                if (paintSand[1].x > 0.0)
                {
                    vec2 _590 = abs(_582 - paintSand[0].zw);
                    _606 = textureLod(texture5, _582 * paintSand[1].x, 0.0).xyz * (1.0 - smoothstep(0.85000002384185791015625, 1.0, max(_590.x, _590.y) / paintSand[1].y));
                }
                else
                {
                    _606 = vec3(0.0);
                }
                float _608 = smoothstep(0.0500000007450580596923828125, 0.60000002384185791015625, _606.x);
                float _610 = (1.0 - _608) * _344;
                vec2 _1015;
                float _1016;
                if (_610 > 0.0)
                {
                    vec3 _1007;
                    do
                    {
                        vec2 _619 = pass_TEXCOORD0.xz * 1.0499999523162841796875;
                        vec2 _620 = floor(_619);
                        ivec2 _621 = ivec2(_620);
                        vec2 _622 = _619 - _620;
                        vec2 _626 = (_622 * _622) * (vec2(3.0) - (_622 * 2.0));
                        uint _637 = ((uint(_621.x) * 73856093u) ^ (uint(_621.y) * 19349663u)) ^ 250478373u;
                        uint _640 = (_637 ^ (_637 >> 15u)) * 2246822519u;
                        uint _643 = (_640 ^ (_640 >> 13u)) * 3266489917u;
                        float _648 = float((_643 ^ (_643 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _649 = _621 + ivec2(1, 0);
                        uint _657 = ((uint(_649.x) * 73856093u) ^ (uint(_649.y) * 19349663u)) ^ 250478373u;
                        uint _660 = (_657 ^ (_657 >> 15u)) * 2246822519u;
                        uint _663 = (_660 ^ (_660 >> 13u)) * 3266489917u;
                        float _668 = float((_663 ^ (_663 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _669 = _621 + ivec2(0, 1);
                        uint _677 = ((uint(_669.x) * 73856093u) ^ (uint(_669.y) * 19349663u)) ^ 250478373u;
                        uint _680 = (_677 ^ (_677 >> 15u)) * 2246822519u;
                        uint _683 = (_680 ^ (_680 >> 13u)) * 3266489917u;
                        float _688 = float((_683 ^ (_683 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _691 = _621 + ivec2(1);
                        uint _699 = ((uint(_691.x) * 73856093u) ^ (uint(_691.y) * 19349663u)) ^ 250478373u;
                        uint _702 = (_699 ^ (_699 >> 15u)) * 2246822519u;
                        uint _705 = (_702 ^ (_702 >> 13u)) * 3266489917u;
                        float _711 = ((_648 - _668) - _688) + (float((_705 ^ (_705 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _712 = _668 - _648;
                        float _713 = _688 - _648;
                        float _720 = _626.x;
                        float _723 = _626.y;
                        float _730 = ((((_648 + (_712 * _720)) + (_713 * _723)) + ((_711 * _720) * _723)) * 2.0) - 1.0;
                        vec2 _734 = pass_TEXCOORD0.xz * 3.099999904632568359375;
                        vec2 _735 = floor(_734);
                        ivec2 _736 = ivec2(_735);
                        vec2 _737 = _734 - _735;
                        vec2 _741 = (_737 * _737) * (vec2(3.0) - (_737 * 2.0));
                        uint _752 = ((uint(_736.x) * 73856093u) ^ (uint(_736.y) * 19349663u)) ^ 417463955u;
                        uint _755 = (_752 ^ (_752 >> 15u)) * 2246822519u;
                        uint _758 = (_755 ^ (_755 >> 13u)) * 3266489917u;
                        float _763 = float((_758 ^ (_758 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _764 = _736 + ivec2(1, 0);
                        uint _772 = ((uint(_764.x) * 73856093u) ^ (uint(_764.y) * 19349663u)) ^ 417463955u;
                        uint _775 = (_772 ^ (_772 >> 15u)) * 2246822519u;
                        uint _778 = (_775 ^ (_775 >> 13u)) * 3266489917u;
                        float _783 = float((_778 ^ (_778 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _784 = _736 + ivec2(0, 1);
                        uint _792 = ((uint(_784.x) * 73856093u) ^ (uint(_784.y) * 19349663u)) ^ 417463955u;
                        uint _795 = (_792 ^ (_792 >> 15u)) * 2246822519u;
                        uint _798 = (_795 ^ (_795 >> 13u)) * 3266489917u;
                        float _803 = float((_798 ^ (_798 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _806 = _736 + ivec2(1);
                        uint _814 = ((uint(_806.x) * 73856093u) ^ (uint(_806.y) * 19349663u)) ^ 417463955u;
                        uint _817 = (_814 ^ (_814 >> 15u)) * 2246822519u;
                        uint _820 = (_817 ^ (_817 >> 13u)) * 3266489917u;
                        float _826 = ((_763 - _783) - _803) + (float((_820 ^ (_820 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _827 = _783 - _763;
                        float _828 = _803 - _763;
                        float _835 = _741.x;
                        float _838 = _741.y;
                        float _845 = ((((_763 + (_827 * _835)) + (_828 * _838)) + ((_826 * _835) * _838)) * 2.0) - 1.0;
                        vec2 _861 = ((paintSand[1].zw * vec2(10.5263156890869140625)) + (vec3((((_622 * 6.0) * (vec2(1.0) - _622)) * (vec2(_712, _713) + (_626.yx * _711))) * 2.0, _730).xy * 1.5750000476837158203125)) + (vec3((((_737 * 6.0) * (vec2(1.0) - _737)) * (vec2(_827, _828) + (_741.yx * _826))) * 2.0, _845).xy * 0.99199998378753662109375);
                        float _866 = abs(dot(_861, _313)) + abs(dot(_861, _315));
                        float _868 = 1.0 - smoothstep(0.25, 0.699999988079071044921875, _866);
                        if (_868 <= 0.0)
                        {
                            _1007 = vec3(0.0, 0.0, 0.4000000059604644775390625);
                            break;
                        }
                        vec2 _872 = pass_TEXCOORD0.xz * 0.800000011920928955078125;
                        vec2 _873 = floor(_872);
                        ivec2 _874 = ivec2(_873);
                        vec2 _875 = _872 - _873;
                        vec2 _879 = (_875 * _875) * (vec2(3.0) - (_875 * 2.0));
                        uint _887 = ((uint(_874.x) * 73856093u) ^ (uint(_874.y) * 19349663u)) ^ 584449537u;
                        uint _890 = (_887 ^ (_887 >> 15u)) * 2246822519u;
                        uint _893 = (_890 ^ (_890 >> 13u)) * 3266489917u;
                        float _898 = float((_893 ^ (_893 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _899 = _874 + ivec2(1, 0);
                        uint _907 = ((uint(_899.x) * 73856093u) ^ (uint(_899.y) * 19349663u)) ^ 584449537u;
                        uint _910 = (_907 ^ (_907 >> 15u)) * 2246822519u;
                        uint _913 = (_910 ^ (_910 >> 13u)) * 3266489917u;
                        float _918 = float((_913 ^ (_913 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _919 = _874 + ivec2(0, 1);
                        uint _927 = ((uint(_919.x) * 73856093u) ^ (uint(_919.y) * 19349663u)) ^ 584449537u;
                        uint _930 = (_927 ^ (_927 >> 15u)) * 2246822519u;
                        uint _933 = (_930 ^ (_930 >> 13u)) * 3266489917u;
                        float _938 = float((_933 ^ (_933 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _941 = _874 + ivec2(1);
                        uint _949 = ((uint(_941.x) * 73856093u) ^ (uint(_941.y) * 19349663u)) ^ 584449537u;
                        uint _952 = (_949 ^ (_949 >> 15u)) * 2246822519u;
                        uint _955 = (_952 ^ (_952 >> 13u)) * 3266489917u;
                        float _963 = _879.x;
                        float _967 = _879.y;
                        float _979 = 0.4000000059604644775390625 + (0.60000002384185791015625 * clamp(((((((_898 + ((_918 - _898) * _963)) + ((_938 - _898) * _967)) + (((((_898 - _918) - _938) + (float((_955 ^ (_955 >> 16u)) >> 8u) * 5.9604644775390625e-08)) * _963) * _967)) * 2.0) - 1.0) * 0.89999997615814208984375) + 0.550000011920928955078125, 0.0, 1.0));
                        float _980 = fract(((dot(pass_TEXCOORD0.xz, paintSand[1].zw) * 10.5263156890869140625) + (_730 * 1.5)) + (_845 * 0.319999992847442626953125));
                        float _982 = clamp(_980 * 1.470588207244873046875, 0.0, 1.0);
                        float _987 = max(0.0500000007450580596923828125, _866 * 0.5);
                        float _990 = smoothstep(0.680000007152557373046875 - _987, 0.680000007152557373046875 + _987, _980);
                        float _992 = 1.0 - clamp((_980 - 0.680000007152557373046875) * 3.125, 0.0, 1.0);
                        vec2 _1001 = _861 * (((mix(_982 * 2.94117641448974609375, _992 * (-6.25), _990) * 0.0089999996125698089599609375) * _979) * _868);
                        _1007 = vec3(_1001, mix(0.4000000059604644775390625, mix(_982 * _982, _992 * _992, _990), _979 * _868));
                        break;
                    } while(false);
                    vec3 _1008 = _1007 * _610;
                    _1015 = _1008.xy;
                    _1016 = 1.0 + ((_1008.z - (0.4000000059604644775390625 * _610)) * 0.119999997317790985107421875);
                }
                else
                {
                    _1015 = vec2(0.0);
                    _1016 = 1.0;
                }
                float _1020 = (_608 * mix(0.25, 1.0, _606.y)) * _343;
                float _1023 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _578 * 33.33333587646484375);
                vec3 _1144;
                if (_1023 > 0.0)
                {
                    vec2 _1028 = pass_TEXCOORD0.xz * vec2(33.33333587646484375);
                    vec2 _1029 = floor(_1028);
                    ivec2 _1030 = ivec2(_1029);
                    vec2 _1031 = _1028 - _1029;
                    vec2 _1035 = (_1031 * _1031) * (vec2(3.0) - (_1031 * 2.0));
                    uint _1046 = ((uint(_1030.x) * 73856093u) ^ (uint(_1030.y) * 19349663u)) ^ 918420701u;
                    uint _1049 = (_1046 ^ (_1046 >> 15u)) * 2246822519u;
                    uint _1052 = (_1049 ^ (_1049 >> 13u)) * 3266489917u;
                    float _1057 = float((_1052 ^ (_1052 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1058 = _1030 + ivec2(1, 0);
                    uint _1066 = ((uint(_1058.x) * 73856093u) ^ (uint(_1058.y) * 19349663u)) ^ 918420701u;
                    uint _1069 = (_1066 ^ (_1066 >> 15u)) * 2246822519u;
                    uint _1072 = (_1069 ^ (_1069 >> 13u)) * 3266489917u;
                    float _1077 = float((_1072 ^ (_1072 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1078 = _1030 + ivec2(0, 1);
                    uint _1086 = ((uint(_1078.x) * 73856093u) ^ (uint(_1078.y) * 19349663u)) ^ 918420701u;
                    uint _1089 = (_1086 ^ (_1086 >> 15u)) * 2246822519u;
                    uint _1092 = (_1089 ^ (_1089 >> 13u)) * 3266489917u;
                    float _1097 = float((_1092 ^ (_1092 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1100 = _1030 + ivec2(1);
                    uint _1108 = ((uint(_1100.x) * 73856093u) ^ (uint(_1100.y) * 19349663u)) ^ 918420701u;
                    uint _1111 = (_1108 ^ (_1108 >> 15u)) * 2246822519u;
                    uint _1114 = (_1111 ^ (_1111 >> 13u)) * 3266489917u;
                    float _1120 = ((_1057 - _1077) - _1097) + (float((_1114 ^ (_1114 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1121 = _1077 - _1057;
                    float _1122 = _1097 - _1057;
                    float _1129 = _1035.x;
                    float _1132 = _1035.y;
                    _1144 = vec3((((_1031 * 6.0) * (vec2(1.0) - _1031)) * (vec2(_1121, _1122) + (_1035.yx * _1120))) * 2.0, ((((_1057 + (_1121 * _1129)) + (_1122 * _1132)) + ((_1120 * _1129) * _1132)) * 2.0) - 1.0) * _1023;
                }
                else
                {
                    _1144 = vec3(0.0);
                }
                float _1151 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _578 * 249.9999847412109375);
                vec3 _1272;
                if (_1151 > 0.0)
                {
                    vec2 _1156 = pass_TEXCOORD0.xz * vec2(249.9999847412109375);
                    vec2 _1157 = floor(_1156);
                    ivec2 _1158 = ivec2(_1157);
                    vec2 _1159 = _1156 - _1157;
                    vec2 _1163 = (_1159 * _1159) * (vec2(3.0) - (_1159 * 2.0));
                    uint _1174 = ((uint(_1158.x) * 73856093u) ^ (uint(_1158.y) * 19349663u)) ^ 1419377447u;
                    uint _1177 = (_1174 ^ (_1174 >> 15u)) * 2246822519u;
                    uint _1180 = (_1177 ^ (_1177 >> 13u)) * 3266489917u;
                    float _1185 = float((_1180 ^ (_1180 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1186 = _1158 + ivec2(1, 0);
                    uint _1194 = ((uint(_1186.x) * 73856093u) ^ (uint(_1186.y) * 19349663u)) ^ 1419377447u;
                    uint _1197 = (_1194 ^ (_1194 >> 15u)) * 2246822519u;
                    uint _1200 = (_1197 ^ (_1197 >> 13u)) * 3266489917u;
                    float _1205 = float((_1200 ^ (_1200 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1206 = _1158 + ivec2(0, 1);
                    uint _1214 = ((uint(_1206.x) * 73856093u) ^ (uint(_1206.y) * 19349663u)) ^ 1419377447u;
                    uint _1217 = (_1214 ^ (_1214 >> 15u)) * 2246822519u;
                    uint _1220 = (_1217 ^ (_1217 >> 13u)) * 3266489917u;
                    float _1225 = float((_1220 ^ (_1220 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1228 = _1158 + ivec2(1);
                    uint _1236 = ((uint(_1228.x) * 73856093u) ^ (uint(_1228.y) * 19349663u)) ^ 1419377447u;
                    uint _1239 = (_1236 ^ (_1236 >> 15u)) * 2246822519u;
                    uint _1242 = (_1239 ^ (_1239 >> 13u)) * 3266489917u;
                    float _1248 = ((_1185 - _1205) - _1225) + (float((_1242 ^ (_1242 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1249 = _1205 - _1185;
                    float _1250 = _1225 - _1185;
                    float _1257 = _1163.x;
                    float _1260 = _1163.y;
                    _1272 = vec3((((_1159 * 6.0) * (vec2(1.0) - _1159)) * (vec2(_1249, _1250) + (_1163.yx * _1248))) * 2.0, ((((_1185 + (_1249 * _1257)) + (_1250 * _1260)) + ((_1248 * _1257) * _1260)) * 2.0) - 1.0) * _1151;
                }
                else
                {
                    _1272 = vec3(0.0);
                }
                vec2 _1275 = (_1015 + (_1144.xy * mix(0.02999999932944774627685546875, 0.119999997317790985107421875, _1020))) + (_1272.xy * 0.100000001490116119384765625);
                float _1286 = smoothstep(0.0500000007450580596923828125, 0.75, _606.y + ((_1144.z * 0.1500000059604644775390625) * _606.y));
                _290[_410] = (mix(vec3(1.0), vec3(0.4699999988079071044921875, 0.439999997615814208984375, 0.4199999868869781494140625), vec3(_1286)) * (_1016 + ((_1272.z * 0.0500000007450580596923828125) + (_1144.z * mix(0.014999999664723873138427734375, 0.0500000007450580596923828125, _1020))))) * mix(1.0, 0.87999999523162841796875, _606.z);
                _289[_410] += (vec3(_1275.x, 0.0, _1275.y) * (1.0 - (0.800000011920928955078125 * _606.z)));
                _1303 = mix(mix(paintLayers[3].w, 0.62000000476837158203125, _1286), 0.119999997317790985107421875, _606.z);
            }
            else
            {
                _1303 = _405;
            }
            _406 = _1303;
            _409 = max(_408, _288[_410].w + (_287[_410] * 1.60000002384185791015625));
        }
        else
        {
            _406 = _405;
            _409 = _408;
        }
    }
    vec2 _1311;
    vec3 _1314;
    vec3 _1316;
    float _1318;
    _1311 = vec2(0.0);
    _1314 = vec3(0.0);
    _1316 = vec3(0.0);
    _1318 = 0.0;
    vec2 _1312;
    vec3 _1315;
    vec3 _1317;
    float _1319;
    for (int _1320 = 0; _1320 < 5; _1311 = _1312, _1314 = _1315, _1316 = _1317, _1318 = _1319, _1320++)
    {
        float _1339;
        if (_287[_1320] > 0.0040000001899898052215576171875)
        {
            _1339 = max(((_288[_1320].w + (_287[_1320] * 1.60000002384185791015625)) - _408) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _1339 = 0.0;
        }
        _1315 = _1314 + ((paintLayers[_1320].xyz * _290[_1320]) * ((_288[_1320].z * 2.0) * _1339));
        _1317 = _1316 + (_289[_1320] * _1339);
        float _1360;
        if (_1320 == 3)
        {
            _1360 = _405;
        }
        else
        {
            _1360 = paintLayers[_1320].w;
        }
        _1312 = _1311 + (vec2(_1360, _288[_1320].w) * _1339);
        _1319 = _1318 + _1339;
    }
    float _1365 = max(_1318, 9.9999997473787516355514526367188e-05);
    float _1368 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _1369 = vec3(_1365);
    float _1371 = 1.0 - _1368;
    vec3 _1374 = normalize(_297 - ((_1316 / _1369) * _1371));
    float _1392;
    if (_287[0] > 0.0040000001899898052215576171875)
    {
        _1392 = 0.5 + _288[0].z;
    }
    else
    {
        _1392 = 1.0;
    }
    vec3 _1394;
    _1394 = vec3(0.0);
    for (int _1397 = 0; _1397 < 5; )
    {
        _1394 += (max((pow(max(paintLayers[_1397].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _287[_1397]);
        _1397++;
        continue;
    }
    vec3 _1422 = clamp((pass_TEXCOORD2.xyz - (_1394 * _1371)) / vec3(max(_1368, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _1430 = mix(_1314 / _1369, (_1422 * ((_1422 * ((_1422 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _1392, vec3(_1368));
    vec3 _1436 = normalize(viewPos - pass_TEXCOORD0);
    float _1449;
    if ((surfaceMaps & 1) != 0)
    {
        _1449 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _1449 = surfaceNumbers.x;
    }
    float _1450 = clamp(mix(_1311.x / _1365, 1.0, _1368), 0.07999999821186065673828125, 1.0);
    vec3 _1451 = dFdx(_1374);
    vec3 _1452 = dFdy(_1374);
    float _1457 = _1450 * _1450;
    float _1463 = sqrt(sqrt(clamp((_1457 * _1457) + min(0.25 * (dot(_1451, _1451) + dot(_1452, _1452)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1465 = _1430 * (1.0 - _1449);
    vec3 _1473 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1430, vec3(_1449)) * _1371;
    vec3 _1478 = normalize(sunDirection);
    float _1479 = _1463 * _1463;
    float _1480 = max(_1479, 0.02999999932944774627685546875);
    vec3 _1481 = _1374 * _1374;
    float _1487 = _1481.x;
    float _1494 = _1481.y;
    float _1502 = _1481.z;
    vec3 _1505 = (((ambientCube[int(_1374.x < 0.0)] * _1487) + (ambientCube[(_1374.y < 0.0) ? 3 : 2] * _1494)) + (ambientCube[(_1374.z < 0.0) ? 5 : 4] * _1502)).xyz;
    float _1550;
    vec3 _1551;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1514 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1519 = _297 * _297;
        vec3 _1544 = ((_1514 * _1514) * bakedRange) * clamp(_1505 / max((((ambientCube[int(_317 < 0.0)] * _1519.x) + (ambientCube[(_343 < 0.0) ? 3 : 2] * _1519.y)) + (ambientCube[(_319 < 0.0) ? 5 : 4] * _1519.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1550 = clamp(dot(_1544, vec3(0.333000004291534423828125)) / max(dot(_1505, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1551 = _1544;
    }
    else
    {
        _1550 = 1.0;
        _1551 = _1505;
    }
    vec3 _1560 = -_1374;
    vec3 _1581 = (((ambientCube[int(_1560.x < 0.0)] * _1487) + (ambientCube[(_1560.y < 0.0) ? 3 : 2] * _1494)) + (ambientCube[(_1560.z < 0.0) ? 5 : 4] * _1502)).xyz;
    vec3 _1588 = reflect(-_1436, _1374);
    vec4 _1590 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1463) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1591 = _1590.x;
    vec2 _1601 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1591 * _1591, exp2((-9.27999973297119140625) * max(dot(_1374, _1436), 0.001000000047497451305389404296875))) * _1591) + _1590.y)) + _1590.zw;
    float _1612;
    _1612 = 0.0;
    float _1613;
    int _1615 = 0;
    for (;;)
    {
        bool _1625;
        if (_1615 < 16)
        {
            _1625 = _1615 < capsuleCount;
        }
        else
        {
            _1625 = false;
        }
        if (_1625)
        {
            vec3 _1630 = capsuleBodies[_1615].xyz - pass_TEXCOORD0;
            if (dot(_1630, _1630) > (capsuleBodies[_1615].w * capsuleBodies[_1615].w))
            {
                _1613 = _1612;
                int _1616 = _1615 + 1;
                _1612 = _1613;
                _1615 = _1616;
                continue;
            }
            int _1640 = int(capsuleParts[_1615].x);
            int _1643 = int(capsuleParts[_1615].y);
            float _1645;
            _1645 = _1612;
            float _1646;
            int _1648 = _1640;
            for (;;)
            {
                bool _1657;
                if (_1648 < (_1640 + _1643))
                {
                    _1657 = _1648 < 96;
                }
                else
                {
                    _1657 = false;
                }
                if (_1657)
                {
                    vec3 _1667 = ((capsuleFrom[_1648].xyz + capsuleTo[_1648].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1667, _1667) < (capsuleTo[_1648].w * capsuleTo[_1648].w))
                    {
                        vec3 _1676 = capsuleFrom[_1648].xyz - pass_TEXCOORD0;
                        vec3 _1677 = capsuleTo[_1648].xyz - pass_TEXCOORD0;
                        vec3 _1678 = _1677 - _1676;
                        float _1680 = max(dot(_1678, _1678), 9.9999999392252902907785028219223e-09);
                        float _1683 = (-dot(_1676, _1678)) / _1680;
                        vec3 _1686 = _1676 + (_1678 * clamp(_1683, 0.0, 1.0));
                        float _1688 = max(length(_1686), capsuleFrom[_1648].w);
                        float _1693 = inversesqrt(_1680);
                        vec3 _1694 = _1678 * _1693;
                        float _1696 = max(length(_1676), capsuleFrom[_1648].w);
                        float _1698 = max(length(_1677), capsuleFrom[_1648].w);
                        float _1724 = capsuleTo[_1648].w - ((0.5 * _1680) * _1693);
                        _1646 = _1645 + ((clamp((((dot(_1374, _1676) / _1696) + (dot(_1374, _1677) / _1698)) + ((2.0 * dot(_1374, _1686)) / _1688)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1688) * _1688) / max(_1724 * _1724, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1648].w * capsuleFrom[_1648].w) / (_1688 * _1688)) + (((0.6366198062896728515625 * capsuleFrom[_1648].w) / max(length(_1676 + (_1678 * _1683)), capsuleFrom[_1648].w)) * abs((dot(_1677, _1694) / _1698) - (dot(_1676, _1694) / _1696)))));
                    }
                    else
                    {
                        _1646 = _1645;
                    }
                    _1645 = _1646;
                    _1648++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1613 = _1645;
            int _1616 = _1615 + 1;
            _1612 = _1613;
            _1615 = _1616;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1738 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _1311.y / _1365)), 1.0, _1368) * exp(-_1612);
    vec3 _1788;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1747 = _1588 * _1588;
            _1788 = (((ambientCube[int(_1588.x < 0.0)] * _1747.x) + (ambientCube[(_1588.y < 0.0) ? 3 : 2] * _1747.y)) + (ambientCube[(_1588.z < 0.0) ? 5 : 4] * _1747.z)).xyz;
            break;
        }
        float _1776 = _1588.y;
        _1788 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1776, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1479, 0.0199999995529651641845703125 + _1479, _1776)));
        break;
    } while(false);
    vec3 _1792 = ((((_1551 * (1.0 + (surfaceMoreSky + (_1368 * paintLook.z)))) + (_1581 * (_1368 * paintLook.w))) * _1465) + ((_1788 * _1550) * ((_1473 * _1601.x) + vec3(_1601.y * clamp(50.0 * _1473.y, 0.0, 1.0))))) * _1738;
    vec3 _1802;
    if (surfaceGlow.w > 0.0)
    {
        _1802 = _1792 + (((_1581 * surfaceGlow.w) * _1465) * _1738);
    }
    else
    {
        _1802 = _1792;
    }
    vec3 _2306;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1817;
        int _1821;
        float _2051;
        do
        {
            _1817 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1818 = dFdx(_1817);
            vec3 _1819 = dFdy(_1817);
            _1821 = shadowsEnabled;
            if (_1821 == 0)
            {
                _2051 = 0.0;
                break;
            }
            float _1825 = dot(_297, _1478);
            if (_1825 <= 0.0)
            {
                _2051 = 1.0;
                break;
            }
            if (_1817.z > 1.0)
            {
                _2051 = 0.0;
                break;
            }
            float _1836 = 1.0 - (32.0 * shadowTexel);
            vec2 _1840 = _1817.xy - vec2(0.5);
            vec2 _1845 = abs((_1840 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1849 = max(_1845.x, _1845.y) * 2.0;
            bool _1856;
            if (_1849 >= _1836)
            {
                _1856 = shadowCount > 1;
            }
            else
            {
                _1856 = false;
            }
            int _1857 = int(_1856);
            bool _1858 = false;
            bool _1859 = true;
            float _1875;
            if (!_1856)
            {
                _1875 = _1849;
            }
            else
            {
                vec2 _1870 = abs((_1840 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1875 = max(_1870.x, _1870.y) * 2.0;
            }
            if (_1875 >= _1836)
            {
                _2051 = 0.0;
                break;
            }
            float _1883 = sqrt(1.0 - min(_1825 * _1825, 1.0)) / _1825;
            float _1884 = _1818.x;
            float _1885 = _1819.y;
            float _1887 = _1818.y;
            float _1888 = _1819.x;
            float _1891 = _1818.z;
            float _1893 = _1819.z;
            vec3 _1926 = vec3(_1818.xy * shadowAreas[_1857].x, _1891);
            vec3 _1931 = vec3(_1819.xy * shadowAreas[_1857].x, _1893);
            int _1934 = 0;
            int _1935 = 0;
            float _1941 = shadowTexel * 0.75;
            float _1942 = _1817.z - ((shadowTexelDepth / shadowAreas[_1857].x) * (1.0 + (2.5 * min(max(_1883, min(((length(vec2((_1891 * _1885) - (_1887 * _1893), (_1884 * _1893) - (_1891 * _1888))) / max(abs((_1884 * _1885) - (_1887 * _1888)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_1883 * 1.5) + 1.0)), 5.0))));
            vec2 _1948 = abs(_1926.xy) + abs(_1931.xy);
            float _1952 = max(max(_1948.x, _1948.y), 1.0000000116860974230803549289703e-07);
            float _1955 = min(1.0, (10.0 * shadowTexel) / _1952);
            float _1956 = 0.560000002384185791015625 * _1955;
            vec3 _1957 = _1926 * _1956;
            float _1958 = 0.189999997615814208984375 * _1955;
            vec3 _1959 = _1926 * _1958;
            vec3 _1960 = _1931 * _1956;
            vec3 _1961 = _1931 * _1958;
            float _1963 = shadowTexel * (-0.75);
            vec3 _1965 = (_1959 + _1960) + vec3(_1963, _1963, 0.0);
            vec2 _1969 = vec2(float(_1857 - 2 * (_1857 / 2)), 0.0) + vec3(((_1840 * shadowAreas[_1857].x) + vec2(0.5)) + shadowAreas[_1857].yz, _1942).xy;
            vec3 _1982 = (_1957 - _1961) + vec3(_1941, _1963, 0.0);
            vec3 _1996 = (_1961 - _1957) + vec3(_1963, _1941, 0.0);
            vec3 _2010 = (vec3(_1941, _1941, 0.0) - _1959) - _1960;
            float _2023 = 2.5 * shadowTexel;
            float _2034 = clamp(((((((textureLod(shadowMap, vec3((_1969 + _1965.xy) * shadowSpace, _1942 + min(_1965.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1969 + _1982.xy) * shadowSpace, _1942 + min(_1982.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1969 + _1996.xy) * shadowSpace, _1942 + min(_1996.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1969 + _2010.xy) * shadowSpace, _1942 + min(_2010.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2023 / clamp(1.5 * _1952, shadowTexel * 0.3125, _2023), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _2035 = 2;
            int _2036 = 1;
            float _2050;
            if ((_1856 ? 2 : 1) < shadowCount)
            {
                _2050 = 1.0 - _2034;
            }
            else
            {
                _2050 = (1.0 - _2034) * clamp((_1836 - _1875) * 8.3333339691162109375, 0.0, 1.0);
            }
            _2051 = _2050;
            break;
        } while(false);
        float _2056 = max(min(0.20000000298023223876953125, _1478.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _2063 = (1.0 - _2051) * (smoothstep(0.0, _2056, dot(_297, _1478)) * smoothstep(0.0, _2056 * 0.5, dot(normalize(_307), _1478)));
        bool _2070;
        if (_1821 != 0)
        {
            _2070 = shadowCount == 0;
        }
        else
        {
            _2070 = true;
        }
        bool _2076;
        if (!_2070)
        {
            _2076 = _1817.z > 1.0;
        }
        else
        {
            _2076 = true;
        }
        bool _2101;
        if (!_2076)
        {
            int _2082 = shadowCount - 1;
            vec2 _2091 = abs(((_1817.xy - vec2(0.5)) * shadowAreas[_2082].x) + shadowAreas[_2082].yz);
            _2101 = (max(_2091.x, _2091.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _2101 = true;
        }
        float _2225;
        if (_2101)
        {
            float _2107 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2109;
            _2109 = 1.0;
            float _2110;
            int _2112 = 0;
            for (;;)
            {
                bool _2122;
                if (_2112 < 16)
                {
                    _2122 = _2112 < capsuleCount;
                }
                else
                {
                    _2122 = false;
                }
                if (_2122)
                {
                    vec3 _2127 = capsuleBodies[_2112].xyz - pass_TEXCOORD0;
                    vec3 _2131 = _2127 - (_1478 * clamp(dot(_2127, _1478), 0.0, 10000.0));
                    if (dot(_2131, _2131) > (capsuleParts[_2112].z * capsuleParts[_2112].z))
                    {
                        _2110 = _2109;
                        int _2113 = _2112 + 1;
                        _2109 = _2110;
                        _2112 = _2113;
                        continue;
                    }
                    int _2141 = int(capsuleParts[_2112].x);
                    int _2144 = int(capsuleParts[_2112].y);
                    float _2146;
                    _2146 = _2109;
                    float _2147;
                    int _2149 = _2141;
                    for (;;)
                    {
                        bool _2158;
                        if (_2149 < (_2141 + _2144))
                        {
                            _2158 = _2149 < 96;
                        }
                        else
                        {
                            _2158 = false;
                        }
                        if (_2158)
                        {
                            float _2223;
                            do
                            {
                                vec3 _2166 = capsuleFrom[_2149].xyz - pass_TEXCOORD0;
                                vec3 _2170 = capsuleTo[_2149].xyz - capsuleFrom[_2149].xyz;
                                float _2172 = max(dot(_2170, _2170), 9.9999999392252902907785028219223e-09);
                                float _2173 = dot(_1478, _2170);
                                float _2175 = dot(_2170, _2166);
                                float _2177 = _2172 - (_2173 * _2173);
                                vec3 _2182 = _2166 + (_2170 * clamp((-_2175) / _2172, 0.0, 1.0));
                                if (dot(_2182, _2182) < ((2.25 * capsuleFrom[_2149].w) * capsuleFrom[_2149].w))
                                {
                                    _2223 = 1.0;
                                    break;
                                }
                                float _2198;
                                if (_2177 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2198 = clamp(((dot(_1478, _2166) * _2172) - (_2173 * _2175)) / _2177, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2198 = 0.0;
                                }
                                vec3 _2204 = _2166 + (_2170 * clamp(((_2173 * _2198) - _2175) / _2172, 0.0, 1.0));
                                float _2206 = clamp(dot(_1478, _2204), 0.0, 10000.0);
                                float _2207 = max(_2206, capsuleFrom[_2149].w);
                                float _2211 = length(_2204 - (_1478 * _2206)) / _2207;
                                float _2212 = capsuleFrom[_2149].w / _2207;
                                _2223 = 1.0 - clamp((min(_2211 + _2212, _2107) - max(_2211 - _2212, -_2107)) / (2.0 * _2107), 0.0, 1.0);
                                break;
                            } while(false);
                            _2147 = _2146 * _2223;
                            _2146 = _2147;
                            _2149++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2110 = _2146;
                    int _2113 = _2112 + 1;
                    _2109 = _2110;
                    _2112 = _2113;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2225 = _2063 * _2109;
        }
        else
        {
            _2225 = _2063;
        }
        float _2226 = dot(_1374, _1478);
        vec3 _2229 = normalize(_1478 + _1436);
        vec3 _2230 = cross(_1374, _2229);
        float _2232 = clamp(dot(_1478, _2229), 0.0, 1.0);
        float _2235 = clamp(dot(_1374, _2229), 0.0, 1.0) * _1480;
        float _2239 = _1480 / (dot(_2230, _2230) + (_2235 * _2235));
        float _2302;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2302 = 1.0;
                break;
            }
            vec2 _2279 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2281 = abs(_2279 - vec2(0.5));
            _2302 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2279, 0.0).x, clamp((0.5 - max(_2281.x, _2281.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2306 = _1802 + ((((sunColor * clamp(_2226, 0.0, 1.0)) * (_1465 + (_1473 * min((_2239 * _2239) / (max(_2232 * _2232, 0.100000001490116119384765625) * ((_1480 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1465) * (surfaceGlow.w * clamp(-_2226, 0.0, 1.0)))) * (_2225 * _2302));
    }
    else
    {
        _2306 = _1802;
    }
    vec3 _2308;
    _2308 = _2306;
    vec3 _2309;
    int _2311 = 0;
    for (;;)
    {
        bool _2321;
        if (_2311 < 32)
        {
            _2321 = _2311 < lightCount;
        }
        else
        {
            _2321 = false;
        }
        if (_2321)
        {
            vec3 _2326 = lightPlace[_2311].xyz - pass_TEXCOORD0;
            float _2327 = dot(_2326, _2326);
            float _2330 = lightPlace[_2311].w * lightPlace[_2311].w;
            if (_2327 < _2330)
            {
                int _2342 = int(lightColor[_2311].w) & 3;
                vec3 _2355;
                if (_2342 >= 2)
                {
                    _2355 = _2326 + (lightSide[_2311].xyz * clamp((-dot(_2326, lightSide[_2311].xyz)) / max(dot(lightSide[_2311].xyz, lightSide[_2311].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2355 = _2326;
                }
                float _2356 = dot(_2355, _2355);
                vec3 _2359 = _2355 * inversesqrt(max(_2356, 9.9999999747524270787835121154785e-07));
                float _2360 = _2327 / _2330;
                float _2363 = clamp(1.0 - (_2360 * _2360), 0.0, 1.0);
                float _2369 = (_2363 * _2363) / max(_2356, max(lightAim[_2311].w * lightAim[_2311].w, 0.00999999977648258209228515625));
                float _2393;
                if (_2342 == 1)
                {
                    float _2381 = clamp((dot(-_2359, lightAim[_2311].xyz) - lightSide[_2311].x) * lightSide[_2311].y, 0.0, 1.0);
                    _2393 = _2369 * (_2381 * _2381);
                }
                else
                {
                    float _2392;
                    if (_2342 == 2)
                    {
                        _2392 = _2369 * clamp(-dot(_2359, lightAim[_2311].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2392 = _2369;
                    }
                    _2393 = _2392;
                }
                bvec3 _2402 = bvec3((int(lightColor[_2311].w) & 64) != 0);
                vec3 _2407 = normalize(_2359 + _1436);
                vec3 _2408 = cross(_1374, _2407);
                float _2410 = clamp(dot(_2359, _2407), 0.0, 1.0);
                float _2413 = clamp(dot(_1374, _2407), 0.0, 1.0) * _1480;
                float _2417 = _1480 / (dot(_2408, _2408) + (_2413 * _2413));
                vec3 _2429 = (min(lightColor[_2311].xyz * _2393, vec3(1000.0)) * clamp(dot(_1374, _2359), 0.0, 1.0)) * (vec3(_2402.x ? vec3(0.0).x : _1465.x, _2402.y ? vec3(0.0).y : _1465.y, _2402.z ? vec3(0.0).z : _1465.z) + (_1473 * min((_2417 * _2417) / (max(_2410 * _2410, 0.100000001490116119384765625) * ((_1480 * 4.0) + 2.0)), 64.0)));
                bool _2435;
                if (lightColor[_2311].w >= 128.0)
                {
                    _2435 = any(greaterThan(_2429, vec3(0.0)));
                }
                else
                {
                    _2435 = false;
                }
                vec3 _2564;
                if (_2435)
                {
                    float _2439 = max(length(_2326), 0.001000000047497451305389404296875);
                    vec3 _2441 = _2326 / vec3(_2439);
                    float _2446 = max(max(lightAim[_2311].w, 0.0199999995529651641845703125) / _2439, 0.00200000009499490261077880859375);
                    float _2448;
                    _2448 = 1.0;
                    float _2449;
                    int _2451 = 0;
                    for (;;)
                    {
                        bool _2461;
                        if (_2451 < 16)
                        {
                            _2461 = _2451 < capsuleCount;
                        }
                        else
                        {
                            _2461 = false;
                        }
                        if (_2461)
                        {
                            vec3 _2466 = capsuleBodies[_2451].xyz - pass_TEXCOORD0;
                            vec3 _2470 = _2466 - (_2441 * clamp(dot(_2466, _2441), 0.0, _2439));
                            if (dot(_2470, _2470) > (capsuleParts[_2451].z * capsuleParts[_2451].z))
                            {
                                _2449 = _2448;
                                int _2452 = _2451 + 1;
                                _2448 = _2449;
                                _2451 = _2452;
                                continue;
                            }
                            int _2480 = int(capsuleParts[_2451].x);
                            int _2483 = int(capsuleParts[_2451].y);
                            float _2485;
                            _2485 = _2448;
                            float _2486;
                            int _2488 = _2480;
                            for (;;)
                            {
                                bool _2497;
                                if (_2488 < (_2480 + _2483))
                                {
                                    _2497 = _2488 < 96;
                                }
                                else
                                {
                                    _2497 = false;
                                }
                                if (_2497)
                                {
                                    float _2562;
                                    do
                                    {
                                        vec3 _2505 = capsuleFrom[_2488].xyz - pass_TEXCOORD0;
                                        vec3 _2509 = capsuleTo[_2488].xyz - capsuleFrom[_2488].xyz;
                                        float _2511 = max(dot(_2509, _2509), 9.9999999392252902907785028219223e-09);
                                        float _2512 = dot(_2441, _2509);
                                        float _2514 = dot(_2509, _2505);
                                        float _2516 = _2511 - (_2512 * _2512);
                                        vec3 _2521 = _2505 + (_2509 * clamp((-_2514) / _2511, 0.0, 1.0));
                                        if (dot(_2521, _2521) < ((2.25 * capsuleFrom[_2488].w) * capsuleFrom[_2488].w))
                                        {
                                            _2562 = 1.0;
                                            break;
                                        }
                                        float _2537;
                                        if (_2516 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2537 = clamp(((dot(_2441, _2505) * _2511) - (_2512 * _2514)) / _2516, 0.0, _2439);
                                        }
                                        else
                                        {
                                            _2537 = 0.0;
                                        }
                                        vec3 _2543 = _2505 + (_2509 * clamp(((_2512 * _2537) - _2514) / _2511, 0.0, 1.0));
                                        float _2545 = clamp(dot(_2441, _2543), 0.0, _2439);
                                        float _2546 = max(_2545, capsuleFrom[_2488].w);
                                        float _2550 = length(_2543 - (_2441 * _2545)) / _2546;
                                        float _2551 = capsuleFrom[_2488].w / _2546;
                                        _2562 = 1.0 - clamp((min(_2550 + _2551, _2446) - max(_2550 - _2551, -_2446)) / (2.0 * _2446), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2486 = _2485 * _2562;
                                    _2485 = _2486;
                                    _2488++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _2449 = _2485;
                            int _2452 = _2451 + 1;
                            _2448 = _2449;
                            _2451 = _2452;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2564 = _2429 * _2448;
                }
                else
                {
                    _2564 = _2429;
                }
                _2309 = _2308 + _2564;
            }
            else
            {
                _2309 = _2308;
            }
            _2308 = _2309;
            _2311++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2584;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2577 = texture(texture5, pass_TEXCOORD1).xyz;
        _2584 = surfaceGlow.xyz * (_2577 * ((_2577 * ((_2577 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2584 = surfaceGlow.xyz;
    }
    vec3 _2588 = (_2308 + _2584) * exposure;
    vec3 _2661;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2661 = _2588;
            break;
        }
        vec3 _2596 = pass_TEXCOORD0 - viewPos;
        float _2598 = max(length(_2596), 0.001000000047497451305389404296875);
        float _2600 = dot(_2596, sunDirection) / _2598;
        float _2603 = airAhead * airAhead;
        float _2609 = inversesqrt(max((1.0 + _2603) - ((2.0 * airAhead) * _2600), 9.9999997473787516355514526367188e-05));
        float _2638 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2641 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2642 = _2641 - _2638;
        float _2656;
        if (abs(_2642) > 0.001000000047497451305389404296875)
        {
            _2656 = (exp(-_2638) - exp(-_2641)) / _2642;
        }
        else
        {
            _2656 = exp(-_2638);
        }
        _2661 = mix(((airEven * (1.0 + (_2600 * _2600))) + (airForward * ((((1.0 - _2603) * _2609) * _2609) * _2609))) + airAround, _2588, exp((-airHides) * (_2598 * _2656)));
        break;
    } while(false);
    vec3 _2699;
    if (isUnbounded != 0)
    {
        _2699 = _2661;
    }
    else
    {
        vec3 _2698;
        do
        {
            float _2674 = max(_2661.x, max(_2661.y, _2661.z));
            if (_2674 < 0.7599999904632568359375)
            {
                _2698 = _2661;
                break;
            }
            float _2680 = 1.0 - (0.0576000027358531951904296875 / (_2674 + (-0.519999980926513671875)));
            _2698 = mix(mix(vec3(_2680), (_2661 * _2680) / vec3(_2674), vec3(1.0 / ((0.1500000059604644775390625 * (_2674 - _2680)) + 1.0))), mix(_2661, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2661, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2661)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2699 = _2698;
    }
    vec3 _2771;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2771 = _2699;
            break;
        }
        vec3 _2707 = pass_TEXCOORD0 - viewPos;
        float _2712 = sqrt(dot(_2707, _2707) * dot(sunDirection.xz, sunDirection.xz));
        float _2721;
        if (_2712 > 9.9999997473787516355514526367188e-05)
        {
            _2721 = clamp(dot(_2707.xz, sunDirection.xz) / _2712, 0.0, 1.0);
        }
        else
        {
            _2721 = 0.0;
        }
        float _2748 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2751 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2752 = _2751 - _2748;
        float _2766;
        if (abs(_2752) > 0.001000000047497451305389404296875)
        {
            _2766 = (exp(-_2748) - exp(-_2751)) / _2752;
        }
        else
        {
            _2766 = exp(-_2748);
        }
        _2771 = mix(mix(fogColor, fogSunColor, vec3(_2721)) + (fogGlow * pow(clamp(dot(normalize(_2707), sunDirection), 0.0, 1.0), 12.0)), _2699, vec3(exp(((-fogThickness) * length(_2707)) * _2766)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2771, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
