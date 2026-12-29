// Made from lit_plain_rooms_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 16c8676cd411d5a5
vec3 _261;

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
uniform sampler2D reflectionMap;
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
    float _1383 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _1311.y / _1365)), 1.0, _1368);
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
    vec3 _1809;
    do
    {
        vec3 _1756;
        bool _1757;
        int _1615 = 0;
        for (;;)
        {
            bool _1626;
            if (_1615 < 4)
            {
                _1626 = _1615 < roomCount;
            }
            else
            {
                _1626 = false;
            }
            if (_1626)
            {
                bool _1642;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1615].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1642 = all(lessThan(pass_TEXCOORD0, roomHigh[_1615].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1642 = false;
                }
                if (_1642)
                {
                    float _1649 = _1588.x;
                    float _1656;
                    if (_1649 < 0.0)
                    {
                        _1656 = min(_1649, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1656 = max(_1649, 9.9999997473787516355514526367188e-06);
                    }
                    float _1657 = _1588.y;
                    float _1664;
                    if (_1657 < 0.0)
                    {
                        _1664 = min(_1657, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1664 = max(_1657, 9.9999997473787516355514526367188e-06);
                    }
                    float _1665 = _1588.z;
                    float _1672;
                    if (_1665 < 0.0)
                    {
                        _1672 = min(_1665, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1672 = max(_1665, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1673 = vec3(_1656, _1664, _1672);
                    vec3 _1681 = max((roomLow[_1615].xyz - pass_TEXCOORD0) / _1673, (roomHigh[_1615].xyz - pass_TEXCOORD0) / _1673);
                    vec3 _1694 = normalize((pass_TEXCOORD0 + (_1673 * max(min(_1681.x, min(_1681.y, _1681.z)), 0.0))) - roomPlace[_1615].xyz);
                    float _1698 = exp2(-floor((clamp((_1463 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1704 = reflectionSize * _1698;
                    vec3 _1714 = _1694 / vec3((abs(_1694.x) + abs(_1694.y)) + abs(_1694.z));
                    vec2 _1732;
                    if (_1714.y >= 0.0)
                    {
                        _1732 = _1714.xz;
                    }
                    else
                    {
                        _1732 = (vec2(1.0) - abs(_1714.zx)) * vec2((_1714.x < 0.0) ? (-1.0) : 1.0, (_1714.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1756 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1698), float(_1615)) + ((((((_1732 * 0.5) + vec2(0.5)) * (_1704 - 2.0)) + vec2(1.0)) / vec2(_1704)) * _1698)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1550, clamp(_1463 * 2.0, 0.0, 1.0));
                    _1757 = true;
                    break;
                }
                _1615++;
                continue;
            }
            else
            {
                _1756 = _261;
                _1757 = false;
                break;
            }
        }
        if (_1757)
        {
            _1809 = _1756;
            break;
        }
        vec3 _1807;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1766 = _1588 * _1588;
                _1807 = (((ambientCube[int(_1588.x < 0.0)] * _1766.x) + (ambientCube[(_1588.y < 0.0) ? 3 : 2] * _1766.y)) + (ambientCube[(_1588.z < 0.0) ? 5 : 4] * _1766.z)).xyz;
                break;
            }
            float _1795 = _1588.y;
            _1807 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1795, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1479, 0.0199999995529651641845703125 + _1479, _1795)));
            break;
        } while(false);
        _1809 = _1807 * _1550;
        break;
    } while(false);
    vec3 _1812 = ((((_1551 * (1.0 + (surfaceMoreSky + (_1368 * paintLook.z)))) + (_1581 * (_1368 * paintLook.w))) * _1465) + (_1809 * ((_1473 * _1601.x) + vec3(_1601.y * clamp(50.0 * _1473.y, 0.0, 1.0))))) * _1383;
    vec3 _1822;
    if (surfaceGlow.w > 0.0)
    {
        _1822 = _1812 + (((_1581 * surfaceGlow.w) * _1465) * _1383);
    }
    else
    {
        _1822 = _1812;
    }
    vec3 _2164;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _2071;
        do
        {
            vec3 _1837 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1838 = dFdx(_1837);
            vec3 _1839 = dFdy(_1837);
            if (shadowsEnabled == 0)
            {
                _2071 = 0.0;
                break;
            }
            float _1845 = dot(_297, _1478);
            if (_1845 <= 0.0)
            {
                _2071 = 1.0;
                break;
            }
            float _1849 = _1837.z;
            if (_1849 > 1.0)
            {
                _2071 = 0.0;
                break;
            }
            float _1856 = 1.0 - (32.0 * shadowTexel);
            vec2 _1860 = _1837.xy - vec2(0.5);
            vec2 _1865 = abs((_1860 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1869 = max(_1865.x, _1865.y) * 2.0;
            bool _1876;
            if (_1869 >= _1856)
            {
                _1876 = shadowCount > 1;
            }
            else
            {
                _1876 = false;
            }
            int _1877 = int(_1876);
            bool _1878 = false;
            bool _1879 = true;
            float _1895;
            if (!_1876)
            {
                _1895 = _1869;
            }
            else
            {
                vec2 _1890 = abs((_1860 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1895 = max(_1890.x, _1890.y) * 2.0;
            }
            if (_1895 >= _1856)
            {
                _2071 = 0.0;
                break;
            }
            float _1903 = sqrt(1.0 - min(_1845 * _1845, 1.0)) / _1845;
            float _1904 = _1838.x;
            float _1905 = _1839.y;
            float _1907 = _1838.y;
            float _1908 = _1839.x;
            float _1911 = _1838.z;
            float _1913 = _1839.z;
            vec3 _1946 = vec3(_1838.xy * shadowAreas[_1877].x, _1911);
            vec3 _1951 = vec3(_1839.xy * shadowAreas[_1877].x, _1913);
            int _1954 = 0;
            int _1955 = 0;
            float _1961 = shadowTexel * 0.75;
            float _1962 = _1849 - ((shadowTexelDepth / shadowAreas[_1877].x) * (1.0 + (2.5 * min(max(_1903, min(((length(vec2((_1911 * _1905) - (_1907 * _1913), (_1904 * _1913) - (_1911 * _1908))) / max(abs((_1904 * _1905) - (_1907 * _1908)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_1903 * 1.5) + 1.0)), 5.0))));
            vec2 _1968 = abs(_1946.xy) + abs(_1951.xy);
            float _1972 = max(max(_1968.x, _1968.y), 1.0000000116860974230803549289703e-07);
            float _1975 = min(1.0, (10.0 * shadowTexel) / _1972);
            float _1976 = 0.560000002384185791015625 * _1975;
            vec3 _1977 = _1946 * _1976;
            float _1978 = 0.189999997615814208984375 * _1975;
            vec3 _1979 = _1946 * _1978;
            vec3 _1980 = _1951 * _1976;
            vec3 _1981 = _1951 * _1978;
            float _1983 = shadowTexel * (-0.75);
            vec3 _1985 = (_1979 + _1980) + vec3(_1983, _1983, 0.0);
            vec2 _1989 = vec2(float(_1877 - 2 * (_1877 / 2)), 0.0) + vec3(((_1860 * shadowAreas[_1877].x) + vec2(0.5)) + shadowAreas[_1877].yz, _1962).xy;
            vec3 _2002 = (_1977 - _1981) + vec3(_1961, _1983, 0.0);
            vec3 _2016 = (_1981 - _1977) + vec3(_1983, _1961, 0.0);
            vec3 _2030 = (vec3(_1961, _1961, 0.0) - _1979) - _1980;
            float _2043 = 2.5 * shadowTexel;
            float _2054 = clamp(((((((textureLod(shadowMap, vec3((_1989 + _1985.xy) * shadowSpace, _1962 + min(_1985.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1989 + _2002.xy) * shadowSpace, _1962 + min(_2002.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1989 + _2016.xy) * shadowSpace, _1962 + min(_2016.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1989 + _2030.xy) * shadowSpace, _1962 + min(_2030.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2043 / clamp(1.5 * _1972, shadowTexel * 0.3125, _2043), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _2055 = 2;
            int _2056 = 1;
            float _2070;
            if ((_1876 ? 2 : 1) < shadowCount)
            {
                _2070 = 1.0 - _2054;
            }
            else
            {
                _2070 = (1.0 - _2054) * clamp((_1856 - _1895) * 8.3333339691162109375, 0.0, 1.0);
            }
            _2071 = _2070;
            break;
        } while(false);
        float _2076 = max(min(0.20000000298023223876953125, _1478.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _2084 = dot(_1374, _1478);
        vec3 _2087 = normalize(_1478 + _1436);
        vec3 _2088 = cross(_1374, _2087);
        float _2090 = clamp(dot(_1478, _2087), 0.0, 1.0);
        float _2093 = clamp(dot(_1374, _2087), 0.0, 1.0) * _1480;
        float _2097 = _1480 / (dot(_2088, _2088) + (_2093 * _2093));
        float _2160;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2160 = 1.0;
                break;
            }
            vec2 _2137 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2139 = abs(_2137 - vec2(0.5));
            _2160 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2137, 0.0).x, clamp((0.5 - max(_2139.x, _2139.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2164 = _1822 + ((((sunColor * clamp(_2084, 0.0, 1.0)) * (_1465 + (_1473 * min((_2097 * _2097) / (max(_2090 * _2090, 0.100000001490116119384765625) * ((_1480 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1465) * (surfaceGlow.w * clamp(-_2084, 0.0, 1.0)))) * (((1.0 - _2071) * (smoothstep(0.0, _2076, dot(_297, _1478)) * smoothstep(0.0, _2076 * 0.5, dot(normalize(_307), _1478)))) * _2160));
    }
    else
    {
        _2164 = _1822;
    }
    vec3 _2166;
    _2166 = _2164;
    vec3 _2167;
    int _2169 = 0;
    for (;;)
    {
        bool _2179;
        if (_2169 < 32)
        {
            _2179 = _2169 < lightCount;
        }
        else
        {
            _2179 = false;
        }
        if (_2179)
        {
            vec3 _2184 = lightPlace[_2169].xyz - pass_TEXCOORD0;
            float _2185 = dot(_2184, _2184);
            float _2188 = lightPlace[_2169].w * lightPlace[_2169].w;
            if (_2185 < _2188)
            {
                int _2200 = int(lightColor[_2169].w) & 3;
                vec3 _2213;
                if (_2200 >= 2)
                {
                    _2213 = _2184 + (lightSide[_2169].xyz * clamp((-dot(_2184, lightSide[_2169].xyz)) / max(dot(lightSide[_2169].xyz, lightSide[_2169].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2213 = _2184;
                }
                float _2214 = dot(_2213, _2213);
                vec3 _2217 = _2213 * inversesqrt(max(_2214, 9.9999999747524270787835121154785e-07));
                float _2218 = _2185 / _2188;
                float _2221 = clamp(1.0 - (_2218 * _2218), 0.0, 1.0);
                float _2227 = (_2221 * _2221) / max(_2214, max(lightAim[_2169].w * lightAim[_2169].w, 0.00999999977648258209228515625));
                float _2251;
                if (_2200 == 1)
                {
                    float _2239 = clamp((dot(-_2217, lightAim[_2169].xyz) - lightSide[_2169].x) * lightSide[_2169].y, 0.0, 1.0);
                    _2251 = _2227 * (_2239 * _2239);
                }
                else
                {
                    float _2250;
                    if (_2200 == 2)
                    {
                        _2250 = _2227 * clamp(-dot(_2217, lightAim[_2169].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2250 = _2227;
                    }
                    _2251 = _2250;
                }
                bvec3 _2260 = bvec3((int(lightColor[_2169].w) & 64) != 0);
                vec3 _2265 = normalize(_2217 + _1436);
                vec3 _2266 = cross(_1374, _2265);
                float _2268 = clamp(dot(_2217, _2265), 0.0, 1.0);
                float _2271 = clamp(dot(_1374, _2265), 0.0, 1.0) * _1480;
                float _2275 = _1480 / (dot(_2266, _2266) + (_2271 * _2271));
                _2167 = _2166 + ((min(lightColor[_2169].xyz * _2251, vec3(1000.0)) * clamp(dot(_1374, _2217), 0.0, 1.0)) * (vec3(_2260.x ? vec3(0.0).x : _1465.x, _2260.y ? vec3(0.0).y : _1465.y, _2260.z ? vec3(0.0).z : _1465.z) + (_1473 * min((_2275 * _2275) / (max(_2268 * _2268, 0.100000001490116119384765625) * ((_1480 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _2167 = _2166;
            }
            _2166 = _2167;
            _2169++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2307;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2300 = texture(texture5, pass_TEXCOORD1).xyz;
        _2307 = surfaceGlow.xyz * (_2300 * ((_2300 * ((_2300 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2307 = surfaceGlow.xyz;
    }
    vec3 _2311 = (_2166 + _2307) * exposure;
    vec3 _2384;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2384 = _2311;
            break;
        }
        vec3 _2319 = pass_TEXCOORD0 - viewPos;
        float _2321 = max(length(_2319), 0.001000000047497451305389404296875);
        float _2323 = dot(_2319, sunDirection) / _2321;
        float _2326 = airAhead * airAhead;
        float _2332 = inversesqrt(max((1.0 + _2326) - ((2.0 * airAhead) * _2323), 9.9999997473787516355514526367188e-05));
        float _2361 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2364 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2365 = _2364 - _2361;
        float _2379;
        if (abs(_2365) > 0.001000000047497451305389404296875)
        {
            _2379 = (exp(-_2361) - exp(-_2364)) / _2365;
        }
        else
        {
            _2379 = exp(-_2361);
        }
        _2384 = mix(((airEven * (1.0 + (_2323 * _2323))) + (airForward * ((((1.0 - _2326) * _2332) * _2332) * _2332))) + airAround, _2311, exp((-airHides) * (_2321 * _2379)));
        break;
    } while(false);
    vec3 _2422;
    if (isUnbounded != 0)
    {
        _2422 = _2384;
    }
    else
    {
        vec3 _2421;
        do
        {
            float _2397 = max(_2384.x, max(_2384.y, _2384.z));
            if (_2397 < 0.7599999904632568359375)
            {
                _2421 = _2384;
                break;
            }
            float _2403 = 1.0 - (0.0576000027358531951904296875 / (_2397 + (-0.519999980926513671875)));
            _2421 = mix(mix(vec3(_2403), (_2384 * _2403) / vec3(_2397), vec3(1.0 / ((0.1500000059604644775390625 * (_2397 - _2403)) + 1.0))), mix(_2384, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2384, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2384)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2422 = _2421;
    }
    vec3 _2494;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2494 = _2422;
            break;
        }
        vec3 _2430 = pass_TEXCOORD0 - viewPos;
        float _2435 = sqrt(dot(_2430, _2430) * dot(sunDirection.xz, sunDirection.xz));
        float _2444;
        if (_2435 > 9.9999997473787516355514526367188e-05)
        {
            _2444 = clamp(dot(_2430.xz, sunDirection.xz) / _2435, 0.0, 1.0);
        }
        else
        {
            _2444 = 0.0;
        }
        float _2471 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2474 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2475 = _2474 - _2471;
        float _2489;
        if (abs(_2475) > 0.001000000047497451305389404296875)
        {
            _2489 = (exp(-_2471) - exp(-_2474)) / _2475;
        }
        else
        {
            _2489 = exp(-_2471);
        }
        _2494 = mix(mix(fogColor, fogSunColor, vec3(_2444)) + (fogGlow * pow(clamp(dot(normalize(_2430), sunDirection), 0.0, 1.0), 12.0)), _2422, vec3(exp(((-fogThickness) * length(_2430)) * _2489)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2494, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
