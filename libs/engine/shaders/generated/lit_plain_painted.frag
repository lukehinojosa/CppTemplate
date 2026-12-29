// Made from lit_plain_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 615716a337291301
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
    vec3 _285 = normalize(pass_TEXCOORD3);
    vec3 _286 = dFdx(pass_TEXCOORD0);
    vec3 _287 = dFdy(pass_TEXCOORD0);
    vec3 _288 = cross(_286, _287);
    vec3 _295;
    if (dot(_288, _285) < 0.0)
    {
        _295 = -_288;
    }
    else
    {
        _295 = _288;
    }
    vec2 _300 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _301 = _286.xz;
    vec2 _302 = _301 * paintLook.x;
    vec2 _303 = _287.xz;
    vec2 _304 = _303 * paintLook.x;
    float _305 = _285.x;
    float _307 = _285.z;
    bool _309 = abs(_305) > abs(_307);
    vec2 _315;
    if (_309)
    {
        _315 = pass_TEXCOORD0.zy;
    }
    else
    {
        _315 = pass_TEXCOORD0.xy;
    }
    vec2 _316 = _315 * paintLook.x;
    vec2 _322;
    if (_309)
    {
        _322 = _286.zy;
    }
    else
    {
        _322 = _286.xy;
    }
    vec2 _323 = _322 * paintLook.x;
    vec2 _329;
    if (_309)
    {
        _329 = _287.zy;
    }
    else
    {
        _329 = _287.xy;
    }
    vec2 _330 = _329 * paintLook.x;
    float _331 = _285.y;
    float _332 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _331);
    float _333 = 1.0 - _332;
    float _334 = _300.x;
    float _336 = _300.y;
    vec2 _343 = vec2((_334 * 0.800000011920928955078125) - (_336 * 0.60000002384185791015625), (_334 * 0.60000002384185791015625) + (_336 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _344 = _302.x;
    float _346 = _302.y;
    vec2 _353 = vec2((_344 * 0.800000011920928955078125) - (_346 * 0.60000002384185791015625), (_344 * 0.60000002384185791015625) + (_346 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _354 = _304.x;
    float _356 = _304.y;
    vec2 _363 = vec2((_354 * 0.800000011920928955078125) - (_356 * 0.60000002384185791015625), (_354 * 0.60000002384185791015625) + (_356 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _275[5];
    _275[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _275[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _275[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _275[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _275[0] = clamp((((1.0 - _275[1]) - _275[2]) - _275[3]) - _275[4], 0.0, 1.0);
    float _393;
    float _396;
    _393 = paintLayers[3].w;
    _396 = 0.0;
    vec4 _276[5];
    vec3 _277[5];
    vec3 _278[5];
    float _394;
    float _397;
    for (int _398 = 0; _398 < 5; _393 = _394, _396 = _397, _398++)
    {
        _276[_398] = vec4(0.0);
        _277[_398] = vec3(0.0);
        _278[_398] = vec3(1.0);
        if (_275[_398] > 0.0040000001899898052215576171875)
        {
            vec4 _450;
            if (_333 < 1.0)
            {
                vec4 _449;
                do
                {
                    if (_398 == 0)
                    {
                        _449 = textureGrad(texture0, _300, _302, _304);
                        break;
                    }
                    if (_398 == 1)
                    {
                        _449 = textureGrad(texture1, _300, _302, _304);
                        break;
                    }
                    if (_398 == 2)
                    {
                        _449 = textureGrad(texture2, _300, _302, _304);
                        break;
                    }
                    if (_398 == 3)
                    {
                        _449 = textureGrad(texture3, _300, _302, _304);
                        break;
                    }
                    _449 = textureGrad(texture4, _300, _302, _304);
                    break;
                } while(false);
                _450 = _449;
            }
            else
            {
                _450 = vec4(0.0);
            }
            vec4 _490;
            if (_333 > 0.0)
            {
                vec4 _489;
                do
                {
                    if (_398 == 0)
                    {
                        _489 = textureGrad(texture0, _316, _323, _330);
                        break;
                    }
                    if (_398 == 1)
                    {
                        _489 = textureGrad(texture1, _316, _323, _330);
                        break;
                    }
                    if (_398 == 2)
                    {
                        _489 = textureGrad(texture2, _316, _323, _330);
                        break;
                    }
                    if (_398 == 3)
                    {
                        _489 = textureGrad(texture3, _316, _323, _330);
                        break;
                    }
                    _489 = textureGrad(texture4, _316, _323, _330);
                    break;
                } while(false);
                _490 = _489;
            }
            else
            {
                _490 = vec4(0.0);
            }
            _276[_398] = mix(_450, _490, vec4(_333));
            vec4 _527;
            do
            {
                if (_398 == 0)
                {
                    _527 = textureGrad(texture0, _343, _353, _363);
                    break;
                }
                if (_398 == 1)
                {
                    _527 = textureGrad(texture1, _343, _353, _363);
                    break;
                }
                if (_398 == 2)
                {
                    _527 = textureGrad(texture2, _343, _353, _363);
                    break;
                }
                if (_398 == 3)
                {
                    _527 = textureGrad(texture3, _343, _353, _363);
                    break;
                }
                _527 = textureGrad(texture4, _343, _353, _363);
                break;
            } while(false);
            _276[_398].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _527.z));
            vec2 _538 = ((_450.xy * 2.0) - vec2(1.0)) * (_332 * 2.0);
            vec2 _543 = ((_490.xy * 2.0) - vec2(1.0)) * (_333 * 2.0);
            vec3 _556;
            if (_309)
            {
                _556 = vec3(0.0, _543.yx);
            }
            else
            {
                _556 = vec3(_543, 0.0);
            }
            _277[_398] = vec3(_538.x, 0.0, _538.y) + _556;
            float _1291;
            if (_398 == 3)
            {
                float _561 = length(_286);
                float _562 = length(_287);
                float _566 = max(min(_561, _562), max(_561, _562) * 0.300000011920928955078125);
                vec2 _570 = pass_TEXCOORD0.xz - paintSand[0].xy;
                vec3 _594;
                if (paintSand[1].x > 0.0)
                {
                    vec2 _578 = abs(_570 - paintSand[0].zw);
                    _594 = textureLod(texture5, _570 * paintSand[1].x, 0.0).xyz * (1.0 - smoothstep(0.85000002384185791015625, 1.0, max(_578.x, _578.y) / paintSand[1].y));
                }
                else
                {
                    _594 = vec3(0.0);
                }
                float _596 = smoothstep(0.0500000007450580596923828125, 0.60000002384185791015625, _594.x);
                float _598 = (1.0 - _596) * _332;
                vec2 _1003;
                float _1004;
                if (_598 > 0.0)
                {
                    vec3 _995;
                    do
                    {
                        vec2 _607 = pass_TEXCOORD0.xz * 1.0499999523162841796875;
                        vec2 _608 = floor(_607);
                        ivec2 _609 = ivec2(_608);
                        vec2 _610 = _607 - _608;
                        vec2 _614 = (_610 * _610) * (vec2(3.0) - (_610 * 2.0));
                        uint _625 = ((uint(_609.x) * 73856093u) ^ (uint(_609.y) * 19349663u)) ^ 250478373u;
                        uint _628 = (_625 ^ (_625 >> 15u)) * 2246822519u;
                        uint _631 = (_628 ^ (_628 >> 13u)) * 3266489917u;
                        float _636 = float((_631 ^ (_631 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _637 = _609 + ivec2(1, 0);
                        uint _645 = ((uint(_637.x) * 73856093u) ^ (uint(_637.y) * 19349663u)) ^ 250478373u;
                        uint _648 = (_645 ^ (_645 >> 15u)) * 2246822519u;
                        uint _651 = (_648 ^ (_648 >> 13u)) * 3266489917u;
                        float _656 = float((_651 ^ (_651 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _657 = _609 + ivec2(0, 1);
                        uint _665 = ((uint(_657.x) * 73856093u) ^ (uint(_657.y) * 19349663u)) ^ 250478373u;
                        uint _668 = (_665 ^ (_665 >> 15u)) * 2246822519u;
                        uint _671 = (_668 ^ (_668 >> 13u)) * 3266489917u;
                        float _676 = float((_671 ^ (_671 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _679 = _609 + ivec2(1);
                        uint _687 = ((uint(_679.x) * 73856093u) ^ (uint(_679.y) * 19349663u)) ^ 250478373u;
                        uint _690 = (_687 ^ (_687 >> 15u)) * 2246822519u;
                        uint _693 = (_690 ^ (_690 >> 13u)) * 3266489917u;
                        float _699 = ((_636 - _656) - _676) + (float((_693 ^ (_693 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _700 = _656 - _636;
                        float _701 = _676 - _636;
                        float _708 = _614.x;
                        float _711 = _614.y;
                        float _718 = ((((_636 + (_700 * _708)) + (_701 * _711)) + ((_699 * _708) * _711)) * 2.0) - 1.0;
                        vec2 _722 = pass_TEXCOORD0.xz * 3.099999904632568359375;
                        vec2 _723 = floor(_722);
                        ivec2 _724 = ivec2(_723);
                        vec2 _725 = _722 - _723;
                        vec2 _729 = (_725 * _725) * (vec2(3.0) - (_725 * 2.0));
                        uint _740 = ((uint(_724.x) * 73856093u) ^ (uint(_724.y) * 19349663u)) ^ 417463955u;
                        uint _743 = (_740 ^ (_740 >> 15u)) * 2246822519u;
                        uint _746 = (_743 ^ (_743 >> 13u)) * 3266489917u;
                        float _751 = float((_746 ^ (_746 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _752 = _724 + ivec2(1, 0);
                        uint _760 = ((uint(_752.x) * 73856093u) ^ (uint(_752.y) * 19349663u)) ^ 417463955u;
                        uint _763 = (_760 ^ (_760 >> 15u)) * 2246822519u;
                        uint _766 = (_763 ^ (_763 >> 13u)) * 3266489917u;
                        float _771 = float((_766 ^ (_766 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _772 = _724 + ivec2(0, 1);
                        uint _780 = ((uint(_772.x) * 73856093u) ^ (uint(_772.y) * 19349663u)) ^ 417463955u;
                        uint _783 = (_780 ^ (_780 >> 15u)) * 2246822519u;
                        uint _786 = (_783 ^ (_783 >> 13u)) * 3266489917u;
                        float _791 = float((_786 ^ (_786 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _794 = _724 + ivec2(1);
                        uint _802 = ((uint(_794.x) * 73856093u) ^ (uint(_794.y) * 19349663u)) ^ 417463955u;
                        uint _805 = (_802 ^ (_802 >> 15u)) * 2246822519u;
                        uint _808 = (_805 ^ (_805 >> 13u)) * 3266489917u;
                        float _814 = ((_751 - _771) - _791) + (float((_808 ^ (_808 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _815 = _771 - _751;
                        float _816 = _791 - _751;
                        float _823 = _729.x;
                        float _826 = _729.y;
                        float _833 = ((((_751 + (_815 * _823)) + (_816 * _826)) + ((_814 * _823) * _826)) * 2.0) - 1.0;
                        vec2 _849 = ((paintSand[1].zw * vec2(10.5263156890869140625)) + (vec3((((_610 * 6.0) * (vec2(1.0) - _610)) * (vec2(_700, _701) + (_614.yx * _699))) * 2.0, _718).xy * 1.5750000476837158203125)) + (vec3((((_725 * 6.0) * (vec2(1.0) - _725)) * (vec2(_815, _816) + (_729.yx * _814))) * 2.0, _833).xy * 0.99199998378753662109375);
                        float _854 = abs(dot(_849, _301)) + abs(dot(_849, _303));
                        float _856 = 1.0 - smoothstep(0.25, 0.699999988079071044921875, _854);
                        if (_856 <= 0.0)
                        {
                            _995 = vec3(0.0, 0.0, 0.4000000059604644775390625);
                            break;
                        }
                        vec2 _860 = pass_TEXCOORD0.xz * 0.800000011920928955078125;
                        vec2 _861 = floor(_860);
                        ivec2 _862 = ivec2(_861);
                        vec2 _863 = _860 - _861;
                        vec2 _867 = (_863 * _863) * (vec2(3.0) - (_863 * 2.0));
                        uint _875 = ((uint(_862.x) * 73856093u) ^ (uint(_862.y) * 19349663u)) ^ 584449537u;
                        uint _878 = (_875 ^ (_875 >> 15u)) * 2246822519u;
                        uint _881 = (_878 ^ (_878 >> 13u)) * 3266489917u;
                        float _886 = float((_881 ^ (_881 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _887 = _862 + ivec2(1, 0);
                        uint _895 = ((uint(_887.x) * 73856093u) ^ (uint(_887.y) * 19349663u)) ^ 584449537u;
                        uint _898 = (_895 ^ (_895 >> 15u)) * 2246822519u;
                        uint _901 = (_898 ^ (_898 >> 13u)) * 3266489917u;
                        float _906 = float((_901 ^ (_901 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _907 = _862 + ivec2(0, 1);
                        uint _915 = ((uint(_907.x) * 73856093u) ^ (uint(_907.y) * 19349663u)) ^ 584449537u;
                        uint _918 = (_915 ^ (_915 >> 15u)) * 2246822519u;
                        uint _921 = (_918 ^ (_918 >> 13u)) * 3266489917u;
                        float _926 = float((_921 ^ (_921 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _929 = _862 + ivec2(1);
                        uint _937 = ((uint(_929.x) * 73856093u) ^ (uint(_929.y) * 19349663u)) ^ 584449537u;
                        uint _940 = (_937 ^ (_937 >> 15u)) * 2246822519u;
                        uint _943 = (_940 ^ (_940 >> 13u)) * 3266489917u;
                        float _951 = _867.x;
                        float _955 = _867.y;
                        float _967 = 0.4000000059604644775390625 + (0.60000002384185791015625 * clamp(((((((_886 + ((_906 - _886) * _951)) + ((_926 - _886) * _955)) + (((((_886 - _906) - _926) + (float((_943 ^ (_943 >> 16u)) >> 8u) * 5.9604644775390625e-08)) * _951) * _955)) * 2.0) - 1.0) * 0.89999997615814208984375) + 0.550000011920928955078125, 0.0, 1.0));
                        float _968 = fract(((dot(pass_TEXCOORD0.xz, paintSand[1].zw) * 10.5263156890869140625) + (_718 * 1.5)) + (_833 * 0.319999992847442626953125));
                        float _970 = clamp(_968 * 1.470588207244873046875, 0.0, 1.0);
                        float _975 = max(0.0500000007450580596923828125, _854 * 0.5);
                        float _978 = smoothstep(0.680000007152557373046875 - _975, 0.680000007152557373046875 + _975, _968);
                        float _980 = 1.0 - clamp((_968 - 0.680000007152557373046875) * 3.125, 0.0, 1.0);
                        vec2 _989 = _849 * (((mix(_970 * 2.94117641448974609375, _980 * (-6.25), _978) * 0.0089999996125698089599609375) * _967) * _856);
                        _995 = vec3(_989, mix(0.4000000059604644775390625, mix(_970 * _970, _980 * _980, _978), _967 * _856));
                        break;
                    } while(false);
                    vec3 _996 = _995 * _598;
                    _1003 = _996.xy;
                    _1004 = 1.0 + ((_996.z - (0.4000000059604644775390625 * _598)) * 0.119999997317790985107421875);
                }
                else
                {
                    _1003 = vec2(0.0);
                    _1004 = 1.0;
                }
                float _1008 = (_596 * mix(0.25, 1.0, _594.y)) * _331;
                float _1011 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _566 * 33.33333587646484375);
                vec3 _1132;
                if (_1011 > 0.0)
                {
                    vec2 _1016 = pass_TEXCOORD0.xz * vec2(33.33333587646484375);
                    vec2 _1017 = floor(_1016);
                    ivec2 _1018 = ivec2(_1017);
                    vec2 _1019 = _1016 - _1017;
                    vec2 _1023 = (_1019 * _1019) * (vec2(3.0) - (_1019 * 2.0));
                    uint _1034 = ((uint(_1018.x) * 73856093u) ^ (uint(_1018.y) * 19349663u)) ^ 918420701u;
                    uint _1037 = (_1034 ^ (_1034 >> 15u)) * 2246822519u;
                    uint _1040 = (_1037 ^ (_1037 >> 13u)) * 3266489917u;
                    float _1045 = float((_1040 ^ (_1040 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1046 = _1018 + ivec2(1, 0);
                    uint _1054 = ((uint(_1046.x) * 73856093u) ^ (uint(_1046.y) * 19349663u)) ^ 918420701u;
                    uint _1057 = (_1054 ^ (_1054 >> 15u)) * 2246822519u;
                    uint _1060 = (_1057 ^ (_1057 >> 13u)) * 3266489917u;
                    float _1065 = float((_1060 ^ (_1060 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1066 = _1018 + ivec2(0, 1);
                    uint _1074 = ((uint(_1066.x) * 73856093u) ^ (uint(_1066.y) * 19349663u)) ^ 918420701u;
                    uint _1077 = (_1074 ^ (_1074 >> 15u)) * 2246822519u;
                    uint _1080 = (_1077 ^ (_1077 >> 13u)) * 3266489917u;
                    float _1085 = float((_1080 ^ (_1080 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1088 = _1018 + ivec2(1);
                    uint _1096 = ((uint(_1088.x) * 73856093u) ^ (uint(_1088.y) * 19349663u)) ^ 918420701u;
                    uint _1099 = (_1096 ^ (_1096 >> 15u)) * 2246822519u;
                    uint _1102 = (_1099 ^ (_1099 >> 13u)) * 3266489917u;
                    float _1108 = ((_1045 - _1065) - _1085) + (float((_1102 ^ (_1102 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1109 = _1065 - _1045;
                    float _1110 = _1085 - _1045;
                    float _1117 = _1023.x;
                    float _1120 = _1023.y;
                    _1132 = vec3((((_1019 * 6.0) * (vec2(1.0) - _1019)) * (vec2(_1109, _1110) + (_1023.yx * _1108))) * 2.0, ((((_1045 + (_1109 * _1117)) + (_1110 * _1120)) + ((_1108 * _1117) * _1120)) * 2.0) - 1.0) * _1011;
                }
                else
                {
                    _1132 = vec3(0.0);
                }
                float _1139 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _566 * 249.9999847412109375);
                vec3 _1260;
                if (_1139 > 0.0)
                {
                    vec2 _1144 = pass_TEXCOORD0.xz * vec2(249.9999847412109375);
                    vec2 _1145 = floor(_1144);
                    ivec2 _1146 = ivec2(_1145);
                    vec2 _1147 = _1144 - _1145;
                    vec2 _1151 = (_1147 * _1147) * (vec2(3.0) - (_1147 * 2.0));
                    uint _1162 = ((uint(_1146.x) * 73856093u) ^ (uint(_1146.y) * 19349663u)) ^ 1419377447u;
                    uint _1165 = (_1162 ^ (_1162 >> 15u)) * 2246822519u;
                    uint _1168 = (_1165 ^ (_1165 >> 13u)) * 3266489917u;
                    float _1173 = float((_1168 ^ (_1168 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1174 = _1146 + ivec2(1, 0);
                    uint _1182 = ((uint(_1174.x) * 73856093u) ^ (uint(_1174.y) * 19349663u)) ^ 1419377447u;
                    uint _1185 = (_1182 ^ (_1182 >> 15u)) * 2246822519u;
                    uint _1188 = (_1185 ^ (_1185 >> 13u)) * 3266489917u;
                    float _1193 = float((_1188 ^ (_1188 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1194 = _1146 + ivec2(0, 1);
                    uint _1202 = ((uint(_1194.x) * 73856093u) ^ (uint(_1194.y) * 19349663u)) ^ 1419377447u;
                    uint _1205 = (_1202 ^ (_1202 >> 15u)) * 2246822519u;
                    uint _1208 = (_1205 ^ (_1205 >> 13u)) * 3266489917u;
                    float _1213 = float((_1208 ^ (_1208 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1216 = _1146 + ivec2(1);
                    uint _1224 = ((uint(_1216.x) * 73856093u) ^ (uint(_1216.y) * 19349663u)) ^ 1419377447u;
                    uint _1227 = (_1224 ^ (_1224 >> 15u)) * 2246822519u;
                    uint _1230 = (_1227 ^ (_1227 >> 13u)) * 3266489917u;
                    float _1236 = ((_1173 - _1193) - _1213) + (float((_1230 ^ (_1230 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1237 = _1193 - _1173;
                    float _1238 = _1213 - _1173;
                    float _1245 = _1151.x;
                    float _1248 = _1151.y;
                    _1260 = vec3((((_1147 * 6.0) * (vec2(1.0) - _1147)) * (vec2(_1237, _1238) + (_1151.yx * _1236))) * 2.0, ((((_1173 + (_1237 * _1245)) + (_1238 * _1248)) + ((_1236 * _1245) * _1248)) * 2.0) - 1.0) * _1139;
                }
                else
                {
                    _1260 = vec3(0.0);
                }
                vec2 _1263 = (_1003 + (_1132.xy * mix(0.02999999932944774627685546875, 0.119999997317790985107421875, _1008))) + (_1260.xy * 0.100000001490116119384765625);
                float _1274 = smoothstep(0.0500000007450580596923828125, 0.75, _594.y + ((_1132.z * 0.1500000059604644775390625) * _594.y));
                _278[_398] = (mix(vec3(1.0), vec3(0.4699999988079071044921875, 0.439999997615814208984375, 0.4199999868869781494140625), vec3(_1274)) * (_1004 + ((_1260.z * 0.0500000007450580596923828125) + (_1132.z * mix(0.014999999664723873138427734375, 0.0500000007450580596923828125, _1008))))) * mix(1.0, 0.87999999523162841796875, _594.z);
                _277[_398] += (vec3(_1263.x, 0.0, _1263.y) * (1.0 - (0.800000011920928955078125 * _594.z)));
                _1291 = mix(mix(paintLayers[3].w, 0.62000000476837158203125, _1274), 0.119999997317790985107421875, _594.z);
            }
            else
            {
                _1291 = _393;
            }
            _394 = _1291;
            _397 = max(_396, _276[_398].w + (_275[_398] * 1.60000002384185791015625));
        }
        else
        {
            _394 = _393;
            _397 = _396;
        }
    }
    vec2 _1299;
    vec3 _1302;
    vec3 _1304;
    float _1306;
    _1299 = vec2(0.0);
    _1302 = vec3(0.0);
    _1304 = vec3(0.0);
    _1306 = 0.0;
    vec2 _1300;
    vec3 _1303;
    vec3 _1305;
    float _1307;
    for (int _1308 = 0; _1308 < 5; _1299 = _1300, _1302 = _1303, _1304 = _1305, _1306 = _1307, _1308++)
    {
        float _1327;
        if (_275[_1308] > 0.0040000001899898052215576171875)
        {
            _1327 = max(((_276[_1308].w + (_275[_1308] * 1.60000002384185791015625)) - _396) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _1327 = 0.0;
        }
        _1303 = _1302 + ((paintLayers[_1308].xyz * _278[_1308]) * ((_276[_1308].z * 2.0) * _1327));
        _1305 = _1304 + (_277[_1308] * _1327);
        float _1348;
        if (_1308 == 3)
        {
            _1348 = _393;
        }
        else
        {
            _1348 = paintLayers[_1308].w;
        }
        _1300 = _1299 + (vec2(_1348, _276[_1308].w) * _1327);
        _1307 = _1306 + _1327;
    }
    float _1353 = max(_1306, 9.9999997473787516355514526367188e-05);
    float _1356 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _1357 = vec3(_1353);
    float _1359 = 1.0 - _1356;
    vec3 _1362 = normalize(_285 - ((_1304 / _1357) * _1359));
    float _1371 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _1299.y / _1353)), 1.0, _1356);
    float _1380;
    if (_275[0] > 0.0040000001899898052215576171875)
    {
        _1380 = 0.5 + _276[0].z;
    }
    else
    {
        _1380 = 1.0;
    }
    vec3 _1382;
    _1382 = vec3(0.0);
    for (int _1385 = 0; _1385 < 5; )
    {
        _1382 += (max((pow(max(paintLayers[_1385].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _275[_1385]);
        _1385++;
        continue;
    }
    vec3 _1410 = clamp((pass_TEXCOORD2.xyz - (_1382 * _1359)) / vec3(max(_1356, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _1418 = mix(_1302 / _1357, (_1410 * ((_1410 * ((_1410 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _1380, vec3(_1356));
    vec3 _1424 = normalize(viewPos - pass_TEXCOORD0);
    float _1437;
    if ((surfaceMaps & 1) != 0)
    {
        _1437 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _1437 = surfaceNumbers.x;
    }
    float _1438 = clamp(mix(_1299.x / _1353, 1.0, _1356), 0.07999999821186065673828125, 1.0);
    vec3 _1439 = dFdx(_1362);
    vec3 _1440 = dFdy(_1362);
    float _1445 = _1438 * _1438;
    float _1451 = sqrt(sqrt(clamp((_1445 * _1445) + min(0.25 * (dot(_1439, _1439) + dot(_1440, _1440)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1453 = _1418 * (1.0 - _1437);
    vec3 _1461 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1418, vec3(_1437)) * _1359;
    vec3 _1466 = normalize(sunDirection);
    float _1467 = _1451 * _1451;
    float _1468 = max(_1467, 0.02999999932944774627685546875);
    vec3 _1469 = _1362 * _1362;
    float _1475 = _1469.x;
    float _1482 = _1469.y;
    float _1490 = _1469.z;
    vec3 _1493 = (((ambientCube[int(_1362.x < 0.0)] * _1475) + (ambientCube[(_1362.y < 0.0) ? 3 : 2] * _1482)) + (ambientCube[(_1362.z < 0.0) ? 5 : 4] * _1490)).xyz;
    float _1538;
    vec3 _1539;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1502 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1507 = _285 * _285;
        vec3 _1532 = ((_1502 * _1502) * bakedRange) * clamp(_1493 / max((((ambientCube[int(_305 < 0.0)] * _1507.x) + (ambientCube[(_331 < 0.0) ? 3 : 2] * _1507.y)) + (ambientCube[(_307 < 0.0) ? 5 : 4] * _1507.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1538 = clamp(dot(_1532, vec3(0.333000004291534423828125)) / max(dot(_1493, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1539 = _1532;
    }
    else
    {
        _1538 = 1.0;
        _1539 = _1493;
    }
    vec3 _1548 = -_1362;
    vec3 _1569 = (((ambientCube[int(_1548.x < 0.0)] * _1475) + (ambientCube[(_1548.y < 0.0) ? 3 : 2] * _1482)) + (ambientCube[(_1548.z < 0.0) ? 5 : 4] * _1490)).xyz;
    vec3 _1576 = reflect(-_1424, _1362);
    vec4 _1578 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1451) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1579 = _1578.x;
    vec2 _1589 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1579 * _1579, exp2((-9.27999973297119140625) * max(dot(_1362, _1424), 0.001000000047497451305389404296875))) * _1579) + _1578.y)) + _1578.zw;
    vec3 _1648;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1607 = _1576 * _1576;
            _1648 = (((ambientCube[int(_1576.x < 0.0)] * _1607.x) + (ambientCube[(_1576.y < 0.0) ? 3 : 2] * _1607.y)) + (ambientCube[(_1576.z < 0.0) ? 5 : 4] * _1607.z)).xyz;
            break;
        }
        float _1636 = _1576.y;
        _1648 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1636, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1467, 0.0199999995529651641845703125 + _1467, _1636)));
        break;
    } while(false);
    vec3 _1652 = ((((_1539 * (1.0 + (surfaceMoreSky + (_1356 * paintLook.z)))) + (_1569 * (_1356 * paintLook.w))) * _1453) + ((_1648 * _1538) * ((_1461 * _1589.x) + vec3(_1589.y * clamp(50.0 * _1461.y, 0.0, 1.0))))) * _1371;
    vec3 _1662;
    if (surfaceGlow.w > 0.0)
    {
        _1662 = _1652 + (((_1569 * surfaceGlow.w) * _1453) * _1371);
    }
    else
    {
        _1662 = _1652;
    }
    vec3 _2004;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1911;
        do
        {
            vec3 _1677 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1678 = dFdx(_1677);
            vec3 _1679 = dFdy(_1677);
            if (shadowsEnabled == 0)
            {
                _1911 = 0.0;
                break;
            }
            float _1685 = dot(_285, _1466);
            if (_1685 <= 0.0)
            {
                _1911 = 1.0;
                break;
            }
            float _1689 = _1677.z;
            if (_1689 > 1.0)
            {
                _1911 = 0.0;
                break;
            }
            float _1696 = 1.0 - (32.0 * shadowTexel);
            vec2 _1700 = _1677.xy - vec2(0.5);
            vec2 _1705 = abs((_1700 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1709 = max(_1705.x, _1705.y) * 2.0;
            bool _1716;
            if (_1709 >= _1696)
            {
                _1716 = shadowCount > 1;
            }
            else
            {
                _1716 = false;
            }
            int _1717 = int(_1716);
            bool _1718 = false;
            bool _1719 = true;
            float _1735;
            if (!_1716)
            {
                _1735 = _1709;
            }
            else
            {
                vec2 _1730 = abs((_1700 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1735 = max(_1730.x, _1730.y) * 2.0;
            }
            if (_1735 >= _1696)
            {
                _1911 = 0.0;
                break;
            }
            float _1743 = sqrt(1.0 - min(_1685 * _1685, 1.0)) / _1685;
            float _1744 = _1678.x;
            float _1745 = _1679.y;
            float _1747 = _1678.y;
            float _1748 = _1679.x;
            float _1751 = _1678.z;
            float _1753 = _1679.z;
            vec3 _1786 = vec3(_1678.xy * shadowAreas[_1717].x, _1751);
            vec3 _1791 = vec3(_1679.xy * shadowAreas[_1717].x, _1753);
            int _1794 = 0;
            int _1795 = 0;
            float _1801 = shadowTexel * 0.75;
            float _1802 = _1689 - ((shadowTexelDepth / shadowAreas[_1717].x) * (1.0 + (2.5 * min(max(_1743, min(((length(vec2((_1751 * _1745) - (_1747 * _1753), (_1744 * _1753) - (_1751 * _1748))) / max(abs((_1744 * _1745) - (_1747 * _1748)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_1743 * 1.5) + 1.0)), 5.0))));
            vec2 _1808 = abs(_1786.xy) + abs(_1791.xy);
            float _1812 = max(max(_1808.x, _1808.y), 1.0000000116860974230803549289703e-07);
            float _1815 = min(1.0, (10.0 * shadowTexel) / _1812);
            float _1816 = 0.560000002384185791015625 * _1815;
            vec3 _1817 = _1786 * _1816;
            float _1818 = 0.189999997615814208984375 * _1815;
            vec3 _1819 = _1786 * _1818;
            vec3 _1820 = _1791 * _1816;
            vec3 _1821 = _1791 * _1818;
            float _1823 = shadowTexel * (-0.75);
            vec3 _1825 = (_1819 + _1820) + vec3(_1823, _1823, 0.0);
            vec2 _1829 = vec2(float(_1717 - 2 * (_1717 / 2)), 0.0) + vec3(((_1700 * shadowAreas[_1717].x) + vec2(0.5)) + shadowAreas[_1717].yz, _1802).xy;
            vec3 _1842 = (_1817 - _1821) + vec3(_1801, _1823, 0.0);
            vec3 _1856 = (_1821 - _1817) + vec3(_1823, _1801, 0.0);
            vec3 _1870 = (vec3(_1801, _1801, 0.0) - _1819) - _1820;
            float _1883 = 2.5 * shadowTexel;
            float _1894 = clamp(((((((textureLod(shadowMap, vec3((_1829 + _1825.xy) * shadowSpace, _1802 + min(_1825.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1829 + _1842.xy) * shadowSpace, _1802 + min(_1842.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1829 + _1856.xy) * shadowSpace, _1802 + min(_1856.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1829 + _1870.xy) * shadowSpace, _1802 + min(_1870.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1883 / clamp(1.5 * _1812, shadowTexel * 0.3125, _1883), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1895 = 2;
            int _1896 = 1;
            float _1910;
            if ((_1716 ? 2 : 1) < shadowCount)
            {
                _1910 = 1.0 - _1894;
            }
            else
            {
                _1910 = (1.0 - _1894) * clamp((_1696 - _1735) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1911 = _1910;
            break;
        } while(false);
        float _1916 = max(min(0.20000000298023223876953125, _1466.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _1924 = dot(_1362, _1466);
        vec3 _1927 = normalize(_1466 + _1424);
        vec3 _1928 = cross(_1362, _1927);
        float _1930 = clamp(dot(_1466, _1927), 0.0, 1.0);
        float _1933 = clamp(dot(_1362, _1927), 0.0, 1.0) * _1468;
        float _1937 = _1468 / (dot(_1928, _1928) + (_1933 * _1933));
        float _2000;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2000 = 1.0;
                break;
            }
            vec2 _1977 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1979 = abs(_1977 - vec2(0.5));
            _2000 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1977, 0.0).x, clamp((0.5 - max(_1979.x, _1979.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2004 = _1662 + ((((sunColor * clamp(_1924, 0.0, 1.0)) * (_1453 + (_1461 * min((_1937 * _1937) / (max(_1930 * _1930, 0.100000001490116119384765625) * ((_1468 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1453) * (surfaceGlow.w * clamp(-_1924, 0.0, 1.0)))) * (((1.0 - _1911) * (smoothstep(0.0, _1916, dot(_285, _1466)) * smoothstep(0.0, _1916 * 0.5, dot(normalize(_295), _1466)))) * _2000));
    }
    else
    {
        _2004 = _1662;
    }
    vec3 _2006;
    _2006 = _2004;
    vec3 _2007;
    int _2009 = 0;
    for (;;)
    {
        bool _2019;
        if (_2009 < 32)
        {
            _2019 = _2009 < lightCount;
        }
        else
        {
            _2019 = false;
        }
        if (_2019)
        {
            vec3 _2024 = lightPlace[_2009].xyz - pass_TEXCOORD0;
            float _2025 = dot(_2024, _2024);
            float _2028 = lightPlace[_2009].w * lightPlace[_2009].w;
            if (_2025 < _2028)
            {
                int _2040 = int(lightColor[_2009].w) & 3;
                vec3 _2053;
                if (_2040 >= 2)
                {
                    _2053 = _2024 + (lightSide[_2009].xyz * clamp((-dot(_2024, lightSide[_2009].xyz)) / max(dot(lightSide[_2009].xyz, lightSide[_2009].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2053 = _2024;
                }
                float _2054 = dot(_2053, _2053);
                vec3 _2057 = _2053 * inversesqrt(max(_2054, 9.9999999747524270787835121154785e-07));
                float _2058 = _2025 / _2028;
                float _2061 = clamp(1.0 - (_2058 * _2058), 0.0, 1.0);
                float _2067 = (_2061 * _2061) / max(_2054, max(lightAim[_2009].w * lightAim[_2009].w, 0.00999999977648258209228515625));
                float _2091;
                if (_2040 == 1)
                {
                    float _2079 = clamp((dot(-_2057, lightAim[_2009].xyz) - lightSide[_2009].x) * lightSide[_2009].y, 0.0, 1.0);
                    _2091 = _2067 * (_2079 * _2079);
                }
                else
                {
                    float _2090;
                    if (_2040 == 2)
                    {
                        _2090 = _2067 * clamp(-dot(_2057, lightAim[_2009].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2090 = _2067;
                    }
                    _2091 = _2090;
                }
                bvec3 _2100 = bvec3((int(lightColor[_2009].w) & 64) != 0);
                vec3 _2105 = normalize(_2057 + _1424);
                vec3 _2106 = cross(_1362, _2105);
                float _2108 = clamp(dot(_2057, _2105), 0.0, 1.0);
                float _2111 = clamp(dot(_1362, _2105), 0.0, 1.0) * _1468;
                float _2115 = _1468 / (dot(_2106, _2106) + (_2111 * _2111));
                _2007 = _2006 + ((min(lightColor[_2009].xyz * _2091, vec3(1000.0)) * clamp(dot(_1362, _2057), 0.0, 1.0)) * (vec3(_2100.x ? vec3(0.0).x : _1453.x, _2100.y ? vec3(0.0).y : _1453.y, _2100.z ? vec3(0.0).z : _1453.z) + (_1461 * min((_2115 * _2115) / (max(_2108 * _2108, 0.100000001490116119384765625) * ((_1468 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _2007 = _2006;
            }
            _2006 = _2007;
            _2009++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2147;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2140 = texture(texture5, pass_TEXCOORD1).xyz;
        _2147 = surfaceGlow.xyz * (_2140 * ((_2140 * ((_2140 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2147 = surfaceGlow.xyz;
    }
    vec3 _2151 = (_2006 + _2147) * exposure;
    vec3 _2224;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2224 = _2151;
            break;
        }
        vec3 _2159 = pass_TEXCOORD0 - viewPos;
        float _2161 = max(length(_2159), 0.001000000047497451305389404296875);
        float _2163 = dot(_2159, sunDirection) / _2161;
        float _2166 = airAhead * airAhead;
        float _2172 = inversesqrt(max((1.0 + _2166) - ((2.0 * airAhead) * _2163), 9.9999997473787516355514526367188e-05));
        float _2201 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2204 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2205 = _2204 - _2201;
        float _2219;
        if (abs(_2205) > 0.001000000047497451305389404296875)
        {
            _2219 = (exp(-_2201) - exp(-_2204)) / _2205;
        }
        else
        {
            _2219 = exp(-_2201);
        }
        _2224 = mix(((airEven * (1.0 + (_2163 * _2163))) + (airForward * ((((1.0 - _2166) * _2172) * _2172) * _2172))) + airAround, _2151, exp((-airHides) * (_2161 * _2219)));
        break;
    } while(false);
    vec3 _2262;
    if (isUnbounded != 0)
    {
        _2262 = _2224;
    }
    else
    {
        vec3 _2261;
        do
        {
            float _2237 = max(_2224.x, max(_2224.y, _2224.z));
            if (_2237 < 0.7599999904632568359375)
            {
                _2261 = _2224;
                break;
            }
            float _2243 = 1.0 - (0.0576000027358531951904296875 / (_2237 + (-0.519999980926513671875)));
            _2261 = mix(mix(vec3(_2243), (_2224 * _2243) / vec3(_2237), vec3(1.0 / ((0.1500000059604644775390625 * (_2237 - _2243)) + 1.0))), mix(_2224, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2224, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2224)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2262 = _2261;
    }
    vec3 _2334;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2334 = _2262;
            break;
        }
        vec3 _2270 = pass_TEXCOORD0 - viewPos;
        float _2275 = sqrt(dot(_2270, _2270) * dot(sunDirection.xz, sunDirection.xz));
        float _2284;
        if (_2275 > 9.9999997473787516355514526367188e-05)
        {
            _2284 = clamp(dot(_2270.xz, sunDirection.xz) / _2275, 0.0, 1.0);
        }
        else
        {
            _2284 = 0.0;
        }
        float _2311 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2314 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2315 = _2314 - _2311;
        float _2329;
        if (abs(_2315) > 0.001000000047497451305389404296875)
        {
            _2329 = (exp(-_2311) - exp(-_2314)) / _2315;
        }
        else
        {
            _2329 = exp(-_2311);
        }
        _2334 = mix(mix(fogColor, fogSunColor, vec3(_2284)) + (fogGlow * pow(clamp(dot(normalize(_2270), sunDirection), 0.0, 1.0), 12.0)), _2262, vec3(exp(((-fogThickness) * length(_2270)) * _2329)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2334, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
