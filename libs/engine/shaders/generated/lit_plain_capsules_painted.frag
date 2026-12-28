// Made from lit_plain_capsules_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 65565cb176364a5c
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
    float _1604;
    _1604 = 0.0;
    float _1605;
    int _1607 = 0;
    for (;;)
    {
        bool _1617;
        if (_1607 < 16)
        {
            _1617 = _1607 < capsuleCount;
        }
        else
        {
            _1617 = false;
        }
        if (_1617)
        {
            vec3 _1622 = capsuleBodies[_1607].xyz - pass_TEXCOORD0;
            if (dot(_1622, _1622) > (capsuleBodies[_1607].w * capsuleBodies[_1607].w))
            {
                _1605 = _1604;
                int _1608 = _1607 + 1;
                _1604 = _1605;
                _1607 = _1608;
                continue;
            }
            int _1632 = int(capsuleParts[_1607].x);
            int _1635 = int(capsuleParts[_1607].y);
            float _1637;
            _1637 = _1604;
            float _1638;
            int _1640 = _1632;
            for (;;)
            {
                bool _1649;
                if (_1640 < (_1632 + _1635))
                {
                    _1649 = _1640 < 96;
                }
                else
                {
                    _1649 = false;
                }
                if (_1649)
                {
                    vec3 _1659 = ((capsuleFrom[_1640].xyz + capsuleTo[_1640].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1659, _1659) < (capsuleTo[_1640].w * capsuleTo[_1640].w))
                    {
                        vec3 _1668 = capsuleFrom[_1640].xyz - pass_TEXCOORD0;
                        vec3 _1669 = capsuleTo[_1640].xyz - pass_TEXCOORD0;
                        vec3 _1670 = _1669 - _1668;
                        float _1672 = max(dot(_1670, _1670), 9.9999999392252902907785028219223e-09);
                        float _1675 = (-dot(_1668, _1670)) / _1672;
                        vec3 _1678 = _1668 + (_1670 * clamp(_1675, 0.0, 1.0));
                        float _1680 = max(length(_1678), capsuleFrom[_1640].w);
                        float _1685 = inversesqrt(_1672);
                        vec3 _1686 = _1670 * _1685;
                        float _1688 = max(length(_1668), capsuleFrom[_1640].w);
                        float _1690 = max(length(_1669), capsuleFrom[_1640].w);
                        float _1716 = capsuleTo[_1640].w - ((0.5 * _1672) * _1685);
                        _1638 = _1637 + ((clamp((((dot(_1366, _1668) / _1688) + (dot(_1366, _1669) / _1690)) + ((2.0 * dot(_1366, _1678)) / _1680)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1680) * _1680) / max(_1716 * _1716, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1640].w * capsuleFrom[_1640].w) / (_1680 * _1680)) + (((0.6366198062896728515625 * capsuleFrom[_1640].w) / max(length(_1668 + (_1670 * _1675)), capsuleFrom[_1640].w)) * abs((dot(_1669, _1686) / _1690) - (dot(_1668, _1686) / _1688)))));
                    }
                    else
                    {
                        _1638 = _1637;
                    }
                    _1637 = _1638;
                    _1640++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1605 = _1637;
            int _1608 = _1607 + 1;
            _1604 = _1605;
            _1607 = _1608;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1730 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _1303.y / _1357)), 1.0, _1360) * exp(-_1604);
    vec3 _1780;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1739 = _1580 * _1580;
            _1780 = (((ambientCube[int(_1580.x < 0.0)] * _1739.x) + (ambientCube[(_1580.y < 0.0) ? 3 : 2] * _1739.y)) + (ambientCube[(_1580.z < 0.0) ? 5 : 4] * _1739.z)).xyz;
            break;
        }
        float _1768 = _1580.y;
        _1780 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1768, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1471, 0.0199999995529651641845703125 + _1471, _1768)));
        break;
    } while(false);
    vec3 _1784 = ((((_1543 * (1.0 + (surfaceMoreSky + (_1360 * paintLook.z)))) + (_1573 * (_1360 * paintLook.w))) * _1457) + ((_1780 * _1542) * ((_1465 * _1593.x) + vec3(_1593.y * clamp(50.0 * _1465.y, 0.0, 1.0))))) * _1730;
    vec3 _1794;
    if (surfaceGlow.w > 0.0)
    {
        _1794 = _1784 + (((_1573 * surfaceGlow.w) * _1457) * _1730);
    }
    else
    {
        _1794 = _1784;
    }
    vec3 _2298;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1809;
        int _1813;
        float _2043;
        do
        {
            _1809 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1810 = dFdx(_1809);
            vec3 _1811 = dFdy(_1809);
            _1813 = shadowsEnabled;
            if (_1813 == 0)
            {
                _2043 = 0.0;
                break;
            }
            float _1817 = dot(_296, _1470);
            if (_1817 <= 0.0)
            {
                _2043 = 1.0;
                break;
            }
            if (_1809.z > 1.0)
            {
                _2043 = 0.0;
                break;
            }
            float _1828 = 1.0 - (32.0 * shadowTexel);
            vec2 _1832 = _1809.xy - vec2(0.5);
            vec2 _1837 = abs((_1832 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1841 = max(_1837.x, _1837.y) * 2.0;
            bool _1848;
            if (_1841 >= _1828)
            {
                _1848 = shadowCount > 1;
            }
            else
            {
                _1848 = false;
            }
            int _1849 = int(_1848);
            bool _1850 = false;
            bool _1851 = true;
            float _1867;
            if (!_1848)
            {
                _1867 = _1841;
            }
            else
            {
                vec2 _1862 = abs((_1832 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1867 = max(_1862.x, _1862.y) * 2.0;
            }
            if (_1867 >= _1828)
            {
                _2043 = 0.0;
                break;
            }
            float _1875 = sqrt(1.0 - min(_1817 * _1817, 1.0)) / _1817;
            float _1876 = _1810.x;
            float _1877 = _1811.y;
            float _1879 = _1810.y;
            float _1880 = _1811.x;
            float _1883 = _1810.z;
            float _1885 = _1811.z;
            vec3 _1918 = vec3(_1810.xy * shadowAreas[_1849].x, _1883);
            vec3 _1923 = vec3(_1811.xy * shadowAreas[_1849].x, _1885);
            int _1926 = 0;
            int _1927 = 0;
            float _1933 = shadowTexel * 0.75;
            float _1934 = _1809.z - ((shadowTexelDepth / shadowAreas[_1849].x) * (1.0 + (2.5 * min(max(_1875, min(((length(vec2((_1883 * _1877) - (_1879 * _1885), (_1876 * _1885) - (_1883 * _1880))) / max(abs((_1876 * _1877) - (_1879 * _1880)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_1875 * 1.5) + 1.0)), 5.0))));
            vec2 _1940 = abs(_1918.xy) + abs(_1923.xy);
            float _1944 = max(max(_1940.x, _1940.y), 1.0000000116860974230803549289703e-07);
            float _1947 = min(1.0, (10.0 * shadowTexel) / _1944);
            float _1948 = 0.560000002384185791015625 * _1947;
            vec3 _1949 = _1918 * _1948;
            float _1950 = 0.189999997615814208984375 * _1947;
            vec3 _1951 = _1918 * _1950;
            vec3 _1952 = _1923 * _1948;
            vec3 _1953 = _1923 * _1950;
            float _1955 = shadowTexel * (-0.75);
            vec3 _1957 = (_1951 + _1952) + vec3(_1955, _1955, 0.0);
            vec2 _1961 = vec2(float(_1849 - 2 * (_1849 / 2)), 0.0) + vec3(((_1832 * shadowAreas[_1849].x) + vec2(0.5)) + shadowAreas[_1849].yz, _1934).xy;
            vec3 _1974 = (_1949 - _1953) + vec3(_1933, _1955, 0.0);
            vec3 _1988 = (_1953 - _1949) + vec3(_1955, _1933, 0.0);
            vec3 _2002 = (vec3(_1933, _1933, 0.0) - _1951) - _1952;
            float _2015 = 2.5 * shadowTexel;
            float _2026 = clamp(((((((textureLod(shadowMap, vec3((_1961 + _1957.xy) * shadowSpace, _1934 + min(_1957.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1961 + _1974.xy) * shadowSpace, _1934 + min(_1974.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1961 + _1988.xy) * shadowSpace, _1934 + min(_1988.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1961 + _2002.xy) * shadowSpace, _1934 + min(_2002.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2015 / clamp(1.5 * _1944, shadowTexel * 0.3125, _2015), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _2027 = 2;
            int _2028 = 1;
            float _2042;
            if ((_1848 ? 2 : 1) < shadowCount)
            {
                _2042 = 1.0 - _2026;
            }
            else
            {
                _2042 = (1.0 - _2026) * clamp((_1828 - _1867) * 8.3333339691162109375, 0.0, 1.0);
            }
            _2043 = _2042;
            break;
        } while(false);
        float _2048 = max(min(0.20000000298023223876953125, _1470.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _2055 = (1.0 - _2043) * (smoothstep(0.0, _2048, dot(_296, _1470)) * smoothstep(0.0, _2048 * 0.5, dot(normalize(_306), _1470)));
        bool _2062;
        if (_1813 != 0)
        {
            _2062 = shadowCount == 0;
        }
        else
        {
            _2062 = true;
        }
        bool _2068;
        if (!_2062)
        {
            _2068 = _1809.z > 1.0;
        }
        else
        {
            _2068 = true;
        }
        bool _2093;
        if (!_2068)
        {
            int _2074 = shadowCount - 1;
            vec2 _2083 = abs(((_1809.xy - vec2(0.5)) * shadowAreas[_2074].x) + shadowAreas[_2074].yz);
            _2093 = (max(_2083.x, _2083.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _2093 = true;
        }
        float _2217;
        if (_2093)
        {
            float _2099 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2101;
            _2101 = 1.0;
            float _2102;
            int _2104 = 0;
            for (;;)
            {
                bool _2114;
                if (_2104 < 16)
                {
                    _2114 = _2104 < capsuleCount;
                }
                else
                {
                    _2114 = false;
                }
                if (_2114)
                {
                    vec3 _2119 = capsuleBodies[_2104].xyz - pass_TEXCOORD0;
                    vec3 _2123 = _2119 - (_1470 * clamp(dot(_2119, _1470), 0.0, 10000.0));
                    if (dot(_2123, _2123) > (capsuleParts[_2104].z * capsuleParts[_2104].z))
                    {
                        _2102 = _2101;
                        int _2105 = _2104 + 1;
                        _2101 = _2102;
                        _2104 = _2105;
                        continue;
                    }
                    int _2133 = int(capsuleParts[_2104].x);
                    int _2136 = int(capsuleParts[_2104].y);
                    float _2138;
                    _2138 = _2101;
                    float _2139;
                    int _2141 = _2133;
                    for (;;)
                    {
                        bool _2150;
                        if (_2141 < (_2133 + _2136))
                        {
                            _2150 = _2141 < 96;
                        }
                        else
                        {
                            _2150 = false;
                        }
                        if (_2150)
                        {
                            float _2215;
                            do
                            {
                                vec3 _2158 = capsuleFrom[_2141].xyz - pass_TEXCOORD0;
                                vec3 _2162 = capsuleTo[_2141].xyz - capsuleFrom[_2141].xyz;
                                float _2164 = max(dot(_2162, _2162), 9.9999999392252902907785028219223e-09);
                                float _2165 = dot(_1470, _2162);
                                float _2167 = dot(_2162, _2158);
                                float _2169 = _2164 - (_2165 * _2165);
                                vec3 _2174 = _2158 + (_2162 * clamp((-_2167) / _2164, 0.0, 1.0));
                                if (dot(_2174, _2174) < ((2.25 * capsuleFrom[_2141].w) * capsuleFrom[_2141].w))
                                {
                                    _2215 = 1.0;
                                    break;
                                }
                                float _2190;
                                if (_2169 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2190 = clamp(((dot(_1470, _2158) * _2164) - (_2165 * _2167)) / _2169, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2190 = 0.0;
                                }
                                vec3 _2196 = _2158 + (_2162 * clamp(((_2165 * _2190) - _2167) / _2164, 0.0, 1.0));
                                float _2198 = clamp(dot(_1470, _2196), 0.0, 10000.0);
                                float _2199 = max(_2198, capsuleFrom[_2141].w);
                                float _2203 = length(_2196 - (_1470 * _2198)) / _2199;
                                float _2204 = capsuleFrom[_2141].w / _2199;
                                _2215 = 1.0 - clamp((min(_2203 + _2204, _2099) - max(_2203 - _2204, -_2099)) / (2.0 * _2099), 0.0, 1.0);
                                break;
                            } while(false);
                            _2139 = _2138 * _2215;
                            _2138 = _2139;
                            _2141++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2102 = _2138;
                    int _2105 = _2104 + 1;
                    _2101 = _2102;
                    _2104 = _2105;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2217 = _2055 * _2101;
        }
        else
        {
            _2217 = _2055;
        }
        float _2218 = dot(_1366, _1470);
        vec3 _2221 = normalize(_1470 + _1428);
        vec3 _2222 = cross(_1366, _2221);
        float _2224 = clamp(dot(_1470, _2221), 0.0, 1.0);
        float _2227 = clamp(dot(_1366, _2221), 0.0, 1.0) * _1472;
        float _2231 = _1472 / (dot(_2222, _2222) + (_2227 * _2227));
        float _2294;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2294 = 1.0;
                break;
            }
            vec2 _2271 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2273 = abs(_2271 - vec2(0.5));
            _2294 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2271, 0.0).x, clamp((0.5 - max(_2273.x, _2273.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2298 = _1794 + ((((sunColor * clamp(_2218, 0.0, 1.0)) * (_1457 + (_1465 * min((_2231 * _2231) / (max(_2224 * _2224, 0.100000001490116119384765625) * ((_1472 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1457) * (surfaceGlow.w * clamp(-_2218, 0.0, 1.0)))) * (_2217 * _2294));
    }
    else
    {
        _2298 = _1794;
    }
    vec3 _2300;
    _2300 = _2298;
    vec3 _2301;
    int _2303 = 0;
    for (;;)
    {
        bool _2313;
        if (_2303 < 32)
        {
            _2313 = _2303 < lightCount;
        }
        else
        {
            _2313 = false;
        }
        if (_2313)
        {
            vec3 _2318 = lightPlace[_2303].xyz - pass_TEXCOORD0;
            float _2319 = dot(_2318, _2318);
            float _2322 = lightPlace[_2303].w * lightPlace[_2303].w;
            if (_2319 < _2322)
            {
                int _2334 = int(lightColor[_2303].w) & 3;
                vec3 _2347;
                if (_2334 >= 2)
                {
                    _2347 = _2318 + (lightSide[_2303].xyz * clamp((-dot(_2318, lightSide[_2303].xyz)) / max(dot(lightSide[_2303].xyz, lightSide[_2303].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2347 = _2318;
                }
                float _2348 = dot(_2347, _2347);
                vec3 _2351 = _2347 * inversesqrt(max(_2348, 9.9999999747524270787835121154785e-07));
                float _2352 = _2319 / _2322;
                float _2355 = clamp(1.0 - (_2352 * _2352), 0.0, 1.0);
                float _2361 = (_2355 * _2355) / max(_2348, max(lightAim[_2303].w * lightAim[_2303].w, 0.00999999977648258209228515625));
                float _2385;
                if (_2334 == 1)
                {
                    float _2373 = clamp((dot(-_2351, lightAim[_2303].xyz) - lightSide[_2303].x) * lightSide[_2303].y, 0.0, 1.0);
                    _2385 = _2361 * (_2373 * _2373);
                }
                else
                {
                    float _2384;
                    if (_2334 == 2)
                    {
                        _2384 = _2361 * clamp(-dot(_2351, lightAim[_2303].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2384 = _2361;
                    }
                    _2385 = _2384;
                }
                bvec3 _2394 = bvec3((int(lightColor[_2303].w) & 64) != 0);
                vec3 _2399 = normalize(_2351 + _1428);
                vec3 _2400 = cross(_1366, _2399);
                float _2402 = clamp(dot(_2351, _2399), 0.0, 1.0);
                float _2405 = clamp(dot(_1366, _2399), 0.0, 1.0) * _1472;
                float _2409 = _1472 / (dot(_2400, _2400) + (_2405 * _2405));
                vec3 _2421 = (min(lightColor[_2303].xyz * _2385, vec3(1000.0)) * clamp(dot(_1366, _2351), 0.0, 1.0)) * (vec3(_2394.x ? vec3(0.0).x : _1457.x, _2394.y ? vec3(0.0).y : _1457.y, _2394.z ? vec3(0.0).z : _1457.z) + (_1465 * min((_2409 * _2409) / (max(_2402 * _2402, 0.100000001490116119384765625) * ((_1472 * 4.0) + 2.0)), 64.0)));
                bool _2427;
                if (lightColor[_2303].w >= 128.0)
                {
                    _2427 = any(greaterThan(_2421, vec3(0.0)));
                }
                else
                {
                    _2427 = false;
                }
                vec3 _2556;
                if (_2427)
                {
                    float _2431 = max(length(_2318), 0.001000000047497451305389404296875);
                    vec3 _2433 = _2318 / vec3(_2431);
                    float _2438 = max(max(lightAim[_2303].w, 0.0199999995529651641845703125) / _2431, 0.00200000009499490261077880859375);
                    float _2440;
                    _2440 = 1.0;
                    float _2441;
                    int _2443 = 0;
                    for (;;)
                    {
                        bool _2453;
                        if (_2443 < 16)
                        {
                            _2453 = _2443 < capsuleCount;
                        }
                        else
                        {
                            _2453 = false;
                        }
                        if (_2453)
                        {
                            vec3 _2458 = capsuleBodies[_2443].xyz - pass_TEXCOORD0;
                            vec3 _2462 = _2458 - (_2433 * clamp(dot(_2458, _2433), 0.0, _2431));
                            if (dot(_2462, _2462) > (capsuleParts[_2443].z * capsuleParts[_2443].z))
                            {
                                _2441 = _2440;
                                int _2444 = _2443 + 1;
                                _2440 = _2441;
                                _2443 = _2444;
                                continue;
                            }
                            int _2472 = int(capsuleParts[_2443].x);
                            int _2475 = int(capsuleParts[_2443].y);
                            float _2477;
                            _2477 = _2440;
                            float _2478;
                            int _2480 = _2472;
                            for (;;)
                            {
                                bool _2489;
                                if (_2480 < (_2472 + _2475))
                                {
                                    _2489 = _2480 < 96;
                                }
                                else
                                {
                                    _2489 = false;
                                }
                                if (_2489)
                                {
                                    float _2554;
                                    do
                                    {
                                        vec3 _2497 = capsuleFrom[_2480].xyz - pass_TEXCOORD0;
                                        vec3 _2501 = capsuleTo[_2480].xyz - capsuleFrom[_2480].xyz;
                                        float _2503 = max(dot(_2501, _2501), 9.9999999392252902907785028219223e-09);
                                        float _2504 = dot(_2433, _2501);
                                        float _2506 = dot(_2501, _2497);
                                        float _2508 = _2503 - (_2504 * _2504);
                                        vec3 _2513 = _2497 + (_2501 * clamp((-_2506) / _2503, 0.0, 1.0));
                                        if (dot(_2513, _2513) < ((2.25 * capsuleFrom[_2480].w) * capsuleFrom[_2480].w))
                                        {
                                            _2554 = 1.0;
                                            break;
                                        }
                                        float _2529;
                                        if (_2508 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2529 = clamp(((dot(_2433, _2497) * _2503) - (_2504 * _2506)) / _2508, 0.0, _2431);
                                        }
                                        else
                                        {
                                            _2529 = 0.0;
                                        }
                                        vec3 _2535 = _2497 + (_2501 * clamp(((_2504 * _2529) - _2506) / _2503, 0.0, 1.0));
                                        float _2537 = clamp(dot(_2433, _2535), 0.0, _2431);
                                        float _2538 = max(_2537, capsuleFrom[_2480].w);
                                        float _2542 = length(_2535 - (_2433 * _2537)) / _2538;
                                        float _2543 = capsuleFrom[_2480].w / _2538;
                                        _2554 = 1.0 - clamp((min(_2542 + _2543, _2438) - max(_2542 - _2543, -_2438)) / (2.0 * _2438), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2478 = _2477 * _2554;
                                    _2477 = _2478;
                                    _2480++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _2441 = _2477;
                            int _2444 = _2443 + 1;
                            _2440 = _2441;
                            _2443 = _2444;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2556 = _2421 * _2440;
                }
                else
                {
                    _2556 = _2421;
                }
                _2301 = _2300 + _2556;
            }
            else
            {
                _2301 = _2300;
            }
            _2300 = _2301;
            _2303++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2576;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2569 = texture(texture5, pass_TEXCOORD1).xyz;
        _2576 = surfaceGlow.xyz * (_2569 * ((_2569 * ((_2569 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2576 = surfaceGlow.xyz;
    }
    vec3 _2580 = (_2300 + _2576) * exposure;
    vec3 _2653;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2653 = _2580;
            break;
        }
        vec3 _2588 = pass_TEXCOORD0 - viewPos;
        float _2590 = max(length(_2588), 0.001000000047497451305389404296875);
        float _2592 = dot(_2588, sunDirection) / _2590;
        float _2595 = airAhead * airAhead;
        float _2601 = inversesqrt(max((1.0 + _2595) - ((2.0 * airAhead) * _2592), 9.9999997473787516355514526367188e-05));
        float _2630 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2633 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2634 = _2633 - _2630;
        float _2648;
        if (abs(_2634) > 0.001000000047497451305389404296875)
        {
            _2648 = (exp(-_2630) - exp(-_2633)) / _2634;
        }
        else
        {
            _2648 = exp(-_2630);
        }
        _2653 = mix(((airEven * (1.0 + (_2592 * _2592))) + (airForward * ((((1.0 - _2595) * _2601) * _2601) * _2601))) + airAround, _2580, exp((-airHides) * (_2590 * _2648)));
        break;
    } while(false);
    vec3 _2691;
    if (isUnbounded != 0)
    {
        _2691 = _2653;
    }
    else
    {
        vec3 _2690;
        do
        {
            float _2666 = max(_2653.x, max(_2653.y, _2653.z));
            if (_2666 < 0.7599999904632568359375)
            {
                _2690 = _2653;
                break;
            }
            float _2672 = 1.0 - (0.0576000027358531951904296875 / (_2666 + (-0.519999980926513671875)));
            _2690 = mix(mix(vec3(_2672), (_2653 * _2672) / vec3(_2666), vec3(1.0 / ((0.1500000059604644775390625 * (_2666 - _2672)) + 1.0))), mix(_2653, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2653, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2653)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2691 = _2690;
    }
    vec3 _2763;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2763 = _2691;
            break;
        }
        vec3 _2699 = pass_TEXCOORD0 - viewPos;
        float _2704 = sqrt(dot(_2699, _2699) * dot(sunDirection.xz, sunDirection.xz));
        float _2713;
        if (_2704 > 9.9999997473787516355514526367188e-05)
        {
            _2713 = clamp(dot(_2699.xz, sunDirection.xz) / _2704, 0.0, 1.0);
        }
        else
        {
            _2713 = 0.0;
        }
        float _2740 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2743 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2744 = _2743 - _2740;
        float _2758;
        if (abs(_2744) > 0.001000000047497451305389404296875)
        {
            _2758 = (exp(-_2740) - exp(-_2743)) / _2744;
        }
        else
        {
            _2758 = exp(-_2740);
        }
        _2763 = mix(mix(fogColor, fogSunColor, vec3(_2713)) + (fogGlow * pow(clamp(dot(normalize(_2699), sunDirection), 0.0, 1.0), 12.0)), _2691, vec3(exp(((-fogThickness) * length(_2699)) * _2758)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2763, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
