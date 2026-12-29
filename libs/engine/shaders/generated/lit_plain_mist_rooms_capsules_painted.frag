// Made from lit_plain_mist_rooms_capsules_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 276b2b11208b44fa
vec3 _291;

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
uniform sampler2D reflectionMap;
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
    vec3 _327 = normalize(pass_TEXCOORD3);
    vec3 _328 = dFdx(pass_TEXCOORD0);
    vec3 _329 = dFdy(pass_TEXCOORD0);
    vec3 _330 = cross(_328, _329);
    vec3 _337;
    if (dot(_330, _327) < 0.0)
    {
        _337 = -_330;
    }
    else
    {
        _337 = _330;
    }
    vec2 _342 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _343 = _328.xz;
    vec2 _344 = _343 * paintLook.x;
    vec2 _345 = _329.xz;
    vec2 _346 = _345 * paintLook.x;
    float _347 = _327.x;
    float _349 = _327.z;
    bool _351 = abs(_347) > abs(_349);
    vec2 _357;
    if (_351)
    {
        _357 = pass_TEXCOORD0.zy;
    }
    else
    {
        _357 = pass_TEXCOORD0.xy;
    }
    vec2 _358 = _357 * paintLook.x;
    vec2 _364;
    if (_351)
    {
        _364 = _328.zy;
    }
    else
    {
        _364 = _328.xy;
    }
    vec2 _365 = _364 * paintLook.x;
    vec2 _371;
    if (_351)
    {
        _371 = _329.zy;
    }
    else
    {
        _371 = _329.xy;
    }
    vec2 _372 = _371 * paintLook.x;
    float _373 = _327.y;
    float _374 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _373);
    float _375 = 1.0 - _374;
    float _376 = _342.x;
    float _378 = _342.y;
    vec2 _385 = vec2((_376 * 0.800000011920928955078125) - (_378 * 0.60000002384185791015625), (_376 * 0.60000002384185791015625) + (_378 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _386 = _344.x;
    float _388 = _344.y;
    vec2 _395 = vec2((_386 * 0.800000011920928955078125) - (_388 * 0.60000002384185791015625), (_386 * 0.60000002384185791015625) + (_388 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _396 = _346.x;
    float _398 = _346.y;
    vec2 _405 = vec2((_396 * 0.800000011920928955078125) - (_398 * 0.60000002384185791015625), (_396 * 0.60000002384185791015625) + (_398 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _317[5];
    _317[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _317[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _317[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _317[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _317[0] = clamp((((1.0 - _317[1]) - _317[2]) - _317[3]) - _317[4], 0.0, 1.0);
    float _435;
    float _438;
    _435 = paintLayers[3].w;
    _438 = 0.0;
    vec4 _318[5];
    vec3 _319[5];
    vec3 _320[5];
    float _436;
    float _439;
    for (int _440 = 0; _440 < 5; _435 = _436, _438 = _439, _440++)
    {
        _318[_440] = vec4(0.0);
        _319[_440] = vec3(0.0);
        _320[_440] = vec3(1.0);
        if (_317[_440] > 0.0040000001899898052215576171875)
        {
            vec4 _492;
            if (_375 < 1.0)
            {
                vec4 _491;
                do
                {
                    if (_440 == 0)
                    {
                        _491 = textureGrad(texture0, _342, _344, _346);
                        break;
                    }
                    if (_440 == 1)
                    {
                        _491 = textureGrad(texture1, _342, _344, _346);
                        break;
                    }
                    if (_440 == 2)
                    {
                        _491 = textureGrad(texture2, _342, _344, _346);
                        break;
                    }
                    if (_440 == 3)
                    {
                        _491 = textureGrad(texture3, _342, _344, _346);
                        break;
                    }
                    _491 = textureGrad(texture4, _342, _344, _346);
                    break;
                } while(false);
                _492 = _491;
            }
            else
            {
                _492 = vec4(0.0);
            }
            vec4 _532;
            if (_375 > 0.0)
            {
                vec4 _531;
                do
                {
                    if (_440 == 0)
                    {
                        _531 = textureGrad(texture0, _358, _365, _372);
                        break;
                    }
                    if (_440 == 1)
                    {
                        _531 = textureGrad(texture1, _358, _365, _372);
                        break;
                    }
                    if (_440 == 2)
                    {
                        _531 = textureGrad(texture2, _358, _365, _372);
                        break;
                    }
                    if (_440 == 3)
                    {
                        _531 = textureGrad(texture3, _358, _365, _372);
                        break;
                    }
                    _531 = textureGrad(texture4, _358, _365, _372);
                    break;
                } while(false);
                _532 = _531;
            }
            else
            {
                _532 = vec4(0.0);
            }
            _318[_440] = mix(_492, _532, vec4(_375));
            vec4 _569;
            do
            {
                if (_440 == 0)
                {
                    _569 = textureGrad(texture0, _385, _395, _405);
                    break;
                }
                if (_440 == 1)
                {
                    _569 = textureGrad(texture1, _385, _395, _405);
                    break;
                }
                if (_440 == 2)
                {
                    _569 = textureGrad(texture2, _385, _395, _405);
                    break;
                }
                if (_440 == 3)
                {
                    _569 = textureGrad(texture3, _385, _395, _405);
                    break;
                }
                _569 = textureGrad(texture4, _385, _395, _405);
                break;
            } while(false);
            _318[_440].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _569.z));
            vec2 _580 = ((_492.xy * 2.0) - vec2(1.0)) * (_374 * 2.0);
            vec2 _585 = ((_532.xy * 2.0) - vec2(1.0)) * (_375 * 2.0);
            vec3 _598;
            if (_351)
            {
                _598 = vec3(0.0, _585.yx);
            }
            else
            {
                _598 = vec3(_585, 0.0);
            }
            _319[_440] = vec3(_580.x, 0.0, _580.y) + _598;
            float _1333;
            if (_440 == 3)
            {
                float _603 = length(_328);
                float _604 = length(_329);
                float _608 = max(min(_603, _604), max(_603, _604) * 0.300000011920928955078125);
                vec2 _612 = pass_TEXCOORD0.xz - paintSand[0].xy;
                vec3 _636;
                if (paintSand[1].x > 0.0)
                {
                    vec2 _620 = abs(_612 - paintSand[0].zw);
                    _636 = textureLod(texture5, _612 * paintSand[1].x, 0.0).xyz * (1.0 - smoothstep(0.85000002384185791015625, 1.0, max(_620.x, _620.y) / paintSand[1].y));
                }
                else
                {
                    _636 = vec3(0.0);
                }
                float _638 = smoothstep(0.0500000007450580596923828125, 0.60000002384185791015625, _636.x);
                float _640 = (1.0 - _638) * _374;
                vec2 _1045;
                float _1046;
                if (_640 > 0.0)
                {
                    vec3 _1037;
                    do
                    {
                        vec2 _649 = pass_TEXCOORD0.xz * 1.0499999523162841796875;
                        vec2 _650 = floor(_649);
                        ivec2 _651 = ivec2(_650);
                        vec2 _652 = _649 - _650;
                        vec2 _656 = (_652 * _652) * (vec2(3.0) - (_652 * 2.0));
                        uint _667 = ((uint(_651.x) * 73856093u) ^ (uint(_651.y) * 19349663u)) ^ 250478373u;
                        uint _670 = (_667 ^ (_667 >> 15u)) * 2246822519u;
                        uint _673 = (_670 ^ (_670 >> 13u)) * 3266489917u;
                        float _678 = float((_673 ^ (_673 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _679 = _651 + ivec2(1, 0);
                        uint _687 = ((uint(_679.x) * 73856093u) ^ (uint(_679.y) * 19349663u)) ^ 250478373u;
                        uint _690 = (_687 ^ (_687 >> 15u)) * 2246822519u;
                        uint _693 = (_690 ^ (_690 >> 13u)) * 3266489917u;
                        float _698 = float((_693 ^ (_693 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _699 = _651 + ivec2(0, 1);
                        uint _707 = ((uint(_699.x) * 73856093u) ^ (uint(_699.y) * 19349663u)) ^ 250478373u;
                        uint _710 = (_707 ^ (_707 >> 15u)) * 2246822519u;
                        uint _713 = (_710 ^ (_710 >> 13u)) * 3266489917u;
                        float _718 = float((_713 ^ (_713 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _721 = _651 + ivec2(1);
                        uint _729 = ((uint(_721.x) * 73856093u) ^ (uint(_721.y) * 19349663u)) ^ 250478373u;
                        uint _732 = (_729 ^ (_729 >> 15u)) * 2246822519u;
                        uint _735 = (_732 ^ (_732 >> 13u)) * 3266489917u;
                        float _741 = ((_678 - _698) - _718) + (float((_735 ^ (_735 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _742 = _698 - _678;
                        float _743 = _718 - _678;
                        float _750 = _656.x;
                        float _753 = _656.y;
                        float _760 = ((((_678 + (_742 * _750)) + (_743 * _753)) + ((_741 * _750) * _753)) * 2.0) - 1.0;
                        vec2 _764 = pass_TEXCOORD0.xz * 3.099999904632568359375;
                        vec2 _765 = floor(_764);
                        ivec2 _766 = ivec2(_765);
                        vec2 _767 = _764 - _765;
                        vec2 _771 = (_767 * _767) * (vec2(3.0) - (_767 * 2.0));
                        uint _782 = ((uint(_766.x) * 73856093u) ^ (uint(_766.y) * 19349663u)) ^ 417463955u;
                        uint _785 = (_782 ^ (_782 >> 15u)) * 2246822519u;
                        uint _788 = (_785 ^ (_785 >> 13u)) * 3266489917u;
                        float _793 = float((_788 ^ (_788 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _794 = _766 + ivec2(1, 0);
                        uint _802 = ((uint(_794.x) * 73856093u) ^ (uint(_794.y) * 19349663u)) ^ 417463955u;
                        uint _805 = (_802 ^ (_802 >> 15u)) * 2246822519u;
                        uint _808 = (_805 ^ (_805 >> 13u)) * 3266489917u;
                        float _813 = float((_808 ^ (_808 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _814 = _766 + ivec2(0, 1);
                        uint _822 = ((uint(_814.x) * 73856093u) ^ (uint(_814.y) * 19349663u)) ^ 417463955u;
                        uint _825 = (_822 ^ (_822 >> 15u)) * 2246822519u;
                        uint _828 = (_825 ^ (_825 >> 13u)) * 3266489917u;
                        float _833 = float((_828 ^ (_828 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _836 = _766 + ivec2(1);
                        uint _844 = ((uint(_836.x) * 73856093u) ^ (uint(_836.y) * 19349663u)) ^ 417463955u;
                        uint _847 = (_844 ^ (_844 >> 15u)) * 2246822519u;
                        uint _850 = (_847 ^ (_847 >> 13u)) * 3266489917u;
                        float _856 = ((_793 - _813) - _833) + (float((_850 ^ (_850 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _857 = _813 - _793;
                        float _858 = _833 - _793;
                        float _865 = _771.x;
                        float _868 = _771.y;
                        float _875 = ((((_793 + (_857 * _865)) + (_858 * _868)) + ((_856 * _865) * _868)) * 2.0) - 1.0;
                        vec2 _891 = ((paintSand[1].zw * vec2(10.5263156890869140625)) + (vec3((((_652 * 6.0) * (vec2(1.0) - _652)) * (vec2(_742, _743) + (_656.yx * _741))) * 2.0, _760).xy * 1.5750000476837158203125)) + (vec3((((_767 * 6.0) * (vec2(1.0) - _767)) * (vec2(_857, _858) + (_771.yx * _856))) * 2.0, _875).xy * 0.99199998378753662109375);
                        float _896 = abs(dot(_891, _343)) + abs(dot(_891, _345));
                        float _898 = 1.0 - smoothstep(0.25, 0.699999988079071044921875, _896);
                        if (_898 <= 0.0)
                        {
                            _1037 = vec3(0.0, 0.0, 0.4000000059604644775390625);
                            break;
                        }
                        vec2 _902 = pass_TEXCOORD0.xz * 0.800000011920928955078125;
                        vec2 _903 = floor(_902);
                        ivec2 _904 = ivec2(_903);
                        vec2 _905 = _902 - _903;
                        vec2 _909 = (_905 * _905) * (vec2(3.0) - (_905 * 2.0));
                        uint _917 = ((uint(_904.x) * 73856093u) ^ (uint(_904.y) * 19349663u)) ^ 584449537u;
                        uint _920 = (_917 ^ (_917 >> 15u)) * 2246822519u;
                        uint _923 = (_920 ^ (_920 >> 13u)) * 3266489917u;
                        float _928 = float((_923 ^ (_923 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _929 = _904 + ivec2(1, 0);
                        uint _937 = ((uint(_929.x) * 73856093u) ^ (uint(_929.y) * 19349663u)) ^ 584449537u;
                        uint _940 = (_937 ^ (_937 >> 15u)) * 2246822519u;
                        uint _943 = (_940 ^ (_940 >> 13u)) * 3266489917u;
                        float _948 = float((_943 ^ (_943 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _949 = _904 + ivec2(0, 1);
                        uint _957 = ((uint(_949.x) * 73856093u) ^ (uint(_949.y) * 19349663u)) ^ 584449537u;
                        uint _960 = (_957 ^ (_957 >> 15u)) * 2246822519u;
                        uint _963 = (_960 ^ (_960 >> 13u)) * 3266489917u;
                        float _968 = float((_963 ^ (_963 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _971 = _904 + ivec2(1);
                        uint _979 = ((uint(_971.x) * 73856093u) ^ (uint(_971.y) * 19349663u)) ^ 584449537u;
                        uint _982 = (_979 ^ (_979 >> 15u)) * 2246822519u;
                        uint _985 = (_982 ^ (_982 >> 13u)) * 3266489917u;
                        float _993 = _909.x;
                        float _997 = _909.y;
                        float _1009 = 0.4000000059604644775390625 + (0.60000002384185791015625 * clamp(((((((_928 + ((_948 - _928) * _993)) + ((_968 - _928) * _997)) + (((((_928 - _948) - _968) + (float((_985 ^ (_985 >> 16u)) >> 8u) * 5.9604644775390625e-08)) * _993) * _997)) * 2.0) - 1.0) * 0.89999997615814208984375) + 0.550000011920928955078125, 0.0, 1.0));
                        float _1010 = fract(((dot(pass_TEXCOORD0.xz, paintSand[1].zw) * 10.5263156890869140625) + (_760 * 1.5)) + (_875 * 0.319999992847442626953125));
                        float _1012 = clamp(_1010 * 1.470588207244873046875, 0.0, 1.0);
                        float _1017 = max(0.0500000007450580596923828125, _896 * 0.5);
                        float _1020 = smoothstep(0.680000007152557373046875 - _1017, 0.680000007152557373046875 + _1017, _1010);
                        float _1022 = 1.0 - clamp((_1010 - 0.680000007152557373046875) * 3.125, 0.0, 1.0);
                        vec2 _1031 = _891 * (((mix(_1012 * 2.94117641448974609375, _1022 * (-6.25), _1020) * 0.0089999996125698089599609375) * _1009) * _898);
                        _1037 = vec3(_1031, mix(0.4000000059604644775390625, mix(_1012 * _1012, _1022 * _1022, _1020), _1009 * _898));
                        break;
                    } while(false);
                    vec3 _1038 = _1037 * _640;
                    _1045 = _1038.xy;
                    _1046 = 1.0 + ((_1038.z - (0.4000000059604644775390625 * _640)) * 0.119999997317790985107421875);
                }
                else
                {
                    _1045 = vec2(0.0);
                    _1046 = 1.0;
                }
                float _1050 = (_638 * mix(0.25, 1.0, _636.y)) * _373;
                float _1053 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _608 * 33.33333587646484375);
                vec3 _1174;
                if (_1053 > 0.0)
                {
                    vec2 _1058 = pass_TEXCOORD0.xz * vec2(33.33333587646484375);
                    vec2 _1059 = floor(_1058);
                    ivec2 _1060 = ivec2(_1059);
                    vec2 _1061 = _1058 - _1059;
                    vec2 _1065 = (_1061 * _1061) * (vec2(3.0) - (_1061 * 2.0));
                    uint _1076 = ((uint(_1060.x) * 73856093u) ^ (uint(_1060.y) * 19349663u)) ^ 918420701u;
                    uint _1079 = (_1076 ^ (_1076 >> 15u)) * 2246822519u;
                    uint _1082 = (_1079 ^ (_1079 >> 13u)) * 3266489917u;
                    float _1087 = float((_1082 ^ (_1082 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1088 = _1060 + ivec2(1, 0);
                    uint _1096 = ((uint(_1088.x) * 73856093u) ^ (uint(_1088.y) * 19349663u)) ^ 918420701u;
                    uint _1099 = (_1096 ^ (_1096 >> 15u)) * 2246822519u;
                    uint _1102 = (_1099 ^ (_1099 >> 13u)) * 3266489917u;
                    float _1107 = float((_1102 ^ (_1102 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1108 = _1060 + ivec2(0, 1);
                    uint _1116 = ((uint(_1108.x) * 73856093u) ^ (uint(_1108.y) * 19349663u)) ^ 918420701u;
                    uint _1119 = (_1116 ^ (_1116 >> 15u)) * 2246822519u;
                    uint _1122 = (_1119 ^ (_1119 >> 13u)) * 3266489917u;
                    float _1127 = float((_1122 ^ (_1122 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1130 = _1060 + ivec2(1);
                    uint _1138 = ((uint(_1130.x) * 73856093u) ^ (uint(_1130.y) * 19349663u)) ^ 918420701u;
                    uint _1141 = (_1138 ^ (_1138 >> 15u)) * 2246822519u;
                    uint _1144 = (_1141 ^ (_1141 >> 13u)) * 3266489917u;
                    float _1150 = ((_1087 - _1107) - _1127) + (float((_1144 ^ (_1144 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1151 = _1107 - _1087;
                    float _1152 = _1127 - _1087;
                    float _1159 = _1065.x;
                    float _1162 = _1065.y;
                    _1174 = vec3((((_1061 * 6.0) * (vec2(1.0) - _1061)) * (vec2(_1151, _1152) + (_1065.yx * _1150))) * 2.0, ((((_1087 + (_1151 * _1159)) + (_1152 * _1162)) + ((_1150 * _1159) * _1162)) * 2.0) - 1.0) * _1053;
                }
                else
                {
                    _1174 = vec3(0.0);
                }
                float _1181 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _608 * 249.9999847412109375);
                vec3 _1302;
                if (_1181 > 0.0)
                {
                    vec2 _1186 = pass_TEXCOORD0.xz * vec2(249.9999847412109375);
                    vec2 _1187 = floor(_1186);
                    ivec2 _1188 = ivec2(_1187);
                    vec2 _1189 = _1186 - _1187;
                    vec2 _1193 = (_1189 * _1189) * (vec2(3.0) - (_1189 * 2.0));
                    uint _1204 = ((uint(_1188.x) * 73856093u) ^ (uint(_1188.y) * 19349663u)) ^ 1419377447u;
                    uint _1207 = (_1204 ^ (_1204 >> 15u)) * 2246822519u;
                    uint _1210 = (_1207 ^ (_1207 >> 13u)) * 3266489917u;
                    float _1215 = float((_1210 ^ (_1210 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1216 = _1188 + ivec2(1, 0);
                    uint _1224 = ((uint(_1216.x) * 73856093u) ^ (uint(_1216.y) * 19349663u)) ^ 1419377447u;
                    uint _1227 = (_1224 ^ (_1224 >> 15u)) * 2246822519u;
                    uint _1230 = (_1227 ^ (_1227 >> 13u)) * 3266489917u;
                    float _1235 = float((_1230 ^ (_1230 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1236 = _1188 + ivec2(0, 1);
                    uint _1244 = ((uint(_1236.x) * 73856093u) ^ (uint(_1236.y) * 19349663u)) ^ 1419377447u;
                    uint _1247 = (_1244 ^ (_1244 >> 15u)) * 2246822519u;
                    uint _1250 = (_1247 ^ (_1247 >> 13u)) * 3266489917u;
                    float _1255 = float((_1250 ^ (_1250 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1258 = _1188 + ivec2(1);
                    uint _1266 = ((uint(_1258.x) * 73856093u) ^ (uint(_1258.y) * 19349663u)) ^ 1419377447u;
                    uint _1269 = (_1266 ^ (_1266 >> 15u)) * 2246822519u;
                    uint _1272 = (_1269 ^ (_1269 >> 13u)) * 3266489917u;
                    float _1278 = ((_1215 - _1235) - _1255) + (float((_1272 ^ (_1272 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1279 = _1235 - _1215;
                    float _1280 = _1255 - _1215;
                    float _1287 = _1193.x;
                    float _1290 = _1193.y;
                    _1302 = vec3((((_1189 * 6.0) * (vec2(1.0) - _1189)) * (vec2(_1279, _1280) + (_1193.yx * _1278))) * 2.0, ((((_1215 + (_1279 * _1287)) + (_1280 * _1290)) + ((_1278 * _1287) * _1290)) * 2.0) - 1.0) * _1181;
                }
                else
                {
                    _1302 = vec3(0.0);
                }
                vec2 _1305 = (_1045 + (_1174.xy * mix(0.02999999932944774627685546875, 0.119999997317790985107421875, _1050))) + (_1302.xy * 0.100000001490116119384765625);
                float _1316 = smoothstep(0.0500000007450580596923828125, 0.75, _636.y + ((_1174.z * 0.1500000059604644775390625) * _636.y));
                _320[_440] = (mix(vec3(1.0), vec3(0.4699999988079071044921875, 0.439999997615814208984375, 0.4199999868869781494140625), vec3(_1316)) * (_1046 + ((_1302.z * 0.0500000007450580596923828125) + (_1174.z * mix(0.014999999664723873138427734375, 0.0500000007450580596923828125, _1050))))) * mix(1.0, 0.87999999523162841796875, _636.z);
                _319[_440] += (vec3(_1305.x, 0.0, _1305.y) * (1.0 - (0.800000011920928955078125 * _636.z)));
                _1333 = mix(mix(paintLayers[3].w, 0.62000000476837158203125, _1316), 0.119999997317790985107421875, _636.z);
            }
            else
            {
                _1333 = _435;
            }
            _436 = _1333;
            _439 = max(_438, _318[_440].w + (_317[_440] * 1.60000002384185791015625));
        }
        else
        {
            _436 = _435;
            _439 = _438;
        }
    }
    vec2 _1341;
    vec3 _1344;
    vec3 _1346;
    float _1348;
    _1341 = vec2(0.0);
    _1344 = vec3(0.0);
    _1346 = vec3(0.0);
    _1348 = 0.0;
    vec2 _1342;
    vec3 _1345;
    vec3 _1347;
    float _1349;
    for (int _1350 = 0; _1350 < 5; _1341 = _1342, _1344 = _1345, _1346 = _1347, _1348 = _1349, _1350++)
    {
        float _1369;
        if (_317[_1350] > 0.0040000001899898052215576171875)
        {
            _1369 = max(((_318[_1350].w + (_317[_1350] * 1.60000002384185791015625)) - _438) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _1369 = 0.0;
        }
        _1345 = _1344 + ((paintLayers[_1350].xyz * _320[_1350]) * ((_318[_1350].z * 2.0) * _1369));
        _1347 = _1346 + (_319[_1350] * _1369);
        float _1390;
        if (_1350 == 3)
        {
            _1390 = _435;
        }
        else
        {
            _1390 = paintLayers[_1350].w;
        }
        _1342 = _1341 + (vec2(_1390, _318[_1350].w) * _1369);
        _1349 = _1348 + _1369;
    }
    float _1395 = max(_1348, 9.9999997473787516355514526367188e-05);
    float _1398 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _1399 = vec3(_1395);
    float _1401 = 1.0 - _1398;
    vec3 _1404 = normalize(_327 - ((_1346 / _1399) * _1401));
    float _1407 = mix(_1341.x / _1395, 1.0, _1398);
    float _1422;
    if (_317[0] > 0.0040000001899898052215576171875)
    {
        _1422 = 0.5 + _318[0].z;
    }
    else
    {
        _1422 = 1.0;
    }
    vec3 _1424;
    _1424 = vec3(0.0);
    for (int _1427 = 0; _1427 < 5; )
    {
        _1424 += (max((pow(max(paintLayers[_1427].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _317[_1427]);
        _1427++;
        continue;
    }
    vec3 _1452 = clamp((pass_TEXCOORD2.xyz - (_1424 * _1401)) / vec3(max(_1398, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _1460 = mix(_1344 / _1399, (_1452 * ((_1452 * ((_1452 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _1422, vec3(_1398));
    vec3 _1466 = normalize(viewPos - pass_TEXCOORD0);
    float _1479;
    if ((surfaceMaps & 1) != 0)
    {
        _1479 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _1479 = surfaceNumbers.x;
    }
    vec3 _1527;
    float _1528;
    if (surfaceWetness > 0.0)
    {
        vec3 _1485 = pass_TEXCOORD0 * 9.0;
        float _1486 = _1485.x;
        float _1487 = _1485.z;
        float _1495 = _1485.y;
        float _1520 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_1486 + (2.099999904632568359375 * sin(_1487 * 0.699999988079071044921875))) + sin((_1487 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_1486 * 0.800000011920928955078125) + _1495)))) + (0.5 * sin(((_1486 + _1487) * 2.900000095367431640625) + (_1495 * 2.0)))) * 0.01200000010430812835693359375)));
        _1527 = _1460 * mix(1.0, 0.5, _1520 * (1.0 - _1479));
        _1528 = mix(_1407, min(_1407, 0.180000007152557373046875), _1520);
    }
    else
    {
        _1527 = _1460;
        _1528 = _1407;
    }
    float _1529 = clamp(_1528, 0.07999999821186065673828125, 1.0);
    vec3 _1530 = dFdx(_1404);
    vec3 _1531 = dFdy(_1404);
    float _1536 = _1529 * _1529;
    float _1542 = sqrt(sqrt(clamp((_1536 * _1536) + min(0.25 * (dot(_1530, _1530) + dot(_1531, _1531)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1544 = _1527 * (1.0 - _1479);
    vec3 _1552 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1527, vec3(_1479)) * _1401;
    vec3 _1557 = normalize(sunDirection);
    float _1558 = _1542 * _1542;
    float _1559 = max(_1558, 0.02999999932944774627685546875);
    vec3 _1560 = _1404 * _1404;
    float _1566 = _1560.x;
    float _1573 = _1560.y;
    float _1581 = _1560.z;
    vec3 _1584 = (((ambientCube[int(_1404.x < 0.0)] * _1566) + (ambientCube[(_1404.y < 0.0) ? 3 : 2] * _1573)) + (ambientCube[(_1404.z < 0.0) ? 5 : 4] * _1581)).xyz;
    float _1629;
    vec3 _1630;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1593 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1598 = _327 * _327;
        vec3 _1623 = ((_1593 * _1593) * bakedRange) * clamp(_1584 / max((((ambientCube[int(_347 < 0.0)] * _1598.x) + (ambientCube[(_373 < 0.0) ? 3 : 2] * _1598.y)) + (ambientCube[(_349 < 0.0) ? 5 : 4] * _1598.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1629 = clamp(dot(_1623, vec3(0.333000004291534423828125)) / max(dot(_1584, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1630 = _1623;
    }
    else
    {
        _1629 = 1.0;
        _1630 = _1584;
    }
    vec3 _1639 = -_1404;
    vec3 _1660 = (((ambientCube[int(_1639.x < 0.0)] * _1566) + (ambientCube[(_1639.y < 0.0) ? 3 : 2] * _1573)) + (ambientCube[(_1639.z < 0.0) ? 5 : 4] * _1581)).xyz;
    vec3 _1667 = reflect(-_1466, _1404);
    vec4 _1669 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1542) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1670 = _1669.x;
    vec2 _1680 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1670 * _1670, exp2((-9.27999973297119140625) * max(dot(_1404, _1466), 0.001000000047497451305389404296875))) * _1670) + _1669.y)) + _1669.zw;
    float _1691;
    _1691 = 0.0;
    float _1692;
    int _1694 = 0;
    for (;;)
    {
        bool _1704;
        if (_1694 < 16)
        {
            _1704 = _1694 < capsuleCount;
        }
        else
        {
            _1704 = false;
        }
        if (_1704)
        {
            vec3 _1709 = capsuleBodies[_1694].xyz - pass_TEXCOORD0;
            if (dot(_1709, _1709) > (capsuleBodies[_1694].w * capsuleBodies[_1694].w))
            {
                _1692 = _1691;
                int _1695 = _1694 + 1;
                _1691 = _1692;
                _1694 = _1695;
                continue;
            }
            int _1719 = int(capsuleParts[_1694].x);
            int _1722 = int(capsuleParts[_1694].y);
            float _1724;
            _1724 = _1691;
            float _1725;
            int _1727 = _1719;
            for (;;)
            {
                bool _1736;
                if (_1727 < (_1719 + _1722))
                {
                    _1736 = _1727 < 96;
                }
                else
                {
                    _1736 = false;
                }
                if (_1736)
                {
                    vec3 _1746 = ((capsuleFrom[_1727].xyz + capsuleTo[_1727].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1746, _1746) < (capsuleTo[_1727].w * capsuleTo[_1727].w))
                    {
                        vec3 _1755 = capsuleFrom[_1727].xyz - pass_TEXCOORD0;
                        vec3 _1756 = capsuleTo[_1727].xyz - pass_TEXCOORD0;
                        vec3 _1757 = _1756 - _1755;
                        float _1759 = max(dot(_1757, _1757), 9.9999999392252902907785028219223e-09);
                        float _1762 = (-dot(_1755, _1757)) / _1759;
                        vec3 _1765 = _1755 + (_1757 * clamp(_1762, 0.0, 1.0));
                        float _1767 = max(length(_1765), capsuleFrom[_1727].w);
                        float _1772 = inversesqrt(_1759);
                        vec3 _1773 = _1757 * _1772;
                        float _1775 = max(length(_1755), capsuleFrom[_1727].w);
                        float _1777 = max(length(_1756), capsuleFrom[_1727].w);
                        float _1803 = capsuleTo[_1727].w - ((0.5 * _1759) * _1772);
                        _1725 = _1724 + ((clamp((((dot(_1404, _1755) / _1775) + (dot(_1404, _1756) / _1777)) + ((2.0 * dot(_1404, _1765)) / _1767)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1767) * _1767) / max(_1803 * _1803, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1727].w * capsuleFrom[_1727].w) / (_1767 * _1767)) + (((0.6366198062896728515625 * capsuleFrom[_1727].w) / max(length(_1755 + (_1757 * _1762)), capsuleFrom[_1727].w)) * abs((dot(_1756, _1773) / _1777) - (dot(_1755, _1773) / _1775)))));
                    }
                    else
                    {
                        _1725 = _1724;
                    }
                    _1724 = _1725;
                    _1727++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1692 = _1724;
            int _1695 = _1694 + 1;
            _1691 = _1692;
            _1694 = _1695;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1817 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _1341.y / _1395)), 1.0, _1398) * exp(-_1691);
    vec3 _2016;
    do
    {
        vec3 _1963;
        bool _1964;
        int _1822 = 0;
        for (;;)
        {
            bool _1833;
            if (_1822 < 4)
            {
                _1833 = _1822 < roomCount;
            }
            else
            {
                _1833 = false;
            }
            if (_1833)
            {
                bool _1849;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1822].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1849 = all(lessThan(pass_TEXCOORD0, roomHigh[_1822].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1849 = false;
                }
                if (_1849)
                {
                    float _1856 = _1667.x;
                    float _1863;
                    if (_1856 < 0.0)
                    {
                        _1863 = min(_1856, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1863 = max(_1856, 9.9999997473787516355514526367188e-06);
                    }
                    float _1864 = _1667.y;
                    float _1871;
                    if (_1864 < 0.0)
                    {
                        _1871 = min(_1864, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1871 = max(_1864, 9.9999997473787516355514526367188e-06);
                    }
                    float _1872 = _1667.z;
                    float _1879;
                    if (_1872 < 0.0)
                    {
                        _1879 = min(_1872, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1879 = max(_1872, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1880 = vec3(_1863, _1871, _1879);
                    vec3 _1888 = max((roomLow[_1822].xyz - pass_TEXCOORD0) / _1880, (roomHigh[_1822].xyz - pass_TEXCOORD0) / _1880);
                    vec3 _1901 = normalize((pass_TEXCOORD0 + (_1880 * max(min(_1888.x, min(_1888.y, _1888.z)), 0.0))) - roomPlace[_1822].xyz);
                    float _1905 = exp2(-floor((clamp((_1542 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1911 = reflectionSize * _1905;
                    vec3 _1921 = _1901 / vec3((abs(_1901.x) + abs(_1901.y)) + abs(_1901.z));
                    vec2 _1939;
                    if (_1921.y >= 0.0)
                    {
                        _1939 = _1921.xz;
                    }
                    else
                    {
                        _1939 = (vec2(1.0) - abs(_1921.zx)) * vec2((_1921.x < 0.0) ? (-1.0) : 1.0, (_1921.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1963 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1905), float(_1822)) + ((((((_1939 * 0.5) + vec2(0.5)) * (_1911 - 2.0)) + vec2(1.0)) / vec2(_1911)) * _1905)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1629, clamp(_1542 * 2.0, 0.0, 1.0));
                    _1964 = true;
                    break;
                }
                _1822++;
                continue;
            }
            else
            {
                _1963 = _291;
                _1964 = false;
                break;
            }
        }
        if (_1964)
        {
            _2016 = _1963;
            break;
        }
        vec3 _2014;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1973 = _1667 * _1667;
                _2014 = (((ambientCube[int(_1667.x < 0.0)] * _1973.x) + (ambientCube[(_1667.y < 0.0) ? 3 : 2] * _1973.y)) + (ambientCube[(_1667.z < 0.0) ? 5 : 4] * _1973.z)).xyz;
                break;
            }
            float _2002 = _1667.y;
            _2014 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_2002, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1558, 0.0199999995529651641845703125 + _1558, _2002)));
            break;
        } while(false);
        _2016 = _2014 * _1629;
        break;
    } while(false);
    vec3 _2019 = ((((_1630 * (1.0 + (surfaceMoreSky + (_1398 * paintLook.z)))) + (_1660 * (_1398 * paintLook.w))) * _1544) + (_2016 * ((_1552 * _1680.x) + vec3(_1680.y * clamp(50.0 * _1552.y, 0.0, 1.0))))) * _1817;
    vec3 _2029;
    if (surfaceGlow.w > 0.0)
    {
        _2029 = _2019 + (((_1660 * surfaceGlow.w) * _1544) * _1817);
    }
    else
    {
        _2029 = _2019;
    }
    vec3 _2533;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _2044;
        int _2048;
        float _2278;
        do
        {
            _2044 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _2045 = dFdx(_2044);
            vec3 _2046 = dFdy(_2044);
            _2048 = shadowsEnabled;
            if (_2048 == 0)
            {
                _2278 = 0.0;
                break;
            }
            float _2052 = dot(_327, _1557);
            if (_2052 <= 0.0)
            {
                _2278 = 1.0;
                break;
            }
            if (_2044.z > 1.0)
            {
                _2278 = 0.0;
                break;
            }
            float _2063 = 1.0 - (32.0 * shadowTexel);
            vec2 _2067 = _2044.xy - vec2(0.5);
            vec2 _2072 = abs((_2067 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _2076 = max(_2072.x, _2072.y) * 2.0;
            bool _2083;
            if (_2076 >= _2063)
            {
                _2083 = shadowCount > 1;
            }
            else
            {
                _2083 = false;
            }
            int _2084 = int(_2083);
            bool _2085 = false;
            bool _2086 = true;
            float _2102;
            if (!_2083)
            {
                _2102 = _2076;
            }
            else
            {
                vec2 _2097 = abs((_2067 * shadowAreas[1].x) + shadowAreas[1].yz);
                _2102 = max(_2097.x, _2097.y) * 2.0;
            }
            if (_2102 >= _2063)
            {
                _2278 = 0.0;
                break;
            }
            float _2110 = sqrt(1.0 - min(_2052 * _2052, 1.0)) / _2052;
            float _2111 = _2045.x;
            float _2112 = _2046.y;
            float _2114 = _2045.y;
            float _2115 = _2046.x;
            float _2118 = _2045.z;
            float _2120 = _2046.z;
            vec3 _2153 = vec3(_2045.xy * shadowAreas[_2084].x, _2118);
            vec3 _2158 = vec3(_2046.xy * shadowAreas[_2084].x, _2120);
            int _2161 = 0;
            int _2162 = 0;
            float _2168 = shadowTexel * 0.75;
            float _2169 = _2044.z - ((shadowTexelDepth / shadowAreas[_2084].x) * (1.0 + (2.5 * min(max(_2110, min(((length(vec2((_2118 * _2112) - (_2114 * _2120), (_2111 * _2120) - (_2118 * _2115))) / max(abs((_2111 * _2112) - (_2114 * _2115)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_2110 * 1.5) + 1.0)), 5.0))));
            vec2 _2175 = abs(_2153.xy) + abs(_2158.xy);
            float _2179 = max(max(_2175.x, _2175.y), 1.0000000116860974230803549289703e-07);
            float _2182 = min(1.0, (10.0 * shadowTexel) / _2179);
            float _2183 = 0.560000002384185791015625 * _2182;
            vec3 _2184 = _2153 * _2183;
            float _2185 = 0.189999997615814208984375 * _2182;
            vec3 _2186 = _2153 * _2185;
            vec3 _2187 = _2158 * _2183;
            vec3 _2188 = _2158 * _2185;
            float _2190 = shadowTexel * (-0.75);
            vec3 _2192 = (_2186 + _2187) + vec3(_2190, _2190, 0.0);
            vec2 _2196 = vec2(float(_2084 - 2 * (_2084 / 2)), 0.0) + vec3(((_2067 * shadowAreas[_2084].x) + vec2(0.5)) + shadowAreas[_2084].yz, _2169).xy;
            vec3 _2209 = (_2184 - _2188) + vec3(_2168, _2190, 0.0);
            vec3 _2223 = (_2188 - _2184) + vec3(_2190, _2168, 0.0);
            vec3 _2237 = (vec3(_2168, _2168, 0.0) - _2186) - _2187;
            float _2250 = 2.5 * shadowTexel;
            float _2261 = clamp(((((((textureLod(shadowMap, vec3((_2196 + _2192.xy) * shadowSpace, _2169 + min(_2192.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2196 + _2209.xy) * shadowSpace, _2169 + min(_2209.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2196 + _2223.xy) * shadowSpace, _2169 + min(_2223.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2196 + _2237.xy) * shadowSpace, _2169 + min(_2237.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2250 / clamp(1.5 * _2179, shadowTexel * 0.3125, _2250), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _2262 = 2;
            int _2263 = 1;
            float _2277;
            if ((_2083 ? 2 : 1) < shadowCount)
            {
                _2277 = 1.0 - _2261;
            }
            else
            {
                _2277 = (1.0 - _2261) * clamp((_2063 - _2102) * 8.3333339691162109375, 0.0, 1.0);
            }
            _2278 = _2277;
            break;
        } while(false);
        float _2283 = max(min(0.20000000298023223876953125, _1557.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _2290 = (1.0 - _2278) * (smoothstep(0.0, _2283, dot(_327, _1557)) * smoothstep(0.0, _2283 * 0.5, dot(normalize(_337), _1557)));
        bool _2297;
        if (_2048 != 0)
        {
            _2297 = shadowCount == 0;
        }
        else
        {
            _2297 = true;
        }
        bool _2303;
        if (!_2297)
        {
            _2303 = _2044.z > 1.0;
        }
        else
        {
            _2303 = true;
        }
        bool _2328;
        if (!_2303)
        {
            int _2309 = shadowCount - 1;
            vec2 _2318 = abs(((_2044.xy - vec2(0.5)) * shadowAreas[_2309].x) + shadowAreas[_2309].yz);
            _2328 = (max(_2318.x, _2318.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _2328 = true;
        }
        float _2452;
        if (_2328)
        {
            float _2334 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2336;
            _2336 = 1.0;
            float _2337;
            int _2339 = 0;
            for (;;)
            {
                bool _2349;
                if (_2339 < 16)
                {
                    _2349 = _2339 < capsuleCount;
                }
                else
                {
                    _2349 = false;
                }
                if (_2349)
                {
                    vec3 _2354 = capsuleBodies[_2339].xyz - pass_TEXCOORD0;
                    vec3 _2358 = _2354 - (_1557 * clamp(dot(_2354, _1557), 0.0, 10000.0));
                    if (dot(_2358, _2358) > (capsuleParts[_2339].z * capsuleParts[_2339].z))
                    {
                        _2337 = _2336;
                        int _2340 = _2339 + 1;
                        _2336 = _2337;
                        _2339 = _2340;
                        continue;
                    }
                    int _2368 = int(capsuleParts[_2339].x);
                    int _2371 = int(capsuleParts[_2339].y);
                    float _2373;
                    _2373 = _2336;
                    float _2374;
                    int _2376 = _2368;
                    for (;;)
                    {
                        bool _2385;
                        if (_2376 < (_2368 + _2371))
                        {
                            _2385 = _2376 < 96;
                        }
                        else
                        {
                            _2385 = false;
                        }
                        if (_2385)
                        {
                            float _2450;
                            do
                            {
                                vec3 _2393 = capsuleFrom[_2376].xyz - pass_TEXCOORD0;
                                vec3 _2397 = capsuleTo[_2376].xyz - capsuleFrom[_2376].xyz;
                                float _2399 = max(dot(_2397, _2397), 9.9999999392252902907785028219223e-09);
                                float _2400 = dot(_1557, _2397);
                                float _2402 = dot(_2397, _2393);
                                float _2404 = _2399 - (_2400 * _2400);
                                vec3 _2409 = _2393 + (_2397 * clamp((-_2402) / _2399, 0.0, 1.0));
                                if (dot(_2409, _2409) < ((2.25 * capsuleFrom[_2376].w) * capsuleFrom[_2376].w))
                                {
                                    _2450 = 1.0;
                                    break;
                                }
                                float _2425;
                                if (_2404 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2425 = clamp(((dot(_1557, _2393) * _2399) - (_2400 * _2402)) / _2404, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2425 = 0.0;
                                }
                                vec3 _2431 = _2393 + (_2397 * clamp(((_2400 * _2425) - _2402) / _2399, 0.0, 1.0));
                                float _2433 = clamp(dot(_1557, _2431), 0.0, 10000.0);
                                float _2434 = max(_2433, capsuleFrom[_2376].w);
                                float _2438 = length(_2431 - (_1557 * _2433)) / _2434;
                                float _2439 = capsuleFrom[_2376].w / _2434;
                                _2450 = 1.0 - clamp((min(_2438 + _2439, _2334) - max(_2438 - _2439, -_2334)) / (2.0 * _2334), 0.0, 1.0);
                                break;
                            } while(false);
                            _2374 = _2373 * _2450;
                            _2373 = _2374;
                            _2376++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2337 = _2373;
                    int _2340 = _2339 + 1;
                    _2336 = _2337;
                    _2339 = _2340;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2452 = _2290 * _2336;
        }
        else
        {
            _2452 = _2290;
        }
        float _2453 = dot(_1404, _1557);
        vec3 _2456 = normalize(_1557 + _1466);
        vec3 _2457 = cross(_1404, _2456);
        float _2459 = clamp(dot(_1557, _2456), 0.0, 1.0);
        float _2462 = clamp(dot(_1404, _2456), 0.0, 1.0) * _1559;
        float _2466 = _1559 / (dot(_2457, _2457) + (_2462 * _2462));
        float _2529;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2529 = 1.0;
                break;
            }
            vec2 _2506 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2508 = abs(_2506 - vec2(0.5));
            _2529 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2506, 0.0).x, clamp((0.5 - max(_2508.x, _2508.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2533 = _2029 + ((((sunColor * clamp(_2453, 0.0, 1.0)) * (_1544 + (_1552 * min((_2466 * _2466) / (max(_2459 * _2459, 0.100000001490116119384765625) * ((_1559 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1544) * (surfaceGlow.w * clamp(-_2453, 0.0, 1.0)))) * (_2452 * _2529));
    }
    else
    {
        _2533 = _2029;
    }
    vec3 _2535;
    _2535 = _2533;
    vec3 _2536;
    int _2538 = 0;
    for (;;)
    {
        bool _2548;
        if (_2538 < 32)
        {
            _2548 = _2538 < lightCount;
        }
        else
        {
            _2548 = false;
        }
        if (_2548)
        {
            vec3 _2553 = lightPlace[_2538].xyz - pass_TEXCOORD0;
            float _2554 = dot(_2553, _2553);
            float _2557 = lightPlace[_2538].w * lightPlace[_2538].w;
            if (_2554 < _2557)
            {
                int _2569 = int(lightColor[_2538].w) & 3;
                vec3 _2582;
                if (_2569 >= 2)
                {
                    _2582 = _2553 + (lightSide[_2538].xyz * clamp((-dot(_2553, lightSide[_2538].xyz)) / max(dot(lightSide[_2538].xyz, lightSide[_2538].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2582 = _2553;
                }
                float _2583 = dot(_2582, _2582);
                vec3 _2586 = _2582 * inversesqrt(max(_2583, 9.9999999747524270787835121154785e-07));
                float _2587 = _2554 / _2557;
                float _2590 = clamp(1.0 - (_2587 * _2587), 0.0, 1.0);
                float _2596 = (_2590 * _2590) / max(_2583, max(lightAim[_2538].w * lightAim[_2538].w, 0.00999999977648258209228515625));
                float _2620;
                if (_2569 == 1)
                {
                    float _2608 = clamp((dot(-_2586, lightAim[_2538].xyz) - lightSide[_2538].x) * lightSide[_2538].y, 0.0, 1.0);
                    _2620 = _2596 * (_2608 * _2608);
                }
                else
                {
                    float _2619;
                    if (_2569 == 2)
                    {
                        _2619 = _2596 * clamp(-dot(_2586, lightAim[_2538].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2619 = _2596;
                    }
                    _2620 = _2619;
                }
                bvec3 _2629 = bvec3((int(lightColor[_2538].w) & 64) != 0);
                vec3 _2634 = normalize(_2586 + _1466);
                vec3 _2635 = cross(_1404, _2634);
                float _2637 = clamp(dot(_2586, _2634), 0.0, 1.0);
                float _2640 = clamp(dot(_1404, _2634), 0.0, 1.0) * _1559;
                float _2644 = _1559 / (dot(_2635, _2635) + (_2640 * _2640));
                vec3 _2656 = (min(lightColor[_2538].xyz * _2620, vec3(1000.0)) * clamp(dot(_1404, _2586), 0.0, 1.0)) * (vec3(_2629.x ? vec3(0.0).x : _1544.x, _2629.y ? vec3(0.0).y : _1544.y, _2629.z ? vec3(0.0).z : _1544.z) + (_1552 * min((_2644 * _2644) / (max(_2637 * _2637, 0.100000001490116119384765625) * ((_1559 * 4.0) + 2.0)), 64.0)));
                bool _2662;
                if (lightColor[_2538].w >= 128.0)
                {
                    _2662 = any(greaterThan(_2656, vec3(0.0)));
                }
                else
                {
                    _2662 = false;
                }
                vec3 _2791;
                if (_2662)
                {
                    float _2666 = max(length(_2553), 0.001000000047497451305389404296875);
                    vec3 _2668 = _2553 / vec3(_2666);
                    float _2673 = max(max(lightAim[_2538].w, 0.0199999995529651641845703125) / _2666, 0.00200000009499490261077880859375);
                    float _2675;
                    _2675 = 1.0;
                    float _2676;
                    int _2678 = 0;
                    for (;;)
                    {
                        bool _2688;
                        if (_2678 < 16)
                        {
                            _2688 = _2678 < capsuleCount;
                        }
                        else
                        {
                            _2688 = false;
                        }
                        if (_2688)
                        {
                            vec3 _2693 = capsuleBodies[_2678].xyz - pass_TEXCOORD0;
                            vec3 _2697 = _2693 - (_2668 * clamp(dot(_2693, _2668), 0.0, _2666));
                            if (dot(_2697, _2697) > (capsuleParts[_2678].z * capsuleParts[_2678].z))
                            {
                                _2676 = _2675;
                                int _2679 = _2678 + 1;
                                _2675 = _2676;
                                _2678 = _2679;
                                continue;
                            }
                            int _2707 = int(capsuleParts[_2678].x);
                            int _2710 = int(capsuleParts[_2678].y);
                            float _2712;
                            _2712 = _2675;
                            float _2713;
                            int _2715 = _2707;
                            for (;;)
                            {
                                bool _2724;
                                if (_2715 < (_2707 + _2710))
                                {
                                    _2724 = _2715 < 96;
                                }
                                else
                                {
                                    _2724 = false;
                                }
                                if (_2724)
                                {
                                    float _2789;
                                    do
                                    {
                                        vec3 _2732 = capsuleFrom[_2715].xyz - pass_TEXCOORD0;
                                        vec3 _2736 = capsuleTo[_2715].xyz - capsuleFrom[_2715].xyz;
                                        float _2738 = max(dot(_2736, _2736), 9.9999999392252902907785028219223e-09);
                                        float _2739 = dot(_2668, _2736);
                                        float _2741 = dot(_2736, _2732);
                                        float _2743 = _2738 - (_2739 * _2739);
                                        vec3 _2748 = _2732 + (_2736 * clamp((-_2741) / _2738, 0.0, 1.0));
                                        if (dot(_2748, _2748) < ((2.25 * capsuleFrom[_2715].w) * capsuleFrom[_2715].w))
                                        {
                                            _2789 = 1.0;
                                            break;
                                        }
                                        float _2764;
                                        if (_2743 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2764 = clamp(((dot(_2668, _2732) * _2738) - (_2739 * _2741)) / _2743, 0.0, _2666);
                                        }
                                        else
                                        {
                                            _2764 = 0.0;
                                        }
                                        vec3 _2770 = _2732 + (_2736 * clamp(((_2739 * _2764) - _2741) / _2738, 0.0, 1.0));
                                        float _2772 = clamp(dot(_2668, _2770), 0.0, _2666);
                                        float _2773 = max(_2772, capsuleFrom[_2715].w);
                                        float _2777 = length(_2770 - (_2668 * _2772)) / _2773;
                                        float _2778 = capsuleFrom[_2715].w / _2773;
                                        _2789 = 1.0 - clamp((min(_2777 + _2778, _2673) - max(_2777 - _2778, -_2673)) / (2.0 * _2673), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2713 = _2712 * _2789;
                                    _2712 = _2713;
                                    _2715++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _2676 = _2712;
                            int _2679 = _2678 + 1;
                            _2675 = _2676;
                            _2678 = _2679;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2791 = _2656 * _2675;
                }
                else
                {
                    _2791 = _2656;
                }
                _2536 = _2535 + _2791;
            }
            else
            {
                _2536 = _2535;
            }
            _2535 = _2536;
            _2538++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2811;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2804 = texture(texture5, pass_TEXCOORD1).xyz;
        _2811 = surfaceGlow.xyz * (_2804 * ((_2804 * ((_2804 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2811 = surfaceGlow.xyz;
    }
    vec3 _2815 = (_2535 + _2811) * exposure;
    vec3 _2888;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2888 = _2815;
            break;
        }
        vec3 _2823 = pass_TEXCOORD0 - viewPos;
        float _2825 = max(length(_2823), 0.001000000047497451305389404296875);
        float _2827 = dot(_2823, sunDirection) / _2825;
        float _2830 = airAhead * airAhead;
        float _2836 = inversesqrt(max((1.0 + _2830) - ((2.0 * airAhead) * _2827), 9.9999997473787516355514526367188e-05));
        float _2865 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2868 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2869 = _2868 - _2865;
        float _2883;
        if (abs(_2869) > 0.001000000047497451305389404296875)
        {
            _2883 = (exp(-_2865) - exp(-_2868)) / _2869;
        }
        else
        {
            _2883 = exp(-_2865);
        }
        _2888 = mix(((airEven * (1.0 + (_2827 * _2827))) + (airForward * ((((1.0 - _2830) * _2836) * _2836) * _2836))) + airAround, _2815, exp((-airHides) * (_2825 * _2883)));
        break;
    } while(false);
    vec3 _2926;
    if (isUnbounded != 0)
    {
        _2926 = _2888;
    }
    else
    {
        vec3 _2925;
        do
        {
            float _2901 = max(_2888.x, max(_2888.y, _2888.z));
            if (_2901 < 0.7599999904632568359375)
            {
                _2925 = _2888;
                break;
            }
            float _2907 = 1.0 - (0.0576000027358531951904296875 / (_2901 + (-0.519999980926513671875)));
            _2925 = mix(mix(vec3(_2907), (_2888 * _2907) / vec3(_2901), vec3(1.0 / ((0.1500000059604644775390625 * (_2901 - _2907)) + 1.0))), mix(_2888, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2888, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2888)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2926 = _2925;
    }
    bool _2931;
    vec3 _2949;
    do
    {
        _2931 = mistAhead.w <= 0.0;
        if (_2931)
        {
            _2949 = viewPos;
            break;
        }
        vec3 _2936 = pass_TEXCOORD0 - mistEye;
        _2949 = mistEye + (_2936 * min(1.0 / max(dot(_2936, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _3021;
    do
    {
        if (fogThickness <= 0.0)
        {
            _3021 = _2926;
            break;
        }
        vec3 _2957 = pass_TEXCOORD0 - _2949;
        float _2962 = sqrt(dot(_2957, _2957) * dot(sunDirection.xz, sunDirection.xz));
        float _2971;
        if (_2962 > 9.9999997473787516355514526367188e-05)
        {
            _2971 = clamp(dot(_2957.xz, sunDirection.xz) / _2962, 0.0, 1.0);
        }
        else
        {
            _2971 = 0.0;
        }
        float _2998 = max((_2949.y - fogFloor) * fogThinning, -4.0);
        float _3001 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _3002 = _3001 - _2998;
        float _3016;
        if (abs(_3002) > 0.001000000047497451305389404296875)
        {
            _3016 = (exp(-_2998) - exp(-_3001)) / _3002;
        }
        else
        {
            _3016 = exp(-_2998);
        }
        _3021 = mix(mix(fogColor, fogSunColor, vec3(_2971)) + (fogGlow * pow(clamp(dot(normalize(_2957), sunDirection), 0.0, 1.0), 12.0)), _2926, vec3(exp(((-fogThickness) * length(_2957)) * _3016)));
        break;
    } while(false);
    vec3 _3155;
    do
    {
        if (_2931)
        {
            _3155 = _3021;
            break;
        }
        vec3 _3028 = pass_TEXCOORD0 - mistEye;
        float _3032 = dot(_3028, mistAhead.xyz);
        vec2 _3046 = vec2(0.5) + ((vec2(dot(_3028, mistAcross.xyz), dot(_3028, mistUpward.xyz)) * 0.5) / vec2(max(_3032, 9.9999997473787516355514526367188e-05)));
        float _3054 = sqrt(clamp(_3032 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _3057 = floor(_3054 + (-0.5));
        float _3058 = (_3054 - 1.0) - _3057;
        float _3059 = _3057 - 1.0;
        vec4 _3084;
        do
        {
            if (_3059 < 0.0)
            {
                _3084 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3074 = mistTile.xy * 0.5;
            _3084 = textureLod(mistMap, (vec2(_3059 - mistTile.z * trunc(_3059 / mistTile.z), floor(_3059 / mistTile.z)) + clamp(_3046, _3074, vec2(1.0) - _3074)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3085 = 0.5 - _3058;
        float _3091 = min(_3057 + 1.0, mistUpward.w - 1.0);
        vec4 _3116;
        do
        {
            if (_3091 < 0.0)
            {
                _3116 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3106 = mistTile.xy * 0.5;
            _3116 = textureLod(mistMap, (vec2(_3091 - mistTile.z * trunc(_3091 / mistTile.z), floor(_3091 / mistTile.z)) + clamp(_3046, _3106, vec2(1.0) - _3106)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3117 = 0.5 + _3058;
        vec4 _3145;
        do
        {
            if (_3057 < 0.0)
            {
                _3145 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3135 = mistTile.xy * 0.5;
            _3145 = textureLod(mistMap, (vec2(_3057 - mistTile.z * trunc(_3057 / mistTile.z), floor(_3057 / mistTile.z)) + clamp(_3046, _3135, vec2(1.0) - _3135)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _3150 = ((_3084 * ((0.5 * _3085) * _3085)) + (_3145 * (0.75 - (_3058 * _3058)))) + (_3116 * ((0.5 * _3117) * _3117));
        _3155 = (_3021 * _3150.w) + _3150.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_3155, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
