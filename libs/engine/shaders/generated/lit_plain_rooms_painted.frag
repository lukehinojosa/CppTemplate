// Made from lit_plain_rooms_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 40a0767c7c3fb4c0
vec3 _260;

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
    vec3 _296 = normalize(pass_TEXCOORD3);
    vec3 _297 = dFdx(pass_TEXCOORD0);
    vec3 _298 = dFdy(pass_TEXCOORD0);
    vec3 _299 = cross(_297, _298);
    vec3 _306;
    if (dot(_299, _296) < 0.0)
    {
        _306 = -_299;
    }
    else
    {
        _306 = _299;
    }
    vec2 _311 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _312 = _297.xz;
    vec2 _313 = _312 * paintLook.x;
    vec2 _314 = _298.xz;
    vec2 _315 = _314 * paintLook.x;
    float _316 = _296.x;
    float _318 = _296.z;
    bool _320 = abs(_316) > abs(_318);
    vec2 _326;
    if (_320)
    {
        _326 = pass_TEXCOORD0.zy;
    }
    else
    {
        _326 = pass_TEXCOORD0.xy;
    }
    vec2 _327 = _326 * paintLook.x;
    vec2 _333;
    if (_320)
    {
        _333 = _297.zy;
    }
    else
    {
        _333 = _297.xy;
    }
    vec2 _334 = _333 * paintLook.x;
    vec2 _340;
    if (_320)
    {
        _340 = _298.zy;
    }
    else
    {
        _340 = _298.xy;
    }
    vec2 _341 = _340 * paintLook.x;
    float _342 = _296.y;
    float _343 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _342);
    float _344 = 1.0 - _343;
    float _345 = _311.x;
    float _347 = _311.y;
    vec2 _354 = vec2((_345 * 0.800000011920928955078125) - (_347 * 0.60000002384185791015625), (_345 * 0.60000002384185791015625) + (_347 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _355 = _313.x;
    float _357 = _313.y;
    vec2 _364 = vec2((_355 * 0.800000011920928955078125) - (_357 * 0.60000002384185791015625), (_355 * 0.60000002384185791015625) + (_357 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _365 = _315.x;
    float _367 = _315.y;
    vec2 _374 = vec2((_365 * 0.800000011920928955078125) - (_367 * 0.60000002384185791015625), (_365 * 0.60000002384185791015625) + (_367 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _286[5];
    _286[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _286[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _286[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _286[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _286[0] = clamp((((1.0 - _286[1]) - _286[2]) - _286[3]) - _286[4], 0.0, 1.0);
    float _404;
    float _407;
    _404 = paintLayers[3].w;
    _407 = 0.0;
    vec4 _287[5];
    vec3 _288[5];
    vec3 _289[5];
    float _405;
    float _408;
    for (int _409 = 0; _409 < 5; _404 = _405, _407 = _408, _409++)
    {
        _287[_409] = vec4(0.0);
        _288[_409] = vec3(0.0);
        _289[_409] = vec3(1.0);
        if (_286[_409] > 0.0040000001899898052215576171875)
        {
            vec4 _461;
            if (_344 < 1.0)
            {
                vec4 _460;
                do
                {
                    if (_409 == 0)
                    {
                        _460 = textureGrad(texture0, _311, _313, _315);
                        break;
                    }
                    if (_409 == 1)
                    {
                        _460 = textureGrad(texture1, _311, _313, _315);
                        break;
                    }
                    if (_409 == 2)
                    {
                        _460 = textureGrad(texture2, _311, _313, _315);
                        break;
                    }
                    if (_409 == 3)
                    {
                        _460 = textureGrad(texture3, _311, _313, _315);
                        break;
                    }
                    _460 = textureGrad(texture4, _311, _313, _315);
                    break;
                } while(false);
                _461 = _460;
            }
            else
            {
                _461 = vec4(0.0);
            }
            vec4 _501;
            if (_344 > 0.0)
            {
                vec4 _500;
                do
                {
                    if (_409 == 0)
                    {
                        _500 = textureGrad(texture0, _327, _334, _341);
                        break;
                    }
                    if (_409 == 1)
                    {
                        _500 = textureGrad(texture1, _327, _334, _341);
                        break;
                    }
                    if (_409 == 2)
                    {
                        _500 = textureGrad(texture2, _327, _334, _341);
                        break;
                    }
                    if (_409 == 3)
                    {
                        _500 = textureGrad(texture3, _327, _334, _341);
                        break;
                    }
                    _500 = textureGrad(texture4, _327, _334, _341);
                    break;
                } while(false);
                _501 = _500;
            }
            else
            {
                _501 = vec4(0.0);
            }
            _287[_409] = mix(_461, _501, vec4(_344));
            vec4 _538;
            do
            {
                if (_409 == 0)
                {
                    _538 = textureGrad(texture0, _354, _364, _374);
                    break;
                }
                if (_409 == 1)
                {
                    _538 = textureGrad(texture1, _354, _364, _374);
                    break;
                }
                if (_409 == 2)
                {
                    _538 = textureGrad(texture2, _354, _364, _374);
                    break;
                }
                if (_409 == 3)
                {
                    _538 = textureGrad(texture3, _354, _364, _374);
                    break;
                }
                _538 = textureGrad(texture4, _354, _364, _374);
                break;
            } while(false);
            _287[_409].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _538.z));
            vec2 _549 = ((_461.xy * 2.0) - vec2(1.0)) * (_343 * 2.0);
            vec2 _554 = ((_501.xy * 2.0) - vec2(1.0)) * (_344 * 2.0);
            vec3 _567;
            if (_320)
            {
                _567 = vec3(0.0, _554.yx);
            }
            else
            {
                _567 = vec3(_554, 0.0);
            }
            _288[_409] = vec3(_549.x, 0.0, _549.y) + _567;
            float _1295;
            if (_409 == 3)
            {
                float _572 = length(_297);
                float _573 = length(_298);
                float _577 = max(min(_572, _573), max(_572, _573) * 0.300000011920928955078125);
                vec2 _581 = pass_TEXCOORD0.xz - paintSand[0].xy;
                vec2 _605;
                if (paintSand[1].x > 0.0)
                {
                    vec2 _589 = abs(_581 - paintSand[0].zw);
                    _605 = textureLod(texture5, _581 * paintSand[1].x, 0.0).xy * (1.0 - smoothstep(0.85000002384185791015625, 1.0, max(_589.x, _589.y) / paintSand[1].y));
                }
                else
                {
                    _605 = vec2(0.0);
                }
                float _607 = smoothstep(0.0500000007450580596923828125, 0.60000002384185791015625, _605.x);
                float _609 = (1.0 - _607) * _343;
                vec2 _1014;
                float _1015;
                if (_609 > 0.0)
                {
                    vec3 _1006;
                    do
                    {
                        vec2 _618 = pass_TEXCOORD0.xz * 1.0499999523162841796875;
                        vec2 _619 = floor(_618);
                        ivec2 _620 = ivec2(_619);
                        vec2 _621 = _618 - _619;
                        vec2 _625 = (_621 * _621) * (vec2(3.0) - (_621 * 2.0));
                        uint _636 = ((uint(_620.x) * 73856093u) ^ (uint(_620.y) * 19349663u)) ^ 250478373u;
                        uint _639 = (_636 ^ (_636 >> 15u)) * 2246822519u;
                        uint _642 = (_639 ^ (_639 >> 13u)) * 3266489917u;
                        float _647 = float((_642 ^ (_642 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _648 = _620 + ivec2(1, 0);
                        uint _656 = ((uint(_648.x) * 73856093u) ^ (uint(_648.y) * 19349663u)) ^ 250478373u;
                        uint _659 = (_656 ^ (_656 >> 15u)) * 2246822519u;
                        uint _662 = (_659 ^ (_659 >> 13u)) * 3266489917u;
                        float _667 = float((_662 ^ (_662 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _668 = _620 + ivec2(0, 1);
                        uint _676 = ((uint(_668.x) * 73856093u) ^ (uint(_668.y) * 19349663u)) ^ 250478373u;
                        uint _679 = (_676 ^ (_676 >> 15u)) * 2246822519u;
                        uint _682 = (_679 ^ (_679 >> 13u)) * 3266489917u;
                        float _687 = float((_682 ^ (_682 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _690 = _620 + ivec2(1);
                        uint _698 = ((uint(_690.x) * 73856093u) ^ (uint(_690.y) * 19349663u)) ^ 250478373u;
                        uint _701 = (_698 ^ (_698 >> 15u)) * 2246822519u;
                        uint _704 = (_701 ^ (_701 >> 13u)) * 3266489917u;
                        float _710 = ((_647 - _667) - _687) + (float((_704 ^ (_704 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _711 = _667 - _647;
                        float _712 = _687 - _647;
                        float _719 = _625.x;
                        float _722 = _625.y;
                        float _729 = ((((_647 + (_711 * _719)) + (_712 * _722)) + ((_710 * _719) * _722)) * 2.0) - 1.0;
                        vec2 _733 = pass_TEXCOORD0.xz * 3.099999904632568359375;
                        vec2 _734 = floor(_733);
                        ivec2 _735 = ivec2(_734);
                        vec2 _736 = _733 - _734;
                        vec2 _740 = (_736 * _736) * (vec2(3.0) - (_736 * 2.0));
                        uint _751 = ((uint(_735.x) * 73856093u) ^ (uint(_735.y) * 19349663u)) ^ 417463955u;
                        uint _754 = (_751 ^ (_751 >> 15u)) * 2246822519u;
                        uint _757 = (_754 ^ (_754 >> 13u)) * 3266489917u;
                        float _762 = float((_757 ^ (_757 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _763 = _735 + ivec2(1, 0);
                        uint _771 = ((uint(_763.x) * 73856093u) ^ (uint(_763.y) * 19349663u)) ^ 417463955u;
                        uint _774 = (_771 ^ (_771 >> 15u)) * 2246822519u;
                        uint _777 = (_774 ^ (_774 >> 13u)) * 3266489917u;
                        float _782 = float((_777 ^ (_777 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _783 = _735 + ivec2(0, 1);
                        uint _791 = ((uint(_783.x) * 73856093u) ^ (uint(_783.y) * 19349663u)) ^ 417463955u;
                        uint _794 = (_791 ^ (_791 >> 15u)) * 2246822519u;
                        uint _797 = (_794 ^ (_794 >> 13u)) * 3266489917u;
                        float _802 = float((_797 ^ (_797 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _805 = _735 + ivec2(1);
                        uint _813 = ((uint(_805.x) * 73856093u) ^ (uint(_805.y) * 19349663u)) ^ 417463955u;
                        uint _816 = (_813 ^ (_813 >> 15u)) * 2246822519u;
                        uint _819 = (_816 ^ (_816 >> 13u)) * 3266489917u;
                        float _825 = ((_762 - _782) - _802) + (float((_819 ^ (_819 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _826 = _782 - _762;
                        float _827 = _802 - _762;
                        float _834 = _740.x;
                        float _837 = _740.y;
                        float _844 = ((((_762 + (_826 * _834)) + (_827 * _837)) + ((_825 * _834) * _837)) * 2.0) - 1.0;
                        vec2 _860 = ((paintSand[1].zw * vec2(10.5263156890869140625)) + (vec3((((_621 * 6.0) * (vec2(1.0) - _621)) * (vec2(_711, _712) + (_625.yx * _710))) * 2.0, _729).xy * 1.5750000476837158203125)) + (vec3((((_736 * 6.0) * (vec2(1.0) - _736)) * (vec2(_826, _827) + (_740.yx * _825))) * 2.0, _844).xy * 0.99199998378753662109375);
                        float _865 = abs(dot(_860, _312)) + abs(dot(_860, _314));
                        float _867 = 1.0 - smoothstep(0.25, 0.699999988079071044921875, _865);
                        if (_867 <= 0.0)
                        {
                            _1006 = vec3(0.0, 0.0, 0.4000000059604644775390625);
                            break;
                        }
                        vec2 _871 = pass_TEXCOORD0.xz * 0.800000011920928955078125;
                        vec2 _872 = floor(_871);
                        ivec2 _873 = ivec2(_872);
                        vec2 _874 = _871 - _872;
                        vec2 _878 = (_874 * _874) * (vec2(3.0) - (_874 * 2.0));
                        uint _886 = ((uint(_873.x) * 73856093u) ^ (uint(_873.y) * 19349663u)) ^ 584449537u;
                        uint _889 = (_886 ^ (_886 >> 15u)) * 2246822519u;
                        uint _892 = (_889 ^ (_889 >> 13u)) * 3266489917u;
                        float _897 = float((_892 ^ (_892 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _898 = _873 + ivec2(1, 0);
                        uint _906 = ((uint(_898.x) * 73856093u) ^ (uint(_898.y) * 19349663u)) ^ 584449537u;
                        uint _909 = (_906 ^ (_906 >> 15u)) * 2246822519u;
                        uint _912 = (_909 ^ (_909 >> 13u)) * 3266489917u;
                        float _917 = float((_912 ^ (_912 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _918 = _873 + ivec2(0, 1);
                        uint _926 = ((uint(_918.x) * 73856093u) ^ (uint(_918.y) * 19349663u)) ^ 584449537u;
                        uint _929 = (_926 ^ (_926 >> 15u)) * 2246822519u;
                        uint _932 = (_929 ^ (_929 >> 13u)) * 3266489917u;
                        float _937 = float((_932 ^ (_932 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _940 = _873 + ivec2(1);
                        uint _948 = ((uint(_940.x) * 73856093u) ^ (uint(_940.y) * 19349663u)) ^ 584449537u;
                        uint _951 = (_948 ^ (_948 >> 15u)) * 2246822519u;
                        uint _954 = (_951 ^ (_951 >> 13u)) * 3266489917u;
                        float _962 = _878.x;
                        float _966 = _878.y;
                        float _978 = 0.4000000059604644775390625 + (0.60000002384185791015625 * clamp(((((((_897 + ((_917 - _897) * _962)) + ((_937 - _897) * _966)) + (((((_897 - _917) - _937) + (float((_954 ^ (_954 >> 16u)) >> 8u) * 5.9604644775390625e-08)) * _962) * _966)) * 2.0) - 1.0) * 0.89999997615814208984375) + 0.550000011920928955078125, 0.0, 1.0));
                        float _979 = fract(((dot(pass_TEXCOORD0.xz, paintSand[1].zw) * 10.5263156890869140625) + (_729 * 1.5)) + (_844 * 0.319999992847442626953125));
                        float _981 = clamp(_979 * 1.470588207244873046875, 0.0, 1.0);
                        float _986 = max(0.0500000007450580596923828125, _865 * 0.5);
                        float _989 = smoothstep(0.680000007152557373046875 - _986, 0.680000007152557373046875 + _986, _979);
                        float _991 = 1.0 - clamp((_979 - 0.680000007152557373046875) * 3.125, 0.0, 1.0);
                        vec2 _1000 = _860 * (((mix(_981 * 2.94117641448974609375, _991 * (-6.25), _989) * 0.0089999996125698089599609375) * _978) * _867);
                        _1006 = vec3(_1000, mix(0.4000000059604644775390625, mix(_981 * _981, _991 * _991, _989), _978 * _867));
                        break;
                    } while(false);
                    vec3 _1007 = _1006 * _609;
                    _1014 = _1007.xy;
                    _1015 = 1.0 + ((_1007.z - (0.4000000059604644775390625 * _609)) * 0.119999997317790985107421875);
                }
                else
                {
                    _1014 = vec2(0.0);
                    _1015 = 1.0;
                }
                float _1019 = (_607 * mix(0.25, 1.0, _605.y)) * _342;
                float _1022 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _577 * 33.33333587646484375);
                vec3 _1143;
                if (_1022 > 0.0)
                {
                    vec2 _1027 = pass_TEXCOORD0.xz * vec2(33.33333587646484375);
                    vec2 _1028 = floor(_1027);
                    ivec2 _1029 = ivec2(_1028);
                    vec2 _1030 = _1027 - _1028;
                    vec2 _1034 = (_1030 * _1030) * (vec2(3.0) - (_1030 * 2.0));
                    uint _1045 = ((uint(_1029.x) * 73856093u) ^ (uint(_1029.y) * 19349663u)) ^ 918420701u;
                    uint _1048 = (_1045 ^ (_1045 >> 15u)) * 2246822519u;
                    uint _1051 = (_1048 ^ (_1048 >> 13u)) * 3266489917u;
                    float _1056 = float((_1051 ^ (_1051 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1057 = _1029 + ivec2(1, 0);
                    uint _1065 = ((uint(_1057.x) * 73856093u) ^ (uint(_1057.y) * 19349663u)) ^ 918420701u;
                    uint _1068 = (_1065 ^ (_1065 >> 15u)) * 2246822519u;
                    uint _1071 = (_1068 ^ (_1068 >> 13u)) * 3266489917u;
                    float _1076 = float((_1071 ^ (_1071 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1077 = _1029 + ivec2(0, 1);
                    uint _1085 = ((uint(_1077.x) * 73856093u) ^ (uint(_1077.y) * 19349663u)) ^ 918420701u;
                    uint _1088 = (_1085 ^ (_1085 >> 15u)) * 2246822519u;
                    uint _1091 = (_1088 ^ (_1088 >> 13u)) * 3266489917u;
                    float _1096 = float((_1091 ^ (_1091 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1099 = _1029 + ivec2(1);
                    uint _1107 = ((uint(_1099.x) * 73856093u) ^ (uint(_1099.y) * 19349663u)) ^ 918420701u;
                    uint _1110 = (_1107 ^ (_1107 >> 15u)) * 2246822519u;
                    uint _1113 = (_1110 ^ (_1110 >> 13u)) * 3266489917u;
                    float _1119 = ((_1056 - _1076) - _1096) + (float((_1113 ^ (_1113 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1120 = _1076 - _1056;
                    float _1121 = _1096 - _1056;
                    float _1128 = _1034.x;
                    float _1131 = _1034.y;
                    _1143 = vec3((((_1030 * 6.0) * (vec2(1.0) - _1030)) * (vec2(_1120, _1121) + (_1034.yx * _1119))) * 2.0, ((((_1056 + (_1120 * _1128)) + (_1121 * _1131)) + ((_1119 * _1128) * _1131)) * 2.0) - 1.0) * _1022;
                }
                else
                {
                    _1143 = vec3(0.0);
                }
                float _1150 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _577 * 249.9999847412109375);
                vec3 _1271;
                if (_1150 > 0.0)
                {
                    vec2 _1155 = pass_TEXCOORD0.xz * vec2(249.9999847412109375);
                    vec2 _1156 = floor(_1155);
                    ivec2 _1157 = ivec2(_1156);
                    vec2 _1158 = _1155 - _1156;
                    vec2 _1162 = (_1158 * _1158) * (vec2(3.0) - (_1158 * 2.0));
                    uint _1173 = ((uint(_1157.x) * 73856093u) ^ (uint(_1157.y) * 19349663u)) ^ 1419377447u;
                    uint _1176 = (_1173 ^ (_1173 >> 15u)) * 2246822519u;
                    uint _1179 = (_1176 ^ (_1176 >> 13u)) * 3266489917u;
                    float _1184 = float((_1179 ^ (_1179 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1185 = _1157 + ivec2(1, 0);
                    uint _1193 = ((uint(_1185.x) * 73856093u) ^ (uint(_1185.y) * 19349663u)) ^ 1419377447u;
                    uint _1196 = (_1193 ^ (_1193 >> 15u)) * 2246822519u;
                    uint _1199 = (_1196 ^ (_1196 >> 13u)) * 3266489917u;
                    float _1204 = float((_1199 ^ (_1199 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1205 = _1157 + ivec2(0, 1);
                    uint _1213 = ((uint(_1205.x) * 73856093u) ^ (uint(_1205.y) * 19349663u)) ^ 1419377447u;
                    uint _1216 = (_1213 ^ (_1213 >> 15u)) * 2246822519u;
                    uint _1219 = (_1216 ^ (_1216 >> 13u)) * 3266489917u;
                    float _1224 = float((_1219 ^ (_1219 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1227 = _1157 + ivec2(1);
                    uint _1235 = ((uint(_1227.x) * 73856093u) ^ (uint(_1227.y) * 19349663u)) ^ 1419377447u;
                    uint _1238 = (_1235 ^ (_1235 >> 15u)) * 2246822519u;
                    uint _1241 = (_1238 ^ (_1238 >> 13u)) * 3266489917u;
                    float _1247 = ((_1184 - _1204) - _1224) + (float((_1241 ^ (_1241 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1248 = _1204 - _1184;
                    float _1249 = _1224 - _1184;
                    float _1256 = _1162.x;
                    float _1259 = _1162.y;
                    _1271 = vec3((((_1158 * 6.0) * (vec2(1.0) - _1158)) * (vec2(_1248, _1249) + (_1162.yx * _1247))) * 2.0, ((((_1184 + (_1248 * _1256)) + (_1249 * _1259)) + ((_1247 * _1256) * _1259)) * 2.0) - 1.0) * _1150;
                }
                else
                {
                    _1271 = vec3(0.0);
                }
                vec2 _1274 = (_1014 + (_1143.xy * mix(0.02999999932944774627685546875, 0.119999997317790985107421875, _1019))) + (_1271.xy * 0.100000001490116119384765625);
                float _1285 = smoothstep(0.0500000007450580596923828125, 0.75, _605.y + ((_1143.z * 0.1500000059604644775390625) * _605.y));
                _289[_409] = mix(vec3(1.0), vec3(0.4699999988079071044921875, 0.439999997615814208984375, 0.4199999868869781494140625), vec3(_1285)) * (_1015 + ((_1271.z * 0.0500000007450580596923828125) + (_1143.z * mix(0.014999999664723873138427734375, 0.0500000007450580596923828125, _1019))));
                _288[_409] += vec3(_1274.x, 0.0, _1274.y);
                _1295 = mix(paintLayers[3].w, 0.62000000476837158203125, _1285);
            }
            else
            {
                _1295 = _404;
            }
            _405 = _1295;
            _408 = max(_407, _287[_409].w + (_286[_409] * 1.60000002384185791015625));
        }
        else
        {
            _405 = _404;
            _408 = _407;
        }
    }
    vec2 _1303;
    vec3 _1306;
    vec3 _1308;
    float _1310;
    _1303 = vec2(0.0);
    _1306 = vec3(0.0);
    _1308 = vec3(0.0);
    _1310 = 0.0;
    vec2 _1304;
    vec3 _1307;
    vec3 _1309;
    float _1311;
    for (int _1312 = 0; _1312 < 5; _1303 = _1304, _1306 = _1307, _1308 = _1309, _1310 = _1311, _1312++)
    {
        float _1331;
        if (_286[_1312] > 0.0040000001899898052215576171875)
        {
            _1331 = max(((_287[_1312].w + (_286[_1312] * 1.60000002384185791015625)) - _407) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _1331 = 0.0;
        }
        _1307 = _1306 + ((paintLayers[_1312].xyz * _289[_1312]) * ((_287[_1312].z * 2.0) * _1331));
        _1309 = _1308 + (_288[_1312] * _1331);
        float _1352;
        if (_1312 == 3)
        {
            _1352 = _404;
        }
        else
        {
            _1352 = paintLayers[_1312].w;
        }
        _1304 = _1303 + (vec2(_1352, _287[_1312].w) * _1331);
        _1311 = _1310 + _1331;
    }
    float _1357 = max(_1310, 9.9999997473787516355514526367188e-05);
    float _1360 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _1361 = vec3(_1357);
    float _1363 = 1.0 - _1360;
    vec3 _1366 = normalize(_296 - ((_1308 / _1361) * _1363));
    float _1375 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _1303.y / _1357)), 1.0, _1360);
    float _1384;
    if (_286[0] > 0.0040000001899898052215576171875)
    {
        _1384 = 0.5 + _287[0].z;
    }
    else
    {
        _1384 = 1.0;
    }
    vec3 _1386;
    _1386 = vec3(0.0);
    for (int _1389 = 0; _1389 < 5; )
    {
        _1386 += (max((pow(max(paintLayers[_1389].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _286[_1389]);
        _1389++;
        continue;
    }
    vec3 _1414 = clamp((pass_TEXCOORD2.xyz - (_1386 * _1363)) / vec3(max(_1360, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _1422 = mix(_1306 / _1361, (_1414 * ((_1414 * ((_1414 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _1384, vec3(_1360));
    vec3 _1428 = normalize(viewPos - pass_TEXCOORD0);
    float _1441;
    if ((surfaceMaps & 1) != 0)
    {
        _1441 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _1441 = surfaceNumbers.x;
    }
    float _1442 = clamp(mix(_1303.x / _1357, 1.0, _1360), 0.07999999821186065673828125, 1.0);
    vec3 _1443 = dFdx(_1366);
    vec3 _1444 = dFdy(_1366);
    float _1449 = _1442 * _1442;
    float _1455 = sqrt(sqrt(clamp((_1449 * _1449) + min(0.25 * (dot(_1443, _1443) + dot(_1444, _1444)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1457 = _1422 * (1.0 - _1441);
    vec3 _1465 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1422, vec3(_1441)) * _1363;
    vec3 _1470 = normalize(sunDirection);
    float _1471 = _1455 * _1455;
    float _1472 = max(_1471, 0.02999999932944774627685546875);
    vec3 _1473 = _1366 * _1366;
    float _1479 = _1473.x;
    float _1486 = _1473.y;
    float _1494 = _1473.z;
    vec3 _1497 = (((ambientCube[int(_1366.x < 0.0)] * _1479) + (ambientCube[(_1366.y < 0.0) ? 3 : 2] * _1486)) + (ambientCube[(_1366.z < 0.0) ? 5 : 4] * _1494)).xyz;
    float _1542;
    vec3 _1543;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1506 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1511 = _296 * _296;
        vec3 _1536 = ((_1506 * _1506) * bakedRange) * clamp(_1497 / max((((ambientCube[int(_316 < 0.0)] * _1511.x) + (ambientCube[(_342 < 0.0) ? 3 : 2] * _1511.y)) + (ambientCube[(_318 < 0.0) ? 5 : 4] * _1511.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1542 = clamp(dot(_1536, vec3(0.333000004291534423828125)) / max(dot(_1497, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1543 = _1536;
    }
    else
    {
        _1542 = 1.0;
        _1543 = _1497;
    }
    vec3 _1552 = -_1366;
    vec3 _1573 = (((ambientCube[int(_1552.x < 0.0)] * _1479) + (ambientCube[(_1552.y < 0.0) ? 3 : 2] * _1486)) + (ambientCube[(_1552.z < 0.0) ? 5 : 4] * _1494)).xyz;
    vec3 _1580 = reflect(-_1428, _1366);
    vec4 _1582 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1455) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1583 = _1582.x;
    vec2 _1593 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1583 * _1583, exp2((-9.27999973297119140625) * max(dot(_1366, _1428), 0.001000000047497451305389404296875))) * _1583) + _1582.y)) + _1582.zw;
    vec3 _1801;
    do
    {
        vec3 _1748;
        bool _1749;
        int _1607 = 0;
        for (;;)
        {
            bool _1618;
            if (_1607 < 4)
            {
                _1618 = _1607 < roomCount;
            }
            else
            {
                _1618 = false;
            }
            if (_1618)
            {
                bool _1634;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1607].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1634 = all(lessThan(pass_TEXCOORD0, roomHigh[_1607].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1634 = false;
                }
                if (_1634)
                {
                    float _1641 = _1580.x;
                    float _1648;
                    if (_1641 < 0.0)
                    {
                        _1648 = min(_1641, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1648 = max(_1641, 9.9999997473787516355514526367188e-06);
                    }
                    float _1649 = _1580.y;
                    float _1656;
                    if (_1649 < 0.0)
                    {
                        _1656 = min(_1649, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1656 = max(_1649, 9.9999997473787516355514526367188e-06);
                    }
                    float _1657 = _1580.z;
                    float _1664;
                    if (_1657 < 0.0)
                    {
                        _1664 = min(_1657, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1664 = max(_1657, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1665 = vec3(_1648, _1656, _1664);
                    vec3 _1673 = max((roomLow[_1607].xyz - pass_TEXCOORD0) / _1665, (roomHigh[_1607].xyz - pass_TEXCOORD0) / _1665);
                    vec3 _1686 = normalize((pass_TEXCOORD0 + (_1665 * max(min(_1673.x, min(_1673.y, _1673.z)), 0.0))) - roomPlace[_1607].xyz);
                    float _1690 = exp2(-floor((clamp((_1455 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1696 = reflectionSize * _1690;
                    vec3 _1706 = _1686 / vec3((abs(_1686.x) + abs(_1686.y)) + abs(_1686.z));
                    vec2 _1724;
                    if (_1706.y >= 0.0)
                    {
                        _1724 = _1706.xz;
                    }
                    else
                    {
                        _1724 = (vec2(1.0) - abs(_1706.zx)) * vec2((_1706.x < 0.0) ? (-1.0) : 1.0, (_1706.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1748 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1690), float(_1607)) + ((((((_1724 * 0.5) + vec2(0.5)) * (_1696 - 2.0)) + vec2(1.0)) / vec2(_1696)) * _1690)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1542, clamp(_1455 * 2.0, 0.0, 1.0));
                    _1749 = true;
                    break;
                }
                _1607++;
                continue;
            }
            else
            {
                _1748 = _260;
                _1749 = false;
                break;
            }
        }
        if (_1749)
        {
            _1801 = _1748;
            break;
        }
        vec3 _1799;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1758 = _1580 * _1580;
                _1799 = (((ambientCube[int(_1580.x < 0.0)] * _1758.x) + (ambientCube[(_1580.y < 0.0) ? 3 : 2] * _1758.y)) + (ambientCube[(_1580.z < 0.0) ? 5 : 4] * _1758.z)).xyz;
                break;
            }
            float _1787 = _1580.y;
            _1799 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1787, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1471, 0.0199999995529651641845703125 + _1471, _1787)));
            break;
        } while(false);
        _1801 = _1799 * _1542;
        break;
    } while(false);
    vec3 _1804 = ((((_1543 * (1.0 + (surfaceMoreSky + (_1360 * paintLook.z)))) + (_1573 * (_1360 * paintLook.w))) * _1457) + (_1801 * ((_1465 * _1593.x) + vec3(_1593.y * clamp(50.0 * _1465.y, 0.0, 1.0))))) * _1375;
    vec3 _1814;
    if (surfaceGlow.w > 0.0)
    {
        _1814 = _1804 + (((_1573 * surfaceGlow.w) * _1457) * _1375);
    }
    else
    {
        _1814 = _1804;
    }
    vec3 _2156;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _2063;
        do
        {
            vec3 _1829 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1830 = dFdx(_1829);
            vec3 _1831 = dFdy(_1829);
            if (shadowsEnabled == 0)
            {
                _2063 = 0.0;
                break;
            }
            float _1837 = dot(_296, _1470);
            if (_1837 <= 0.0)
            {
                _2063 = 1.0;
                break;
            }
            float _1841 = _1829.z;
            if (_1841 > 1.0)
            {
                _2063 = 0.0;
                break;
            }
            float _1848 = 1.0 - (32.0 * shadowTexel);
            vec2 _1852 = _1829.xy - vec2(0.5);
            vec2 _1857 = abs((_1852 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1861 = max(_1857.x, _1857.y) * 2.0;
            bool _1868;
            if (_1861 >= _1848)
            {
                _1868 = shadowCount > 1;
            }
            else
            {
                _1868 = false;
            }
            int _1869 = int(_1868);
            bool _1870 = false;
            bool _1871 = true;
            float _1887;
            if (!_1868)
            {
                _1887 = _1861;
            }
            else
            {
                vec2 _1882 = abs((_1852 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1887 = max(_1882.x, _1882.y) * 2.0;
            }
            if (_1887 >= _1848)
            {
                _2063 = 0.0;
                break;
            }
            float _1895 = sqrt(1.0 - min(_1837 * _1837, 1.0)) / _1837;
            float _1896 = _1830.x;
            float _1897 = _1831.y;
            float _1899 = _1830.y;
            float _1900 = _1831.x;
            float _1903 = _1830.z;
            float _1905 = _1831.z;
            vec3 _1938 = vec3(_1830.xy * shadowAreas[_1869].x, _1903);
            vec3 _1943 = vec3(_1831.xy * shadowAreas[_1869].x, _1905);
            int _1946 = 0;
            int _1947 = 0;
            float _1953 = shadowTexel * 0.75;
            float _1954 = _1841 - ((shadowTexelDepth / shadowAreas[_1869].x) * (1.0 + (2.5 * min(max(_1895, min(((length(vec2((_1903 * _1897) - (_1899 * _1905), (_1896 * _1905) - (_1903 * _1900))) / max(abs((_1896 * _1897) - (_1899 * _1900)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_1895 * 1.5) + 1.0)), 5.0))));
            vec2 _1960 = abs(_1938.xy) + abs(_1943.xy);
            float _1964 = max(max(_1960.x, _1960.y), 1.0000000116860974230803549289703e-07);
            float _1967 = min(1.0, (10.0 * shadowTexel) / _1964);
            float _1968 = 0.560000002384185791015625 * _1967;
            vec3 _1969 = _1938 * _1968;
            float _1970 = 0.189999997615814208984375 * _1967;
            vec3 _1971 = _1938 * _1970;
            vec3 _1972 = _1943 * _1968;
            vec3 _1973 = _1943 * _1970;
            float _1975 = shadowTexel * (-0.75);
            vec3 _1977 = (_1971 + _1972) + vec3(_1975, _1975, 0.0);
            vec2 _1981 = vec2(float(_1869 - 2 * (_1869 / 2)), 0.0) + vec3(((_1852 * shadowAreas[_1869].x) + vec2(0.5)) + shadowAreas[_1869].yz, _1954).xy;
            vec3 _1994 = (_1969 - _1973) + vec3(_1953, _1975, 0.0);
            vec3 _2008 = (_1973 - _1969) + vec3(_1975, _1953, 0.0);
            vec3 _2022 = (vec3(_1953, _1953, 0.0) - _1971) - _1972;
            float _2035 = 2.5 * shadowTexel;
            float _2046 = clamp(((((((textureLod(shadowMap, vec3((_1981 + _1977.xy) * shadowSpace, _1954 + min(_1977.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1981 + _1994.xy) * shadowSpace, _1954 + min(_1994.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1981 + _2008.xy) * shadowSpace, _1954 + min(_2008.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1981 + _2022.xy) * shadowSpace, _1954 + min(_2022.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2035 / clamp(1.5 * _1964, shadowTexel * 0.3125, _2035), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _2047 = 2;
            int _2048 = 1;
            float _2062;
            if ((_1868 ? 2 : 1) < shadowCount)
            {
                _2062 = 1.0 - _2046;
            }
            else
            {
                _2062 = (1.0 - _2046) * clamp((_1848 - _1887) * 8.3333339691162109375, 0.0, 1.0);
            }
            _2063 = _2062;
            break;
        } while(false);
        float _2068 = max(min(0.20000000298023223876953125, _1470.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _2076 = dot(_1366, _1470);
        vec3 _2079 = normalize(_1470 + _1428);
        vec3 _2080 = cross(_1366, _2079);
        float _2082 = clamp(dot(_1470, _2079), 0.0, 1.0);
        float _2085 = clamp(dot(_1366, _2079), 0.0, 1.0) * _1472;
        float _2089 = _1472 / (dot(_2080, _2080) + (_2085 * _2085));
        float _2152;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2152 = 1.0;
                break;
            }
            vec2 _2129 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2131 = abs(_2129 - vec2(0.5));
            _2152 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2129, 0.0).x, clamp((0.5 - max(_2131.x, _2131.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2156 = _1814 + ((((sunColor * clamp(_2076, 0.0, 1.0)) * (_1457 + (_1465 * min((_2089 * _2089) / (max(_2082 * _2082, 0.100000001490116119384765625) * ((_1472 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1457) * (surfaceGlow.w * clamp(-_2076, 0.0, 1.0)))) * (((1.0 - _2063) * (smoothstep(0.0, _2068, dot(_296, _1470)) * smoothstep(0.0, _2068 * 0.5, dot(normalize(_306), _1470)))) * _2152));
    }
    else
    {
        _2156 = _1814;
    }
    vec3 _2158;
    _2158 = _2156;
    vec3 _2159;
    int _2161 = 0;
    for (;;)
    {
        bool _2171;
        if (_2161 < 32)
        {
            _2171 = _2161 < lightCount;
        }
        else
        {
            _2171 = false;
        }
        if (_2171)
        {
            vec3 _2176 = lightPlace[_2161].xyz - pass_TEXCOORD0;
            float _2177 = dot(_2176, _2176);
            float _2180 = lightPlace[_2161].w * lightPlace[_2161].w;
            if (_2177 < _2180)
            {
                int _2192 = int(lightColor[_2161].w) & 3;
                vec3 _2205;
                if (_2192 >= 2)
                {
                    _2205 = _2176 + (lightSide[_2161].xyz * clamp((-dot(_2176, lightSide[_2161].xyz)) / max(dot(lightSide[_2161].xyz, lightSide[_2161].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2205 = _2176;
                }
                float _2206 = dot(_2205, _2205);
                vec3 _2209 = _2205 * inversesqrt(max(_2206, 9.9999999747524270787835121154785e-07));
                float _2210 = _2177 / _2180;
                float _2213 = clamp(1.0 - (_2210 * _2210), 0.0, 1.0);
                float _2219 = (_2213 * _2213) / max(_2206, max(lightAim[_2161].w * lightAim[_2161].w, 0.00999999977648258209228515625));
                float _2243;
                if (_2192 == 1)
                {
                    float _2231 = clamp((dot(-_2209, lightAim[_2161].xyz) - lightSide[_2161].x) * lightSide[_2161].y, 0.0, 1.0);
                    _2243 = _2219 * (_2231 * _2231);
                }
                else
                {
                    float _2242;
                    if (_2192 == 2)
                    {
                        _2242 = _2219 * clamp(-dot(_2209, lightAim[_2161].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2242 = _2219;
                    }
                    _2243 = _2242;
                }
                bvec3 _2252 = bvec3((int(lightColor[_2161].w) & 64) != 0);
                vec3 _2257 = normalize(_2209 + _1428);
                vec3 _2258 = cross(_1366, _2257);
                float _2260 = clamp(dot(_2209, _2257), 0.0, 1.0);
                float _2263 = clamp(dot(_1366, _2257), 0.0, 1.0) * _1472;
                float _2267 = _1472 / (dot(_2258, _2258) + (_2263 * _2263));
                _2159 = _2158 + ((min(lightColor[_2161].xyz * _2243, vec3(1000.0)) * clamp(dot(_1366, _2209), 0.0, 1.0)) * (vec3(_2252.x ? vec3(0.0).x : _1457.x, _2252.y ? vec3(0.0).y : _1457.y, _2252.z ? vec3(0.0).z : _1457.z) + (_1465 * min((_2267 * _2267) / (max(_2260 * _2260, 0.100000001490116119384765625) * ((_1472 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _2159 = _2158;
            }
            _2158 = _2159;
            _2161++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2299;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2292 = texture(texture5, pass_TEXCOORD1).xyz;
        _2299 = surfaceGlow.xyz * (_2292 * ((_2292 * ((_2292 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2299 = surfaceGlow.xyz;
    }
    vec3 _2303 = (_2158 + _2299) * exposure;
    vec3 _2376;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2376 = _2303;
            break;
        }
        vec3 _2311 = pass_TEXCOORD0 - viewPos;
        float _2313 = max(length(_2311), 0.001000000047497451305389404296875);
        float _2315 = dot(_2311, sunDirection) / _2313;
        float _2318 = airAhead * airAhead;
        float _2324 = inversesqrt(max((1.0 + _2318) - ((2.0 * airAhead) * _2315), 9.9999997473787516355514526367188e-05));
        float _2353 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2356 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2357 = _2356 - _2353;
        float _2371;
        if (abs(_2357) > 0.001000000047497451305389404296875)
        {
            _2371 = (exp(-_2353) - exp(-_2356)) / _2357;
        }
        else
        {
            _2371 = exp(-_2353);
        }
        _2376 = mix(((airEven * (1.0 + (_2315 * _2315))) + (airForward * ((((1.0 - _2318) * _2324) * _2324) * _2324))) + airAround, _2303, exp((-airHides) * (_2313 * _2371)));
        break;
    } while(false);
    vec3 _2414;
    if (isUnbounded != 0)
    {
        _2414 = _2376;
    }
    else
    {
        vec3 _2413;
        do
        {
            float _2389 = max(_2376.x, max(_2376.y, _2376.z));
            if (_2389 < 0.7599999904632568359375)
            {
                _2413 = _2376;
                break;
            }
            float _2395 = 1.0 - (0.0576000027358531951904296875 / (_2389 + (-0.519999980926513671875)));
            _2413 = mix(mix(vec3(_2395), (_2376 * _2395) / vec3(_2389), vec3(1.0 / ((0.1500000059604644775390625 * (_2389 - _2395)) + 1.0))), mix(_2376, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2376, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2376)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2414 = _2413;
    }
    vec3 _2486;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2486 = _2414;
            break;
        }
        vec3 _2422 = pass_TEXCOORD0 - viewPos;
        float _2427 = sqrt(dot(_2422, _2422) * dot(sunDirection.xz, sunDirection.xz));
        float _2436;
        if (_2427 > 9.9999997473787516355514526367188e-05)
        {
            _2436 = clamp(dot(_2422.xz, sunDirection.xz) / _2427, 0.0, 1.0);
        }
        else
        {
            _2436 = 0.0;
        }
        float _2463 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2466 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2467 = _2466 - _2463;
        float _2481;
        if (abs(_2467) > 0.001000000047497451305389404296875)
        {
            _2481 = (exp(-_2463) - exp(-_2466)) / _2467;
        }
        else
        {
            _2481 = exp(-_2463);
        }
        _2486 = mix(mix(fogColor, fogSunColor, vec3(_2436)) + (fogGlow * pow(clamp(dot(normalize(_2422), sunDirection), 0.0, 1.0), 12.0)), _2414, vec3(exp(((-fogThickness) * length(_2422)) * _2481)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2486, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
