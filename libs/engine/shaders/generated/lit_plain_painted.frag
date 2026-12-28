// Made from lit_plain_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 9d18e3c8d34ad958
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
    vec3 _284 = normalize(pass_TEXCOORD3);
    vec3 _285 = dFdx(pass_TEXCOORD0);
    vec3 _286 = dFdy(pass_TEXCOORD0);
    vec3 _287 = cross(_285, _286);
    vec3 _294;
    if (dot(_287, _284) < 0.0)
    {
        _294 = -_287;
    }
    else
    {
        _294 = _287;
    }
    vec2 _299 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _300 = _285.xz;
    vec2 _301 = _300 * paintLook.x;
    vec2 _302 = _286.xz;
    vec2 _303 = _302 * paintLook.x;
    float _304 = _284.x;
    float _306 = _284.z;
    bool _308 = abs(_304) > abs(_306);
    vec2 _314;
    if (_308)
    {
        _314 = pass_TEXCOORD0.zy;
    }
    else
    {
        _314 = pass_TEXCOORD0.xy;
    }
    vec2 _315 = _314 * paintLook.x;
    vec2 _321;
    if (_308)
    {
        _321 = _285.zy;
    }
    else
    {
        _321 = _285.xy;
    }
    vec2 _322 = _321 * paintLook.x;
    vec2 _328;
    if (_308)
    {
        _328 = _286.zy;
    }
    else
    {
        _328 = _286.xy;
    }
    vec2 _329 = _328 * paintLook.x;
    float _330 = _284.y;
    float _331 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _330);
    float _332 = 1.0 - _331;
    float _333 = _299.x;
    float _335 = _299.y;
    vec2 _342 = vec2((_333 * 0.800000011920928955078125) - (_335 * 0.60000002384185791015625), (_333 * 0.60000002384185791015625) + (_335 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _343 = _301.x;
    float _345 = _301.y;
    vec2 _352 = vec2((_343 * 0.800000011920928955078125) - (_345 * 0.60000002384185791015625), (_343 * 0.60000002384185791015625) + (_345 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _353 = _303.x;
    float _355 = _303.y;
    vec2 _362 = vec2((_353 * 0.800000011920928955078125) - (_355 * 0.60000002384185791015625), (_353 * 0.60000002384185791015625) + (_355 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _274[5];
    _274[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _274[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _274[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _274[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _274[0] = clamp((((1.0 - _274[1]) - _274[2]) - _274[3]) - _274[4], 0.0, 1.0);
    float _392;
    float _395;
    _392 = paintLayers[3].w;
    _395 = 0.0;
    vec4 _275[5];
    vec3 _276[5];
    vec3 _277[5];
    float _393;
    float _396;
    for (int _397 = 0; _397 < 5; _392 = _393, _395 = _396, _397++)
    {
        _275[_397] = vec4(0.0);
        _276[_397] = vec3(0.0);
        _277[_397] = vec3(1.0);
        if (_274[_397] > 0.0040000001899898052215576171875)
        {
            vec4 _449;
            if (_332 < 1.0)
            {
                vec4 _448;
                do
                {
                    if (_397 == 0)
                    {
                        _448 = textureGrad(texture0, _299, _301, _303);
                        break;
                    }
                    if (_397 == 1)
                    {
                        _448 = textureGrad(texture1, _299, _301, _303);
                        break;
                    }
                    if (_397 == 2)
                    {
                        _448 = textureGrad(texture2, _299, _301, _303);
                        break;
                    }
                    if (_397 == 3)
                    {
                        _448 = textureGrad(texture3, _299, _301, _303);
                        break;
                    }
                    _448 = textureGrad(texture4, _299, _301, _303);
                    break;
                } while(false);
                _449 = _448;
            }
            else
            {
                _449 = vec4(0.0);
            }
            vec4 _489;
            if (_332 > 0.0)
            {
                vec4 _488;
                do
                {
                    if (_397 == 0)
                    {
                        _488 = textureGrad(texture0, _315, _322, _329);
                        break;
                    }
                    if (_397 == 1)
                    {
                        _488 = textureGrad(texture1, _315, _322, _329);
                        break;
                    }
                    if (_397 == 2)
                    {
                        _488 = textureGrad(texture2, _315, _322, _329);
                        break;
                    }
                    if (_397 == 3)
                    {
                        _488 = textureGrad(texture3, _315, _322, _329);
                        break;
                    }
                    _488 = textureGrad(texture4, _315, _322, _329);
                    break;
                } while(false);
                _489 = _488;
            }
            else
            {
                _489 = vec4(0.0);
            }
            _275[_397] = mix(_449, _489, vec4(_332));
            vec4 _526;
            do
            {
                if (_397 == 0)
                {
                    _526 = textureGrad(texture0, _342, _352, _362);
                    break;
                }
                if (_397 == 1)
                {
                    _526 = textureGrad(texture1, _342, _352, _362);
                    break;
                }
                if (_397 == 2)
                {
                    _526 = textureGrad(texture2, _342, _352, _362);
                    break;
                }
                if (_397 == 3)
                {
                    _526 = textureGrad(texture3, _342, _352, _362);
                    break;
                }
                _526 = textureGrad(texture4, _342, _352, _362);
                break;
            } while(false);
            _275[_397].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _526.z));
            vec2 _537 = ((_449.xy * 2.0) - vec2(1.0)) * (_331 * 2.0);
            vec2 _542 = ((_489.xy * 2.0) - vec2(1.0)) * (_332 * 2.0);
            vec3 _555;
            if (_308)
            {
                _555 = vec3(0.0, _542.yx);
            }
            else
            {
                _555 = vec3(_542, 0.0);
            }
            _276[_397] = vec3(_537.x, 0.0, _537.y) + _555;
            float _1283;
            if (_397 == 3)
            {
                float _560 = length(_285);
                float _561 = length(_286);
                float _565 = max(min(_560, _561), max(_560, _561) * 0.300000011920928955078125);
                vec2 _569 = pass_TEXCOORD0.xz - paintSand[0].xy;
                vec2 _593;
                if (paintSand[1].x > 0.0)
                {
                    vec2 _577 = abs(_569 - paintSand[0].zw);
                    _593 = textureLod(texture5, _569 * paintSand[1].x, 0.0).xy * (1.0 - smoothstep(0.85000002384185791015625, 1.0, max(_577.x, _577.y) / paintSand[1].y));
                }
                else
                {
                    _593 = vec2(0.0);
                }
                float _595 = smoothstep(0.0500000007450580596923828125, 0.60000002384185791015625, _593.x);
                float _597 = (1.0 - _595) * _331;
                vec2 _1002;
                float _1003;
                if (_597 > 0.0)
                {
                    vec3 _994;
                    do
                    {
                        vec2 _606 = pass_TEXCOORD0.xz * 1.0499999523162841796875;
                        vec2 _607 = floor(_606);
                        ivec2 _608 = ivec2(_607);
                        vec2 _609 = _606 - _607;
                        vec2 _613 = (_609 * _609) * (vec2(3.0) - (_609 * 2.0));
                        uint _624 = ((uint(_608.x) * 73856093u) ^ (uint(_608.y) * 19349663u)) ^ 250478373u;
                        uint _627 = (_624 ^ (_624 >> 15u)) * 2246822519u;
                        uint _630 = (_627 ^ (_627 >> 13u)) * 3266489917u;
                        float _635 = float((_630 ^ (_630 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _636 = _608 + ivec2(1, 0);
                        uint _644 = ((uint(_636.x) * 73856093u) ^ (uint(_636.y) * 19349663u)) ^ 250478373u;
                        uint _647 = (_644 ^ (_644 >> 15u)) * 2246822519u;
                        uint _650 = (_647 ^ (_647 >> 13u)) * 3266489917u;
                        float _655 = float((_650 ^ (_650 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _656 = _608 + ivec2(0, 1);
                        uint _664 = ((uint(_656.x) * 73856093u) ^ (uint(_656.y) * 19349663u)) ^ 250478373u;
                        uint _667 = (_664 ^ (_664 >> 15u)) * 2246822519u;
                        uint _670 = (_667 ^ (_667 >> 13u)) * 3266489917u;
                        float _675 = float((_670 ^ (_670 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _678 = _608 + ivec2(1);
                        uint _686 = ((uint(_678.x) * 73856093u) ^ (uint(_678.y) * 19349663u)) ^ 250478373u;
                        uint _689 = (_686 ^ (_686 >> 15u)) * 2246822519u;
                        uint _692 = (_689 ^ (_689 >> 13u)) * 3266489917u;
                        float _698 = ((_635 - _655) - _675) + (float((_692 ^ (_692 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _699 = _655 - _635;
                        float _700 = _675 - _635;
                        float _707 = _613.x;
                        float _710 = _613.y;
                        float _717 = ((((_635 + (_699 * _707)) + (_700 * _710)) + ((_698 * _707) * _710)) * 2.0) - 1.0;
                        vec2 _721 = pass_TEXCOORD0.xz * 3.099999904632568359375;
                        vec2 _722 = floor(_721);
                        ivec2 _723 = ivec2(_722);
                        vec2 _724 = _721 - _722;
                        vec2 _728 = (_724 * _724) * (vec2(3.0) - (_724 * 2.0));
                        uint _739 = ((uint(_723.x) * 73856093u) ^ (uint(_723.y) * 19349663u)) ^ 417463955u;
                        uint _742 = (_739 ^ (_739 >> 15u)) * 2246822519u;
                        uint _745 = (_742 ^ (_742 >> 13u)) * 3266489917u;
                        float _750 = float((_745 ^ (_745 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _751 = _723 + ivec2(1, 0);
                        uint _759 = ((uint(_751.x) * 73856093u) ^ (uint(_751.y) * 19349663u)) ^ 417463955u;
                        uint _762 = (_759 ^ (_759 >> 15u)) * 2246822519u;
                        uint _765 = (_762 ^ (_762 >> 13u)) * 3266489917u;
                        float _770 = float((_765 ^ (_765 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _771 = _723 + ivec2(0, 1);
                        uint _779 = ((uint(_771.x) * 73856093u) ^ (uint(_771.y) * 19349663u)) ^ 417463955u;
                        uint _782 = (_779 ^ (_779 >> 15u)) * 2246822519u;
                        uint _785 = (_782 ^ (_782 >> 13u)) * 3266489917u;
                        float _790 = float((_785 ^ (_785 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _793 = _723 + ivec2(1);
                        uint _801 = ((uint(_793.x) * 73856093u) ^ (uint(_793.y) * 19349663u)) ^ 417463955u;
                        uint _804 = (_801 ^ (_801 >> 15u)) * 2246822519u;
                        uint _807 = (_804 ^ (_804 >> 13u)) * 3266489917u;
                        float _813 = ((_750 - _770) - _790) + (float((_807 ^ (_807 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _814 = _770 - _750;
                        float _815 = _790 - _750;
                        float _822 = _728.x;
                        float _825 = _728.y;
                        float _832 = ((((_750 + (_814 * _822)) + (_815 * _825)) + ((_813 * _822) * _825)) * 2.0) - 1.0;
                        vec2 _848 = ((paintSand[1].zw * vec2(10.5263156890869140625)) + (vec3((((_609 * 6.0) * (vec2(1.0) - _609)) * (vec2(_699, _700) + (_613.yx * _698))) * 2.0, _717).xy * 1.5750000476837158203125)) + (vec3((((_724 * 6.0) * (vec2(1.0) - _724)) * (vec2(_814, _815) + (_728.yx * _813))) * 2.0, _832).xy * 0.99199998378753662109375);
                        float _853 = abs(dot(_848, _300)) + abs(dot(_848, _302));
                        float _855 = 1.0 - smoothstep(0.25, 0.699999988079071044921875, _853);
                        if (_855 <= 0.0)
                        {
                            _994 = vec3(0.0, 0.0, 0.4000000059604644775390625);
                            break;
                        }
                        vec2 _859 = pass_TEXCOORD0.xz * 0.800000011920928955078125;
                        vec2 _860 = floor(_859);
                        ivec2 _861 = ivec2(_860);
                        vec2 _862 = _859 - _860;
                        vec2 _866 = (_862 * _862) * (vec2(3.0) - (_862 * 2.0));
                        uint _874 = ((uint(_861.x) * 73856093u) ^ (uint(_861.y) * 19349663u)) ^ 584449537u;
                        uint _877 = (_874 ^ (_874 >> 15u)) * 2246822519u;
                        uint _880 = (_877 ^ (_877 >> 13u)) * 3266489917u;
                        float _885 = float((_880 ^ (_880 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _886 = _861 + ivec2(1, 0);
                        uint _894 = ((uint(_886.x) * 73856093u) ^ (uint(_886.y) * 19349663u)) ^ 584449537u;
                        uint _897 = (_894 ^ (_894 >> 15u)) * 2246822519u;
                        uint _900 = (_897 ^ (_897 >> 13u)) * 3266489917u;
                        float _905 = float((_900 ^ (_900 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _906 = _861 + ivec2(0, 1);
                        uint _914 = ((uint(_906.x) * 73856093u) ^ (uint(_906.y) * 19349663u)) ^ 584449537u;
                        uint _917 = (_914 ^ (_914 >> 15u)) * 2246822519u;
                        uint _920 = (_917 ^ (_917 >> 13u)) * 3266489917u;
                        float _925 = float((_920 ^ (_920 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _928 = _861 + ivec2(1);
                        uint _936 = ((uint(_928.x) * 73856093u) ^ (uint(_928.y) * 19349663u)) ^ 584449537u;
                        uint _939 = (_936 ^ (_936 >> 15u)) * 2246822519u;
                        uint _942 = (_939 ^ (_939 >> 13u)) * 3266489917u;
                        float _950 = _866.x;
                        float _954 = _866.y;
                        float _966 = 0.4000000059604644775390625 + (0.60000002384185791015625 * clamp(((((((_885 + ((_905 - _885) * _950)) + ((_925 - _885) * _954)) + (((((_885 - _905) - _925) + (float((_942 ^ (_942 >> 16u)) >> 8u) * 5.9604644775390625e-08)) * _950) * _954)) * 2.0) - 1.0) * 0.89999997615814208984375) + 0.550000011920928955078125, 0.0, 1.0));
                        float _967 = fract(((dot(pass_TEXCOORD0.xz, paintSand[1].zw) * 10.5263156890869140625) + (_717 * 1.5)) + (_832 * 0.319999992847442626953125));
                        float _969 = clamp(_967 * 1.470588207244873046875, 0.0, 1.0);
                        float _974 = max(0.0500000007450580596923828125, _853 * 0.5);
                        float _977 = smoothstep(0.680000007152557373046875 - _974, 0.680000007152557373046875 + _974, _967);
                        float _979 = 1.0 - clamp((_967 - 0.680000007152557373046875) * 3.125, 0.0, 1.0);
                        vec2 _988 = _848 * (((mix(_969 * 2.94117641448974609375, _979 * (-6.25), _977) * 0.0089999996125698089599609375) * _966) * _855);
                        _994 = vec3(_988, mix(0.4000000059604644775390625, mix(_969 * _969, _979 * _979, _977), _966 * _855));
                        break;
                    } while(false);
                    vec3 _995 = _994 * _597;
                    _1002 = _995.xy;
                    _1003 = 1.0 + ((_995.z - (0.4000000059604644775390625 * _597)) * 0.119999997317790985107421875);
                }
                else
                {
                    _1002 = vec2(0.0);
                    _1003 = 1.0;
                }
                float _1007 = (_595 * mix(0.25, 1.0, _593.y)) * _330;
                float _1010 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _565 * 33.33333587646484375);
                vec3 _1131;
                if (_1010 > 0.0)
                {
                    vec2 _1015 = pass_TEXCOORD0.xz * vec2(33.33333587646484375);
                    vec2 _1016 = floor(_1015);
                    ivec2 _1017 = ivec2(_1016);
                    vec2 _1018 = _1015 - _1016;
                    vec2 _1022 = (_1018 * _1018) * (vec2(3.0) - (_1018 * 2.0));
                    uint _1033 = ((uint(_1017.x) * 73856093u) ^ (uint(_1017.y) * 19349663u)) ^ 918420701u;
                    uint _1036 = (_1033 ^ (_1033 >> 15u)) * 2246822519u;
                    uint _1039 = (_1036 ^ (_1036 >> 13u)) * 3266489917u;
                    float _1044 = float((_1039 ^ (_1039 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1045 = _1017 + ivec2(1, 0);
                    uint _1053 = ((uint(_1045.x) * 73856093u) ^ (uint(_1045.y) * 19349663u)) ^ 918420701u;
                    uint _1056 = (_1053 ^ (_1053 >> 15u)) * 2246822519u;
                    uint _1059 = (_1056 ^ (_1056 >> 13u)) * 3266489917u;
                    float _1064 = float((_1059 ^ (_1059 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1065 = _1017 + ivec2(0, 1);
                    uint _1073 = ((uint(_1065.x) * 73856093u) ^ (uint(_1065.y) * 19349663u)) ^ 918420701u;
                    uint _1076 = (_1073 ^ (_1073 >> 15u)) * 2246822519u;
                    uint _1079 = (_1076 ^ (_1076 >> 13u)) * 3266489917u;
                    float _1084 = float((_1079 ^ (_1079 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1087 = _1017 + ivec2(1);
                    uint _1095 = ((uint(_1087.x) * 73856093u) ^ (uint(_1087.y) * 19349663u)) ^ 918420701u;
                    uint _1098 = (_1095 ^ (_1095 >> 15u)) * 2246822519u;
                    uint _1101 = (_1098 ^ (_1098 >> 13u)) * 3266489917u;
                    float _1107 = ((_1044 - _1064) - _1084) + (float((_1101 ^ (_1101 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1108 = _1064 - _1044;
                    float _1109 = _1084 - _1044;
                    float _1116 = _1022.x;
                    float _1119 = _1022.y;
                    _1131 = vec3((((_1018 * 6.0) * (vec2(1.0) - _1018)) * (vec2(_1108, _1109) + (_1022.yx * _1107))) * 2.0, ((((_1044 + (_1108 * _1116)) + (_1109 * _1119)) + ((_1107 * _1116) * _1119)) * 2.0) - 1.0) * _1010;
                }
                else
                {
                    _1131 = vec3(0.0);
                }
                float _1138 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _565 * 249.9999847412109375);
                vec3 _1259;
                if (_1138 > 0.0)
                {
                    vec2 _1143 = pass_TEXCOORD0.xz * vec2(249.9999847412109375);
                    vec2 _1144 = floor(_1143);
                    ivec2 _1145 = ivec2(_1144);
                    vec2 _1146 = _1143 - _1144;
                    vec2 _1150 = (_1146 * _1146) * (vec2(3.0) - (_1146 * 2.0));
                    uint _1161 = ((uint(_1145.x) * 73856093u) ^ (uint(_1145.y) * 19349663u)) ^ 1419377447u;
                    uint _1164 = (_1161 ^ (_1161 >> 15u)) * 2246822519u;
                    uint _1167 = (_1164 ^ (_1164 >> 13u)) * 3266489917u;
                    float _1172 = float((_1167 ^ (_1167 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1173 = _1145 + ivec2(1, 0);
                    uint _1181 = ((uint(_1173.x) * 73856093u) ^ (uint(_1173.y) * 19349663u)) ^ 1419377447u;
                    uint _1184 = (_1181 ^ (_1181 >> 15u)) * 2246822519u;
                    uint _1187 = (_1184 ^ (_1184 >> 13u)) * 3266489917u;
                    float _1192 = float((_1187 ^ (_1187 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1193 = _1145 + ivec2(0, 1);
                    uint _1201 = ((uint(_1193.x) * 73856093u) ^ (uint(_1193.y) * 19349663u)) ^ 1419377447u;
                    uint _1204 = (_1201 ^ (_1201 >> 15u)) * 2246822519u;
                    uint _1207 = (_1204 ^ (_1204 >> 13u)) * 3266489917u;
                    float _1212 = float((_1207 ^ (_1207 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1215 = _1145 + ivec2(1);
                    uint _1223 = ((uint(_1215.x) * 73856093u) ^ (uint(_1215.y) * 19349663u)) ^ 1419377447u;
                    uint _1226 = (_1223 ^ (_1223 >> 15u)) * 2246822519u;
                    uint _1229 = (_1226 ^ (_1226 >> 13u)) * 3266489917u;
                    float _1235 = ((_1172 - _1192) - _1212) + (float((_1229 ^ (_1229 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1236 = _1192 - _1172;
                    float _1237 = _1212 - _1172;
                    float _1244 = _1150.x;
                    float _1247 = _1150.y;
                    _1259 = vec3((((_1146 * 6.0) * (vec2(1.0) - _1146)) * (vec2(_1236, _1237) + (_1150.yx * _1235))) * 2.0, ((((_1172 + (_1236 * _1244)) + (_1237 * _1247)) + ((_1235 * _1244) * _1247)) * 2.0) - 1.0) * _1138;
                }
                else
                {
                    _1259 = vec3(0.0);
                }
                vec2 _1262 = (_1002 + (_1131.xy * mix(0.02999999932944774627685546875, 0.119999997317790985107421875, _1007))) + (_1259.xy * 0.100000001490116119384765625);
                float _1273 = smoothstep(0.0500000007450580596923828125, 0.75, _593.y + ((_1131.z * 0.1500000059604644775390625) * _593.y));
                _277[_397] = mix(vec3(1.0), vec3(0.4699999988079071044921875, 0.439999997615814208984375, 0.4199999868869781494140625), vec3(_1273)) * (_1003 + ((_1259.z * 0.0500000007450580596923828125) + (_1131.z * mix(0.014999999664723873138427734375, 0.0500000007450580596923828125, _1007))));
                _276[_397] += vec3(_1262.x, 0.0, _1262.y);
                _1283 = mix(paintLayers[3].w, 0.62000000476837158203125, _1273);
            }
            else
            {
                _1283 = _392;
            }
            _393 = _1283;
            _396 = max(_395, _275[_397].w + (_274[_397] * 1.60000002384185791015625));
        }
        else
        {
            _393 = _392;
            _396 = _395;
        }
    }
    vec2 _1291;
    vec3 _1294;
    vec3 _1296;
    float _1298;
    _1291 = vec2(0.0);
    _1294 = vec3(0.0);
    _1296 = vec3(0.0);
    _1298 = 0.0;
    vec2 _1292;
    vec3 _1295;
    vec3 _1297;
    float _1299;
    for (int _1300 = 0; _1300 < 5; _1291 = _1292, _1294 = _1295, _1296 = _1297, _1298 = _1299, _1300++)
    {
        float _1319;
        if (_274[_1300] > 0.0040000001899898052215576171875)
        {
            _1319 = max(((_275[_1300].w + (_274[_1300] * 1.60000002384185791015625)) - _395) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _1319 = 0.0;
        }
        _1295 = _1294 + ((paintLayers[_1300].xyz * _277[_1300]) * ((_275[_1300].z * 2.0) * _1319));
        _1297 = _1296 + (_276[_1300] * _1319);
        float _1340;
        if (_1300 == 3)
        {
            _1340 = _392;
        }
        else
        {
            _1340 = paintLayers[_1300].w;
        }
        _1292 = _1291 + (vec2(_1340, _275[_1300].w) * _1319);
        _1299 = _1298 + _1319;
    }
    float _1345 = max(_1298, 9.9999997473787516355514526367188e-05);
    float _1348 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _1349 = vec3(_1345);
    float _1351 = 1.0 - _1348;
    vec3 _1354 = normalize(_284 - ((_1296 / _1349) * _1351));
    float _1363 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _1291.y / _1345)), 1.0, _1348);
    float _1372;
    if (_274[0] > 0.0040000001899898052215576171875)
    {
        _1372 = 0.5 + _275[0].z;
    }
    else
    {
        _1372 = 1.0;
    }
    vec3 _1374;
    _1374 = vec3(0.0);
    for (int _1377 = 0; _1377 < 5; )
    {
        _1374 += (max((pow(max(paintLayers[_1377].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _274[_1377]);
        _1377++;
        continue;
    }
    vec3 _1402 = clamp((pass_TEXCOORD2.xyz - (_1374 * _1351)) / vec3(max(_1348, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _1410 = mix(_1294 / _1349, (_1402 * ((_1402 * ((_1402 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _1372, vec3(_1348));
    vec3 _1416 = normalize(viewPos - pass_TEXCOORD0);
    float _1429;
    if ((surfaceMaps & 1) != 0)
    {
        _1429 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _1429 = surfaceNumbers.x;
    }
    float _1430 = clamp(mix(_1291.x / _1345, 1.0, _1348), 0.07999999821186065673828125, 1.0);
    vec3 _1431 = dFdx(_1354);
    vec3 _1432 = dFdy(_1354);
    float _1437 = _1430 * _1430;
    float _1443 = sqrt(sqrt(clamp((_1437 * _1437) + min(0.25 * (dot(_1431, _1431) + dot(_1432, _1432)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1445 = _1410 * (1.0 - _1429);
    vec3 _1453 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1410, vec3(_1429)) * _1351;
    vec3 _1458 = normalize(sunDirection);
    float _1459 = _1443 * _1443;
    float _1460 = max(_1459, 0.02999999932944774627685546875);
    vec3 _1461 = _1354 * _1354;
    float _1467 = _1461.x;
    float _1474 = _1461.y;
    float _1482 = _1461.z;
    vec3 _1485 = (((ambientCube[int(_1354.x < 0.0)] * _1467) + (ambientCube[(_1354.y < 0.0) ? 3 : 2] * _1474)) + (ambientCube[(_1354.z < 0.0) ? 5 : 4] * _1482)).xyz;
    float _1530;
    vec3 _1531;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1494 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1499 = _284 * _284;
        vec3 _1524 = ((_1494 * _1494) * bakedRange) * clamp(_1485 / max((((ambientCube[int(_304 < 0.0)] * _1499.x) + (ambientCube[(_330 < 0.0) ? 3 : 2] * _1499.y)) + (ambientCube[(_306 < 0.0) ? 5 : 4] * _1499.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1530 = clamp(dot(_1524, vec3(0.333000004291534423828125)) / max(dot(_1485, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1531 = _1524;
    }
    else
    {
        _1530 = 1.0;
        _1531 = _1485;
    }
    vec3 _1540 = -_1354;
    vec3 _1561 = (((ambientCube[int(_1540.x < 0.0)] * _1467) + (ambientCube[(_1540.y < 0.0) ? 3 : 2] * _1474)) + (ambientCube[(_1540.z < 0.0) ? 5 : 4] * _1482)).xyz;
    vec3 _1568 = reflect(-_1416, _1354);
    vec4 _1570 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1443) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1571 = _1570.x;
    vec2 _1581 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1571 * _1571, exp2((-9.27999973297119140625) * max(dot(_1354, _1416), 0.001000000047497451305389404296875))) * _1571) + _1570.y)) + _1570.zw;
    vec3 _1640;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1599 = _1568 * _1568;
            _1640 = (((ambientCube[int(_1568.x < 0.0)] * _1599.x) + (ambientCube[(_1568.y < 0.0) ? 3 : 2] * _1599.y)) + (ambientCube[(_1568.z < 0.0) ? 5 : 4] * _1599.z)).xyz;
            break;
        }
        float _1628 = _1568.y;
        _1640 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1628, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1459, 0.0199999995529651641845703125 + _1459, _1628)));
        break;
    } while(false);
    vec3 _1644 = ((((_1531 * (1.0 + (surfaceMoreSky + (_1348 * paintLook.z)))) + (_1561 * (_1348 * paintLook.w))) * _1445) + ((_1640 * _1530) * ((_1453 * _1581.x) + vec3(_1581.y * clamp(50.0 * _1453.y, 0.0, 1.0))))) * _1363;
    vec3 _1654;
    if (surfaceGlow.w > 0.0)
    {
        _1654 = _1644 + (((_1561 * surfaceGlow.w) * _1445) * _1363);
    }
    else
    {
        _1654 = _1644;
    }
    vec3 _1996;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1903;
        do
        {
            vec3 _1669 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1670 = dFdx(_1669);
            vec3 _1671 = dFdy(_1669);
            if (shadowsEnabled == 0)
            {
                _1903 = 0.0;
                break;
            }
            float _1677 = dot(_284, _1458);
            if (_1677 <= 0.0)
            {
                _1903 = 1.0;
                break;
            }
            float _1681 = _1669.z;
            if (_1681 > 1.0)
            {
                _1903 = 0.0;
                break;
            }
            float _1688 = 1.0 - (32.0 * shadowTexel);
            vec2 _1692 = _1669.xy - vec2(0.5);
            vec2 _1697 = abs((_1692 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1701 = max(_1697.x, _1697.y) * 2.0;
            bool _1708;
            if (_1701 >= _1688)
            {
                _1708 = shadowCount > 1;
            }
            else
            {
                _1708 = false;
            }
            int _1709 = int(_1708);
            bool _1710 = false;
            bool _1711 = true;
            float _1727;
            if (!_1708)
            {
                _1727 = _1701;
            }
            else
            {
                vec2 _1722 = abs((_1692 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1727 = max(_1722.x, _1722.y) * 2.0;
            }
            if (_1727 >= _1688)
            {
                _1903 = 0.0;
                break;
            }
            float _1735 = sqrt(1.0 - min(_1677 * _1677, 1.0)) / _1677;
            float _1736 = _1670.x;
            float _1737 = _1671.y;
            float _1739 = _1670.y;
            float _1740 = _1671.x;
            float _1743 = _1670.z;
            float _1745 = _1671.z;
            vec3 _1778 = vec3(_1670.xy * shadowAreas[_1709].x, _1743);
            vec3 _1783 = vec3(_1671.xy * shadowAreas[_1709].x, _1745);
            int _1786 = 0;
            int _1787 = 0;
            float _1793 = shadowTexel * 0.75;
            float _1794 = _1681 - ((shadowTexelDepth / shadowAreas[_1709].x) * (1.0 + (2.5 * min(max(_1735, min(((length(vec2((_1743 * _1737) - (_1739 * _1745), (_1736 * _1745) - (_1743 * _1740))) / max(abs((_1736 * _1737) - (_1739 * _1740)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_1735 * 1.5) + 1.0)), 5.0))));
            vec2 _1800 = abs(_1778.xy) + abs(_1783.xy);
            float _1804 = max(max(_1800.x, _1800.y), 1.0000000116860974230803549289703e-07);
            float _1807 = min(1.0, (10.0 * shadowTexel) / _1804);
            float _1808 = 0.560000002384185791015625 * _1807;
            vec3 _1809 = _1778 * _1808;
            float _1810 = 0.189999997615814208984375 * _1807;
            vec3 _1811 = _1778 * _1810;
            vec3 _1812 = _1783 * _1808;
            vec3 _1813 = _1783 * _1810;
            float _1815 = shadowTexel * (-0.75);
            vec3 _1817 = (_1811 + _1812) + vec3(_1815, _1815, 0.0);
            vec2 _1821 = vec2(float(_1709 - 2 * (_1709 / 2)), 0.0) + vec3(((_1692 * shadowAreas[_1709].x) + vec2(0.5)) + shadowAreas[_1709].yz, _1794).xy;
            vec3 _1834 = (_1809 - _1813) + vec3(_1793, _1815, 0.0);
            vec3 _1848 = (_1813 - _1809) + vec3(_1815, _1793, 0.0);
            vec3 _1862 = (vec3(_1793, _1793, 0.0) - _1811) - _1812;
            float _1875 = 2.5 * shadowTexel;
            float _1886 = clamp(((((((textureLod(shadowMap, vec3((_1821 + _1817.xy) * shadowSpace, _1794 + min(_1817.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1821 + _1834.xy) * shadowSpace, _1794 + min(_1834.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1821 + _1848.xy) * shadowSpace, _1794 + min(_1848.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1821 + _1862.xy) * shadowSpace, _1794 + min(_1862.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1875 / clamp(1.5 * _1804, shadowTexel * 0.3125, _1875), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1887 = 2;
            int _1888 = 1;
            float _1902;
            if ((_1708 ? 2 : 1) < shadowCount)
            {
                _1902 = 1.0 - _1886;
            }
            else
            {
                _1902 = (1.0 - _1886) * clamp((_1688 - _1727) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1903 = _1902;
            break;
        } while(false);
        float _1908 = max(min(0.20000000298023223876953125, _1458.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _1916 = dot(_1354, _1458);
        vec3 _1919 = normalize(_1458 + _1416);
        vec3 _1920 = cross(_1354, _1919);
        float _1922 = clamp(dot(_1458, _1919), 0.0, 1.0);
        float _1925 = clamp(dot(_1354, _1919), 0.0, 1.0) * _1460;
        float _1929 = _1460 / (dot(_1920, _1920) + (_1925 * _1925));
        float _1992;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1992 = 1.0;
                break;
            }
            vec2 _1969 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1971 = abs(_1969 - vec2(0.5));
            _1992 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1969, 0.0).x, clamp((0.5 - max(_1971.x, _1971.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1996 = _1654 + ((((sunColor * clamp(_1916, 0.0, 1.0)) * (_1445 + (_1453 * min((_1929 * _1929) / (max(_1922 * _1922, 0.100000001490116119384765625) * ((_1460 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1445) * (surfaceGlow.w * clamp(-_1916, 0.0, 1.0)))) * (((1.0 - _1903) * (smoothstep(0.0, _1908, dot(_284, _1458)) * smoothstep(0.0, _1908 * 0.5, dot(normalize(_294), _1458)))) * _1992));
    }
    else
    {
        _1996 = _1654;
    }
    vec3 _1998;
    _1998 = _1996;
    vec3 _1999;
    int _2001 = 0;
    for (;;)
    {
        bool _2011;
        if (_2001 < 32)
        {
            _2011 = _2001 < lightCount;
        }
        else
        {
            _2011 = false;
        }
        if (_2011)
        {
            vec3 _2016 = lightPlace[_2001].xyz - pass_TEXCOORD0;
            float _2017 = dot(_2016, _2016);
            float _2020 = lightPlace[_2001].w * lightPlace[_2001].w;
            if (_2017 < _2020)
            {
                int _2032 = int(lightColor[_2001].w) & 3;
                vec3 _2045;
                if (_2032 >= 2)
                {
                    _2045 = _2016 + (lightSide[_2001].xyz * clamp((-dot(_2016, lightSide[_2001].xyz)) / max(dot(lightSide[_2001].xyz, lightSide[_2001].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2045 = _2016;
                }
                float _2046 = dot(_2045, _2045);
                vec3 _2049 = _2045 * inversesqrt(max(_2046, 9.9999999747524270787835121154785e-07));
                float _2050 = _2017 / _2020;
                float _2053 = clamp(1.0 - (_2050 * _2050), 0.0, 1.0);
                float _2059 = (_2053 * _2053) / max(_2046, max(lightAim[_2001].w * lightAim[_2001].w, 0.00999999977648258209228515625));
                float _2083;
                if (_2032 == 1)
                {
                    float _2071 = clamp((dot(-_2049, lightAim[_2001].xyz) - lightSide[_2001].x) * lightSide[_2001].y, 0.0, 1.0);
                    _2083 = _2059 * (_2071 * _2071);
                }
                else
                {
                    float _2082;
                    if (_2032 == 2)
                    {
                        _2082 = _2059 * clamp(-dot(_2049, lightAim[_2001].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2082 = _2059;
                    }
                    _2083 = _2082;
                }
                bvec3 _2092 = bvec3((int(lightColor[_2001].w) & 64) != 0);
                vec3 _2097 = normalize(_2049 + _1416);
                vec3 _2098 = cross(_1354, _2097);
                float _2100 = clamp(dot(_2049, _2097), 0.0, 1.0);
                float _2103 = clamp(dot(_1354, _2097), 0.0, 1.0) * _1460;
                float _2107 = _1460 / (dot(_2098, _2098) + (_2103 * _2103));
                _1999 = _1998 + ((min(lightColor[_2001].xyz * _2083, vec3(1000.0)) * clamp(dot(_1354, _2049), 0.0, 1.0)) * (vec3(_2092.x ? vec3(0.0).x : _1445.x, _2092.y ? vec3(0.0).y : _1445.y, _2092.z ? vec3(0.0).z : _1445.z) + (_1453 * min((_2107 * _2107) / (max(_2100 * _2100, 0.100000001490116119384765625) * ((_1460 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1999 = _1998;
            }
            _1998 = _1999;
            _2001++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2139;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2132 = texture(texture5, pass_TEXCOORD1).xyz;
        _2139 = surfaceGlow.xyz * (_2132 * ((_2132 * ((_2132 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2139 = surfaceGlow.xyz;
    }
    vec3 _2143 = (_1998 + _2139) * exposure;
    vec3 _2216;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2216 = _2143;
            break;
        }
        vec3 _2151 = pass_TEXCOORD0 - viewPos;
        float _2153 = max(length(_2151), 0.001000000047497451305389404296875);
        float _2155 = dot(_2151, sunDirection) / _2153;
        float _2158 = airAhead * airAhead;
        float _2164 = inversesqrt(max((1.0 + _2158) - ((2.0 * airAhead) * _2155), 9.9999997473787516355514526367188e-05));
        float _2193 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2196 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2197 = _2196 - _2193;
        float _2211;
        if (abs(_2197) > 0.001000000047497451305389404296875)
        {
            _2211 = (exp(-_2193) - exp(-_2196)) / _2197;
        }
        else
        {
            _2211 = exp(-_2193);
        }
        _2216 = mix(((airEven * (1.0 + (_2155 * _2155))) + (airForward * ((((1.0 - _2158) * _2164) * _2164) * _2164))) + airAround, _2143, exp((-airHides) * (_2153 * _2211)));
        break;
    } while(false);
    vec3 _2254;
    if (isUnbounded != 0)
    {
        _2254 = _2216;
    }
    else
    {
        vec3 _2253;
        do
        {
            float _2229 = max(_2216.x, max(_2216.y, _2216.z));
            if (_2229 < 0.7599999904632568359375)
            {
                _2253 = _2216;
                break;
            }
            float _2235 = 1.0 - (0.0576000027358531951904296875 / (_2229 + (-0.519999980926513671875)));
            _2253 = mix(mix(vec3(_2235), (_2216 * _2235) / vec3(_2229), vec3(1.0 / ((0.1500000059604644775390625 * (_2229 - _2235)) + 1.0))), mix(_2216, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2216, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2216)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2254 = _2253;
    }
    vec3 _2326;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2326 = _2254;
            break;
        }
        vec3 _2262 = pass_TEXCOORD0 - viewPos;
        float _2267 = sqrt(dot(_2262, _2262) * dot(sunDirection.xz, sunDirection.xz));
        float _2276;
        if (_2267 > 9.9999997473787516355514526367188e-05)
        {
            _2276 = clamp(dot(_2262.xz, sunDirection.xz) / _2267, 0.0, 1.0);
        }
        else
        {
            _2276 = 0.0;
        }
        float _2303 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2306 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2307 = _2306 - _2303;
        float _2321;
        if (abs(_2307) > 0.001000000047497451305389404296875)
        {
            _2321 = (exp(-_2303) - exp(-_2306)) / _2307;
        }
        else
        {
            _2321 = exp(-_2303);
        }
        _2326 = mix(mix(fogColor, fogSunColor, vec3(_2276)) + (fogGlow * pow(clamp(dot(normalize(_2262), sunDirection), 0.0, 1.0), 12.0)), _2254, vec3(exp(((-fogThickness) * length(_2262)) * _2321)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2326, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
