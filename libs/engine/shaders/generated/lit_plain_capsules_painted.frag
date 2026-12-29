// Made from lit_plain_capsules_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 3b523f6983958b47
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
    vec3 _306 = normalize(pass_TEXCOORD3);
    vec3 _307 = dFdx(pass_TEXCOORD0);
    vec3 _308 = dFdy(pass_TEXCOORD0);
    vec3 _309 = cross(_307, _308);
    vec3 _316;
    if (dot(_309, _306) < 0.0)
    {
        _316 = -_309;
    }
    else
    {
        _316 = _309;
    }
    vec2 _321 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _322 = _307.xz;
    vec2 _323 = _322 * paintLook.x;
    vec2 _324 = _308.xz;
    vec2 _325 = _324 * paintLook.x;
    float _326 = _306.x;
    float _328 = _306.z;
    bool _330 = abs(_326) > abs(_328);
    vec2 _336;
    if (_330)
    {
        _336 = pass_TEXCOORD0.zy;
    }
    else
    {
        _336 = pass_TEXCOORD0.xy;
    }
    vec2 _337 = _336 * paintLook.x;
    vec2 _343;
    if (_330)
    {
        _343 = _307.zy;
    }
    else
    {
        _343 = _307.xy;
    }
    vec2 _344 = _343 * paintLook.x;
    vec2 _350;
    if (_330)
    {
        _350 = _308.zy;
    }
    else
    {
        _350 = _308.xy;
    }
    vec2 _351 = _350 * paintLook.x;
    float _352 = _306.y;
    float _353 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _352);
    float _354 = 1.0 - _353;
    float _355 = _321.x;
    float _357 = _321.y;
    vec2 _364 = vec2((_355 * 0.800000011920928955078125) - (_357 * 0.60000002384185791015625), (_355 * 0.60000002384185791015625) + (_357 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _365 = _323.x;
    float _367 = _323.y;
    vec2 _374 = vec2((_365 * 0.800000011920928955078125) - (_367 * 0.60000002384185791015625), (_365 * 0.60000002384185791015625) + (_367 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _375 = _325.x;
    float _377 = _325.y;
    vec2 _384 = vec2((_375 * 0.800000011920928955078125) - (_377 * 0.60000002384185791015625), (_375 * 0.60000002384185791015625) + (_377 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _296[5];
    _296[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _296[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _296[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _296[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _296[0] = clamp((((1.0 - _296[1]) - _296[2]) - _296[3]) - _296[4], 0.0, 1.0);
    float _414;
    float _417;
    _414 = paintLayers[3].w;
    _417 = 0.0;
    vec4 _297[5];
    vec3 _298[5];
    vec3 _299[5];
    float _415;
    float _418;
    for (int _419 = 0; _419 < 5; _414 = _415, _417 = _418, _419++)
    {
        _297[_419] = vec4(0.0);
        _298[_419] = vec3(0.0);
        _299[_419] = vec3(1.0);
        if (_296[_419] > 0.0040000001899898052215576171875)
        {
            vec4 _471;
            if (_354 < 1.0)
            {
                vec4 _470;
                do
                {
                    if (_419 == 0)
                    {
                        _470 = textureGrad(texture0, _321, _323, _325);
                        break;
                    }
                    if (_419 == 1)
                    {
                        _470 = textureGrad(texture1, _321, _323, _325);
                        break;
                    }
                    if (_419 == 2)
                    {
                        _470 = textureGrad(texture2, _321, _323, _325);
                        break;
                    }
                    if (_419 == 3)
                    {
                        _470 = textureGrad(texture3, _321, _323, _325);
                        break;
                    }
                    _470 = textureGrad(texture4, _321, _323, _325);
                    break;
                } while(false);
                _471 = _470;
            }
            else
            {
                _471 = vec4(0.0);
            }
            vec4 _511;
            if (_354 > 0.0)
            {
                vec4 _510;
                do
                {
                    if (_419 == 0)
                    {
                        _510 = textureGrad(texture0, _337, _344, _351);
                        break;
                    }
                    if (_419 == 1)
                    {
                        _510 = textureGrad(texture1, _337, _344, _351);
                        break;
                    }
                    if (_419 == 2)
                    {
                        _510 = textureGrad(texture2, _337, _344, _351);
                        break;
                    }
                    if (_419 == 3)
                    {
                        _510 = textureGrad(texture3, _337, _344, _351);
                        break;
                    }
                    _510 = textureGrad(texture4, _337, _344, _351);
                    break;
                } while(false);
                _511 = _510;
            }
            else
            {
                _511 = vec4(0.0);
            }
            _297[_419] = mix(_471, _511, vec4(_354));
            vec4 _548;
            do
            {
                if (_419 == 0)
                {
                    _548 = textureGrad(texture0, _364, _374, _384);
                    break;
                }
                if (_419 == 1)
                {
                    _548 = textureGrad(texture1, _364, _374, _384);
                    break;
                }
                if (_419 == 2)
                {
                    _548 = textureGrad(texture2, _364, _374, _384);
                    break;
                }
                if (_419 == 3)
                {
                    _548 = textureGrad(texture3, _364, _374, _384);
                    break;
                }
                _548 = textureGrad(texture4, _364, _374, _384);
                break;
            } while(false);
            _297[_419].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _548.z));
            vec2 _559 = ((_471.xy * 2.0) - vec2(1.0)) * (_353 * 2.0);
            vec2 _564 = ((_511.xy * 2.0) - vec2(1.0)) * (_354 * 2.0);
            vec3 _577;
            if (_330)
            {
                _577 = vec3(0.0, _564.yx);
            }
            else
            {
                _577 = vec3(_564, 0.0);
            }
            _298[_419] = vec3(_559.x, 0.0, _559.y) + _577;
            float _1312;
            if (_419 == 3)
            {
                float _582 = length(_307);
                float _583 = length(_308);
                float _587 = max(min(_582, _583), max(_582, _583) * 0.300000011920928955078125);
                vec2 _591 = pass_TEXCOORD0.xz - paintSand[0].xy;
                vec3 _615;
                if (paintSand[1].x > 0.0)
                {
                    vec2 _599 = abs(_591 - paintSand[0].zw);
                    _615 = textureLod(texture5, _591 * paintSand[1].x, 0.0).xyz * (1.0 - smoothstep(0.85000002384185791015625, 1.0, max(_599.x, _599.y) / paintSand[1].y));
                }
                else
                {
                    _615 = vec3(0.0);
                }
                float _617 = smoothstep(0.0500000007450580596923828125, 0.60000002384185791015625, _615.x);
                float _619 = (1.0 - _617) * _353;
                vec2 _1024;
                float _1025;
                if (_619 > 0.0)
                {
                    vec3 _1016;
                    do
                    {
                        vec2 _628 = pass_TEXCOORD0.xz * 1.0499999523162841796875;
                        vec2 _629 = floor(_628);
                        ivec2 _630 = ivec2(_629);
                        vec2 _631 = _628 - _629;
                        vec2 _635 = (_631 * _631) * (vec2(3.0) - (_631 * 2.0));
                        uint _646 = ((uint(_630.x) * 73856093u) ^ (uint(_630.y) * 19349663u)) ^ 250478373u;
                        uint _649 = (_646 ^ (_646 >> 15u)) * 2246822519u;
                        uint _652 = (_649 ^ (_649 >> 13u)) * 3266489917u;
                        float _657 = float((_652 ^ (_652 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _658 = _630 + ivec2(1, 0);
                        uint _666 = ((uint(_658.x) * 73856093u) ^ (uint(_658.y) * 19349663u)) ^ 250478373u;
                        uint _669 = (_666 ^ (_666 >> 15u)) * 2246822519u;
                        uint _672 = (_669 ^ (_669 >> 13u)) * 3266489917u;
                        float _677 = float((_672 ^ (_672 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _678 = _630 + ivec2(0, 1);
                        uint _686 = ((uint(_678.x) * 73856093u) ^ (uint(_678.y) * 19349663u)) ^ 250478373u;
                        uint _689 = (_686 ^ (_686 >> 15u)) * 2246822519u;
                        uint _692 = (_689 ^ (_689 >> 13u)) * 3266489917u;
                        float _697 = float((_692 ^ (_692 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _700 = _630 + ivec2(1);
                        uint _708 = ((uint(_700.x) * 73856093u) ^ (uint(_700.y) * 19349663u)) ^ 250478373u;
                        uint _711 = (_708 ^ (_708 >> 15u)) * 2246822519u;
                        uint _714 = (_711 ^ (_711 >> 13u)) * 3266489917u;
                        float _720 = ((_657 - _677) - _697) + (float((_714 ^ (_714 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _721 = _677 - _657;
                        float _722 = _697 - _657;
                        float _729 = _635.x;
                        float _732 = _635.y;
                        float _739 = ((((_657 + (_721 * _729)) + (_722 * _732)) + ((_720 * _729) * _732)) * 2.0) - 1.0;
                        vec2 _743 = pass_TEXCOORD0.xz * 3.099999904632568359375;
                        vec2 _744 = floor(_743);
                        ivec2 _745 = ivec2(_744);
                        vec2 _746 = _743 - _744;
                        vec2 _750 = (_746 * _746) * (vec2(3.0) - (_746 * 2.0));
                        uint _761 = ((uint(_745.x) * 73856093u) ^ (uint(_745.y) * 19349663u)) ^ 417463955u;
                        uint _764 = (_761 ^ (_761 >> 15u)) * 2246822519u;
                        uint _767 = (_764 ^ (_764 >> 13u)) * 3266489917u;
                        float _772 = float((_767 ^ (_767 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _773 = _745 + ivec2(1, 0);
                        uint _781 = ((uint(_773.x) * 73856093u) ^ (uint(_773.y) * 19349663u)) ^ 417463955u;
                        uint _784 = (_781 ^ (_781 >> 15u)) * 2246822519u;
                        uint _787 = (_784 ^ (_784 >> 13u)) * 3266489917u;
                        float _792 = float((_787 ^ (_787 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _793 = _745 + ivec2(0, 1);
                        uint _801 = ((uint(_793.x) * 73856093u) ^ (uint(_793.y) * 19349663u)) ^ 417463955u;
                        uint _804 = (_801 ^ (_801 >> 15u)) * 2246822519u;
                        uint _807 = (_804 ^ (_804 >> 13u)) * 3266489917u;
                        float _812 = float((_807 ^ (_807 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _815 = _745 + ivec2(1);
                        uint _823 = ((uint(_815.x) * 73856093u) ^ (uint(_815.y) * 19349663u)) ^ 417463955u;
                        uint _826 = (_823 ^ (_823 >> 15u)) * 2246822519u;
                        uint _829 = (_826 ^ (_826 >> 13u)) * 3266489917u;
                        float _835 = ((_772 - _792) - _812) + (float((_829 ^ (_829 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _836 = _792 - _772;
                        float _837 = _812 - _772;
                        float _844 = _750.x;
                        float _847 = _750.y;
                        float _854 = ((((_772 + (_836 * _844)) + (_837 * _847)) + ((_835 * _844) * _847)) * 2.0) - 1.0;
                        vec2 _870 = ((paintSand[1].zw * vec2(10.5263156890869140625)) + (vec3((((_631 * 6.0) * (vec2(1.0) - _631)) * (vec2(_721, _722) + (_635.yx * _720))) * 2.0, _739).xy * 1.5750000476837158203125)) + (vec3((((_746 * 6.0) * (vec2(1.0) - _746)) * (vec2(_836, _837) + (_750.yx * _835))) * 2.0, _854).xy * 0.99199998378753662109375);
                        float _875 = abs(dot(_870, _322)) + abs(dot(_870, _324));
                        float _877 = 1.0 - smoothstep(0.25, 0.699999988079071044921875, _875);
                        if (_877 <= 0.0)
                        {
                            _1016 = vec3(0.0, 0.0, 0.4000000059604644775390625);
                            break;
                        }
                        vec2 _881 = pass_TEXCOORD0.xz * 0.800000011920928955078125;
                        vec2 _882 = floor(_881);
                        ivec2 _883 = ivec2(_882);
                        vec2 _884 = _881 - _882;
                        vec2 _888 = (_884 * _884) * (vec2(3.0) - (_884 * 2.0));
                        uint _896 = ((uint(_883.x) * 73856093u) ^ (uint(_883.y) * 19349663u)) ^ 584449537u;
                        uint _899 = (_896 ^ (_896 >> 15u)) * 2246822519u;
                        uint _902 = (_899 ^ (_899 >> 13u)) * 3266489917u;
                        float _907 = float((_902 ^ (_902 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _908 = _883 + ivec2(1, 0);
                        uint _916 = ((uint(_908.x) * 73856093u) ^ (uint(_908.y) * 19349663u)) ^ 584449537u;
                        uint _919 = (_916 ^ (_916 >> 15u)) * 2246822519u;
                        uint _922 = (_919 ^ (_919 >> 13u)) * 3266489917u;
                        float _927 = float((_922 ^ (_922 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _928 = _883 + ivec2(0, 1);
                        uint _936 = ((uint(_928.x) * 73856093u) ^ (uint(_928.y) * 19349663u)) ^ 584449537u;
                        uint _939 = (_936 ^ (_936 >> 15u)) * 2246822519u;
                        uint _942 = (_939 ^ (_939 >> 13u)) * 3266489917u;
                        float _947 = float((_942 ^ (_942 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _950 = _883 + ivec2(1);
                        uint _958 = ((uint(_950.x) * 73856093u) ^ (uint(_950.y) * 19349663u)) ^ 584449537u;
                        uint _961 = (_958 ^ (_958 >> 15u)) * 2246822519u;
                        uint _964 = (_961 ^ (_961 >> 13u)) * 3266489917u;
                        float _972 = _888.x;
                        float _976 = _888.y;
                        float _988 = 0.4000000059604644775390625 + (0.60000002384185791015625 * clamp(((((((_907 + ((_927 - _907) * _972)) + ((_947 - _907) * _976)) + (((((_907 - _927) - _947) + (float((_964 ^ (_964 >> 16u)) >> 8u) * 5.9604644775390625e-08)) * _972) * _976)) * 2.0) - 1.0) * 0.89999997615814208984375) + 0.550000011920928955078125, 0.0, 1.0));
                        float _989 = fract(((dot(pass_TEXCOORD0.xz, paintSand[1].zw) * 10.5263156890869140625) + (_739 * 1.5)) + (_854 * 0.319999992847442626953125));
                        float _991 = clamp(_989 * 1.470588207244873046875, 0.0, 1.0);
                        float _996 = max(0.0500000007450580596923828125, _875 * 0.5);
                        float _999 = smoothstep(0.680000007152557373046875 - _996, 0.680000007152557373046875 + _996, _989);
                        float _1001 = 1.0 - clamp((_989 - 0.680000007152557373046875) * 3.125, 0.0, 1.0);
                        vec2 _1010 = _870 * (((mix(_991 * 2.94117641448974609375, _1001 * (-6.25), _999) * 0.0089999996125698089599609375) * _988) * _877);
                        _1016 = vec3(_1010, mix(0.4000000059604644775390625, mix(_991 * _991, _1001 * _1001, _999), _988 * _877));
                        break;
                    } while(false);
                    vec3 _1017 = _1016 * _619;
                    _1024 = _1017.xy;
                    _1025 = 1.0 + ((_1017.z - (0.4000000059604644775390625 * _619)) * 0.119999997317790985107421875);
                }
                else
                {
                    _1024 = vec2(0.0);
                    _1025 = 1.0;
                }
                float _1029 = (_617 * mix(0.25, 1.0, _615.y)) * _352;
                float _1032 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _587 * 33.33333587646484375);
                vec3 _1153;
                if (_1032 > 0.0)
                {
                    vec2 _1037 = pass_TEXCOORD0.xz * vec2(33.33333587646484375);
                    vec2 _1038 = floor(_1037);
                    ivec2 _1039 = ivec2(_1038);
                    vec2 _1040 = _1037 - _1038;
                    vec2 _1044 = (_1040 * _1040) * (vec2(3.0) - (_1040 * 2.0));
                    uint _1055 = ((uint(_1039.x) * 73856093u) ^ (uint(_1039.y) * 19349663u)) ^ 918420701u;
                    uint _1058 = (_1055 ^ (_1055 >> 15u)) * 2246822519u;
                    uint _1061 = (_1058 ^ (_1058 >> 13u)) * 3266489917u;
                    float _1066 = float((_1061 ^ (_1061 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1067 = _1039 + ivec2(1, 0);
                    uint _1075 = ((uint(_1067.x) * 73856093u) ^ (uint(_1067.y) * 19349663u)) ^ 918420701u;
                    uint _1078 = (_1075 ^ (_1075 >> 15u)) * 2246822519u;
                    uint _1081 = (_1078 ^ (_1078 >> 13u)) * 3266489917u;
                    float _1086 = float((_1081 ^ (_1081 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1087 = _1039 + ivec2(0, 1);
                    uint _1095 = ((uint(_1087.x) * 73856093u) ^ (uint(_1087.y) * 19349663u)) ^ 918420701u;
                    uint _1098 = (_1095 ^ (_1095 >> 15u)) * 2246822519u;
                    uint _1101 = (_1098 ^ (_1098 >> 13u)) * 3266489917u;
                    float _1106 = float((_1101 ^ (_1101 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1109 = _1039 + ivec2(1);
                    uint _1117 = ((uint(_1109.x) * 73856093u) ^ (uint(_1109.y) * 19349663u)) ^ 918420701u;
                    uint _1120 = (_1117 ^ (_1117 >> 15u)) * 2246822519u;
                    uint _1123 = (_1120 ^ (_1120 >> 13u)) * 3266489917u;
                    float _1129 = ((_1066 - _1086) - _1106) + (float((_1123 ^ (_1123 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1130 = _1086 - _1066;
                    float _1131 = _1106 - _1066;
                    float _1138 = _1044.x;
                    float _1141 = _1044.y;
                    _1153 = vec3((((_1040 * 6.0) * (vec2(1.0) - _1040)) * (vec2(_1130, _1131) + (_1044.yx * _1129))) * 2.0, ((((_1066 + (_1130 * _1138)) + (_1131 * _1141)) + ((_1129 * _1138) * _1141)) * 2.0) - 1.0) * _1032;
                }
                else
                {
                    _1153 = vec3(0.0);
                }
                float _1160 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _587 * 249.9999847412109375);
                vec3 _1281;
                if (_1160 > 0.0)
                {
                    vec2 _1165 = pass_TEXCOORD0.xz * vec2(249.9999847412109375);
                    vec2 _1166 = floor(_1165);
                    ivec2 _1167 = ivec2(_1166);
                    vec2 _1168 = _1165 - _1166;
                    vec2 _1172 = (_1168 * _1168) * (vec2(3.0) - (_1168 * 2.0));
                    uint _1183 = ((uint(_1167.x) * 73856093u) ^ (uint(_1167.y) * 19349663u)) ^ 1419377447u;
                    uint _1186 = (_1183 ^ (_1183 >> 15u)) * 2246822519u;
                    uint _1189 = (_1186 ^ (_1186 >> 13u)) * 3266489917u;
                    float _1194 = float((_1189 ^ (_1189 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1195 = _1167 + ivec2(1, 0);
                    uint _1203 = ((uint(_1195.x) * 73856093u) ^ (uint(_1195.y) * 19349663u)) ^ 1419377447u;
                    uint _1206 = (_1203 ^ (_1203 >> 15u)) * 2246822519u;
                    uint _1209 = (_1206 ^ (_1206 >> 13u)) * 3266489917u;
                    float _1214 = float((_1209 ^ (_1209 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1215 = _1167 + ivec2(0, 1);
                    uint _1223 = ((uint(_1215.x) * 73856093u) ^ (uint(_1215.y) * 19349663u)) ^ 1419377447u;
                    uint _1226 = (_1223 ^ (_1223 >> 15u)) * 2246822519u;
                    uint _1229 = (_1226 ^ (_1226 >> 13u)) * 3266489917u;
                    float _1234 = float((_1229 ^ (_1229 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1237 = _1167 + ivec2(1);
                    uint _1245 = ((uint(_1237.x) * 73856093u) ^ (uint(_1237.y) * 19349663u)) ^ 1419377447u;
                    uint _1248 = (_1245 ^ (_1245 >> 15u)) * 2246822519u;
                    uint _1251 = (_1248 ^ (_1248 >> 13u)) * 3266489917u;
                    float _1257 = ((_1194 - _1214) - _1234) + (float((_1251 ^ (_1251 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1258 = _1214 - _1194;
                    float _1259 = _1234 - _1194;
                    float _1266 = _1172.x;
                    float _1269 = _1172.y;
                    _1281 = vec3((((_1168 * 6.0) * (vec2(1.0) - _1168)) * (vec2(_1258, _1259) + (_1172.yx * _1257))) * 2.0, ((((_1194 + (_1258 * _1266)) + (_1259 * _1269)) + ((_1257 * _1266) * _1269)) * 2.0) - 1.0) * _1160;
                }
                else
                {
                    _1281 = vec3(0.0);
                }
                vec2 _1284 = (_1024 + (_1153.xy * mix(0.02999999932944774627685546875, 0.119999997317790985107421875, _1029))) + (_1281.xy * 0.100000001490116119384765625);
                float _1295 = smoothstep(0.0500000007450580596923828125, 0.75, _615.y + ((_1153.z * 0.1500000059604644775390625) * _615.y));
                _299[_419] = (mix(vec3(1.0), vec3(0.4699999988079071044921875, 0.439999997615814208984375, 0.4199999868869781494140625), vec3(_1295)) * (_1025 + ((_1281.z * 0.0500000007450580596923828125) + (_1153.z * mix(0.014999999664723873138427734375, 0.0500000007450580596923828125, _1029))))) * mix(1.0, 0.87999999523162841796875, _615.z);
                _298[_419] += (vec3(_1284.x, 0.0, _1284.y) * (1.0 - (0.800000011920928955078125 * _615.z)));
                _1312 = mix(mix(paintLayers[3].w, 0.62000000476837158203125, _1295), 0.119999997317790985107421875, _615.z);
            }
            else
            {
                _1312 = _414;
            }
            _415 = _1312;
            _418 = max(_417, _297[_419].w + (_296[_419] * 1.60000002384185791015625));
        }
        else
        {
            _415 = _414;
            _418 = _417;
        }
    }
    vec2 _1320;
    vec3 _1323;
    vec3 _1325;
    float _1327;
    _1320 = vec2(0.0);
    _1323 = vec3(0.0);
    _1325 = vec3(0.0);
    _1327 = 0.0;
    vec2 _1321;
    vec3 _1324;
    vec3 _1326;
    float _1328;
    for (int _1329 = 0; _1329 < 5; _1320 = _1321, _1323 = _1324, _1325 = _1326, _1327 = _1328, _1329++)
    {
        float _1348;
        if (_296[_1329] > 0.0040000001899898052215576171875)
        {
            _1348 = max(((_297[_1329].w + (_296[_1329] * 1.60000002384185791015625)) - _417) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _1348 = 0.0;
        }
        _1324 = _1323 + ((paintLayers[_1329].xyz * _299[_1329]) * ((_297[_1329].z * 2.0) * _1348));
        _1326 = _1325 + (_298[_1329] * _1348);
        float _1369;
        if (_1329 == 3)
        {
            _1369 = _414;
        }
        else
        {
            _1369 = paintLayers[_1329].w;
        }
        _1321 = _1320 + (vec2(_1369, _297[_1329].w) * _1348);
        _1328 = _1327 + _1348;
    }
    float _1374 = max(_1327, 9.9999997473787516355514526367188e-05);
    float _1377 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _1378 = vec3(_1374);
    float _1380 = 1.0 - _1377;
    vec3 _1383 = normalize(_306 - ((_1325 / _1378) * _1380));
    float _1386 = mix(_1320.x / _1374, 1.0, _1377);
    float _1401;
    if (_296[0] > 0.0040000001899898052215576171875)
    {
        _1401 = 0.5 + _297[0].z;
    }
    else
    {
        _1401 = 1.0;
    }
    vec3 _1403;
    _1403 = vec3(0.0);
    for (int _1406 = 0; _1406 < 5; )
    {
        _1403 += (max((pow(max(paintLayers[_1406].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _296[_1406]);
        _1406++;
        continue;
    }
    vec3 _1431 = clamp((pass_TEXCOORD2.xyz - (_1403 * _1380)) / vec3(max(_1377, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _1439 = mix(_1323 / _1378, (_1431 * ((_1431 * ((_1431 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _1401, vec3(_1377));
    vec3 _1445 = normalize(viewPos - pass_TEXCOORD0);
    float _1458;
    if ((surfaceMaps & 1) != 0)
    {
        _1458 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _1458 = surfaceNumbers.x;
    }
    vec3 _1506;
    float _1507;
    if (surfaceWetness > 0.0)
    {
        vec3 _1464 = pass_TEXCOORD0 * 9.0;
        float _1465 = _1464.x;
        float _1466 = _1464.z;
        float _1474 = _1464.y;
        float _1499 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_1465 + (2.099999904632568359375 * sin(_1466 * 0.699999988079071044921875))) + sin((_1466 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_1465 * 0.800000011920928955078125) + _1474)))) + (0.5 * sin(((_1465 + _1466) * 2.900000095367431640625) + (_1474 * 2.0)))) * 0.01200000010430812835693359375)));
        _1506 = _1439 * mix(1.0, 0.5, _1499 * (1.0 - _1458));
        _1507 = mix(_1386, min(_1386, 0.180000007152557373046875), _1499);
    }
    else
    {
        _1506 = _1439;
        _1507 = _1386;
    }
    float _1508 = clamp(_1507, 0.07999999821186065673828125, 1.0);
    vec3 _1509 = dFdx(_1383);
    vec3 _1510 = dFdy(_1383);
    float _1515 = _1508 * _1508;
    float _1521 = sqrt(sqrt(clamp((_1515 * _1515) + min(0.25 * (dot(_1509, _1509) + dot(_1510, _1510)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1523 = _1506 * (1.0 - _1458);
    vec3 _1531 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1506, vec3(_1458)) * _1380;
    vec3 _1536 = normalize(sunDirection);
    float _1537 = _1521 * _1521;
    float _1538 = max(_1537, 0.02999999932944774627685546875);
    vec3 _1539 = _1383 * _1383;
    float _1545 = _1539.x;
    float _1552 = _1539.y;
    float _1560 = _1539.z;
    vec3 _1563 = (((ambientCube[int(_1383.x < 0.0)] * _1545) + (ambientCube[(_1383.y < 0.0) ? 3 : 2] * _1552)) + (ambientCube[(_1383.z < 0.0) ? 5 : 4] * _1560)).xyz;
    float _1608;
    vec3 _1609;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1572 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1577 = _306 * _306;
        vec3 _1602 = ((_1572 * _1572) * bakedRange) * clamp(_1563 / max((((ambientCube[int(_326 < 0.0)] * _1577.x) + (ambientCube[(_352 < 0.0) ? 3 : 2] * _1577.y)) + (ambientCube[(_328 < 0.0) ? 5 : 4] * _1577.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1608 = clamp(dot(_1602, vec3(0.333000004291534423828125)) / max(dot(_1563, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1609 = _1602;
    }
    else
    {
        _1608 = 1.0;
        _1609 = _1563;
    }
    vec3 _1618 = -_1383;
    vec3 _1639 = (((ambientCube[int(_1618.x < 0.0)] * _1545) + (ambientCube[(_1618.y < 0.0) ? 3 : 2] * _1552)) + (ambientCube[(_1618.z < 0.0) ? 5 : 4] * _1560)).xyz;
    vec3 _1646 = reflect(-_1445, _1383);
    vec4 _1648 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1521) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1649 = _1648.x;
    vec2 _1659 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1649 * _1649, exp2((-9.27999973297119140625) * max(dot(_1383, _1445), 0.001000000047497451305389404296875))) * _1649) + _1648.y)) + _1648.zw;
    float _1670;
    _1670 = 0.0;
    float _1671;
    int _1673 = 0;
    for (;;)
    {
        bool _1683;
        if (_1673 < 16)
        {
            _1683 = _1673 < capsuleCount;
        }
        else
        {
            _1683 = false;
        }
        if (_1683)
        {
            vec3 _1688 = capsuleBodies[_1673].xyz - pass_TEXCOORD0;
            if (dot(_1688, _1688) > (capsuleBodies[_1673].w * capsuleBodies[_1673].w))
            {
                _1671 = _1670;
                int _1674 = _1673 + 1;
                _1670 = _1671;
                _1673 = _1674;
                continue;
            }
            int _1698 = int(capsuleParts[_1673].x);
            int _1701 = int(capsuleParts[_1673].y);
            float _1703;
            _1703 = _1670;
            float _1704;
            int _1706 = _1698;
            for (;;)
            {
                bool _1715;
                if (_1706 < (_1698 + _1701))
                {
                    _1715 = _1706 < 96;
                }
                else
                {
                    _1715 = false;
                }
                if (_1715)
                {
                    vec3 _1725 = ((capsuleFrom[_1706].xyz + capsuleTo[_1706].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1725, _1725) < (capsuleTo[_1706].w * capsuleTo[_1706].w))
                    {
                        vec3 _1734 = capsuleFrom[_1706].xyz - pass_TEXCOORD0;
                        vec3 _1735 = capsuleTo[_1706].xyz - pass_TEXCOORD0;
                        vec3 _1736 = _1735 - _1734;
                        float _1738 = max(dot(_1736, _1736), 9.9999999392252902907785028219223e-09);
                        float _1741 = (-dot(_1734, _1736)) / _1738;
                        vec3 _1744 = _1734 + (_1736 * clamp(_1741, 0.0, 1.0));
                        float _1746 = max(length(_1744), capsuleFrom[_1706].w);
                        float _1751 = inversesqrt(_1738);
                        vec3 _1752 = _1736 * _1751;
                        float _1754 = max(length(_1734), capsuleFrom[_1706].w);
                        float _1756 = max(length(_1735), capsuleFrom[_1706].w);
                        float _1782 = capsuleTo[_1706].w - ((0.5 * _1738) * _1751);
                        _1704 = _1703 + ((clamp((((dot(_1383, _1734) / _1754) + (dot(_1383, _1735) / _1756)) + ((2.0 * dot(_1383, _1744)) / _1746)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1746) * _1746) / max(_1782 * _1782, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1706].w * capsuleFrom[_1706].w) / (_1746 * _1746)) + (((0.6366198062896728515625 * capsuleFrom[_1706].w) / max(length(_1734 + (_1736 * _1741)), capsuleFrom[_1706].w)) * abs((dot(_1735, _1752) / _1756) - (dot(_1734, _1752) / _1754)))));
                    }
                    else
                    {
                        _1704 = _1703;
                    }
                    _1703 = _1704;
                    _1706++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1671 = _1703;
            int _1674 = _1673 + 1;
            _1670 = _1671;
            _1673 = _1674;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1796 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _1320.y / _1374)), 1.0, _1377) * exp(-_1670);
    vec3 _1846;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1805 = _1646 * _1646;
            _1846 = (((ambientCube[int(_1646.x < 0.0)] * _1805.x) + (ambientCube[(_1646.y < 0.0) ? 3 : 2] * _1805.y)) + (ambientCube[(_1646.z < 0.0) ? 5 : 4] * _1805.z)).xyz;
            break;
        }
        float _1834 = _1646.y;
        _1846 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1834, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1537, 0.0199999995529651641845703125 + _1537, _1834)));
        break;
    } while(false);
    vec3 _1850 = ((((_1609 * (1.0 + (surfaceMoreSky + (_1377 * paintLook.z)))) + (_1639 * (_1377 * paintLook.w))) * _1523) + ((_1846 * _1608) * ((_1531 * _1659.x) + vec3(_1659.y * clamp(50.0 * _1531.y, 0.0, 1.0))))) * _1796;
    vec3 _1860;
    if (surfaceGlow.w > 0.0)
    {
        _1860 = _1850 + (((_1639 * surfaceGlow.w) * _1523) * _1796);
    }
    else
    {
        _1860 = _1850;
    }
    vec3 _2364;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1875;
        int _1879;
        float _2109;
        do
        {
            _1875 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1876 = dFdx(_1875);
            vec3 _1877 = dFdy(_1875);
            _1879 = shadowsEnabled;
            if (_1879 == 0)
            {
                _2109 = 0.0;
                break;
            }
            float _1883 = dot(_306, _1536);
            if (_1883 <= 0.0)
            {
                _2109 = 1.0;
                break;
            }
            if (_1875.z > 1.0)
            {
                _2109 = 0.0;
                break;
            }
            float _1894 = 1.0 - (32.0 * shadowTexel);
            vec2 _1898 = _1875.xy - vec2(0.5);
            vec2 _1903 = abs((_1898 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1907 = max(_1903.x, _1903.y) * 2.0;
            bool _1914;
            if (_1907 >= _1894)
            {
                _1914 = shadowCount > 1;
            }
            else
            {
                _1914 = false;
            }
            int _1915 = int(_1914);
            bool _1916 = false;
            bool _1917 = true;
            float _1933;
            if (!_1914)
            {
                _1933 = _1907;
            }
            else
            {
                vec2 _1928 = abs((_1898 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1933 = max(_1928.x, _1928.y) * 2.0;
            }
            if (_1933 >= _1894)
            {
                _2109 = 0.0;
                break;
            }
            float _1941 = sqrt(1.0 - min(_1883 * _1883, 1.0)) / _1883;
            float _1942 = _1876.x;
            float _1943 = _1877.y;
            float _1945 = _1876.y;
            float _1946 = _1877.x;
            float _1949 = _1876.z;
            float _1951 = _1877.z;
            vec3 _1984 = vec3(_1876.xy * shadowAreas[_1915].x, _1949);
            vec3 _1989 = vec3(_1877.xy * shadowAreas[_1915].x, _1951);
            int _1992 = 0;
            int _1993 = 0;
            float _1999 = shadowTexel * 0.75;
            float _2000 = _1875.z - ((shadowTexelDepth / shadowAreas[_1915].x) * (1.0 + (2.5 * min(max(_1941, min(((length(vec2((_1949 * _1943) - (_1945 * _1951), (_1942 * _1951) - (_1949 * _1946))) / max(abs((_1942 * _1943) - (_1945 * _1946)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_1941 * 1.5) + 1.0)), 5.0))));
            vec2 _2006 = abs(_1984.xy) + abs(_1989.xy);
            float _2010 = max(max(_2006.x, _2006.y), 1.0000000116860974230803549289703e-07);
            float _2013 = min(1.0, (10.0 * shadowTexel) / _2010);
            float _2014 = 0.560000002384185791015625 * _2013;
            vec3 _2015 = _1984 * _2014;
            float _2016 = 0.189999997615814208984375 * _2013;
            vec3 _2017 = _1984 * _2016;
            vec3 _2018 = _1989 * _2014;
            vec3 _2019 = _1989 * _2016;
            float _2021 = shadowTexel * (-0.75);
            vec3 _2023 = (_2017 + _2018) + vec3(_2021, _2021, 0.0);
            vec2 _2027 = vec2(float(_1915 - 2 * (_1915 / 2)), 0.0) + vec3(((_1898 * shadowAreas[_1915].x) + vec2(0.5)) + shadowAreas[_1915].yz, _2000).xy;
            vec3 _2040 = (_2015 - _2019) + vec3(_1999, _2021, 0.0);
            vec3 _2054 = (_2019 - _2015) + vec3(_2021, _1999, 0.0);
            vec3 _2068 = (vec3(_1999, _1999, 0.0) - _2017) - _2018;
            float _2081 = 2.5 * shadowTexel;
            float _2092 = clamp(((((((textureLod(shadowMap, vec3((_2027 + _2023.xy) * shadowSpace, _2000 + min(_2023.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2027 + _2040.xy) * shadowSpace, _2000 + min(_2040.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2027 + _2054.xy) * shadowSpace, _2000 + min(_2054.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2027 + _2068.xy) * shadowSpace, _2000 + min(_2068.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2081 / clamp(1.5 * _2010, shadowTexel * 0.3125, _2081), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _2093 = 2;
            int _2094 = 1;
            float _2108;
            if ((_1914 ? 2 : 1) < shadowCount)
            {
                _2108 = 1.0 - _2092;
            }
            else
            {
                _2108 = (1.0 - _2092) * clamp((_1894 - _1933) * 8.3333339691162109375, 0.0, 1.0);
            }
            _2109 = _2108;
            break;
        } while(false);
        float _2114 = max(min(0.20000000298023223876953125, _1536.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _2121 = (1.0 - _2109) * (smoothstep(0.0, _2114, dot(_306, _1536)) * smoothstep(0.0, _2114 * 0.5, dot(normalize(_316), _1536)));
        bool _2128;
        if (_1879 != 0)
        {
            _2128 = shadowCount == 0;
        }
        else
        {
            _2128 = true;
        }
        bool _2134;
        if (!_2128)
        {
            _2134 = _1875.z > 1.0;
        }
        else
        {
            _2134 = true;
        }
        bool _2159;
        if (!_2134)
        {
            int _2140 = shadowCount - 1;
            vec2 _2149 = abs(((_1875.xy - vec2(0.5)) * shadowAreas[_2140].x) + shadowAreas[_2140].yz);
            _2159 = (max(_2149.x, _2149.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _2159 = true;
        }
        float _2283;
        if (_2159)
        {
            float _2165 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2167;
            _2167 = 1.0;
            float _2168;
            int _2170 = 0;
            for (;;)
            {
                bool _2180;
                if (_2170 < 16)
                {
                    _2180 = _2170 < capsuleCount;
                }
                else
                {
                    _2180 = false;
                }
                if (_2180)
                {
                    vec3 _2185 = capsuleBodies[_2170].xyz - pass_TEXCOORD0;
                    vec3 _2189 = _2185 - (_1536 * clamp(dot(_2185, _1536), 0.0, 10000.0));
                    if (dot(_2189, _2189) > (capsuleParts[_2170].z * capsuleParts[_2170].z))
                    {
                        _2168 = _2167;
                        int _2171 = _2170 + 1;
                        _2167 = _2168;
                        _2170 = _2171;
                        continue;
                    }
                    int _2199 = int(capsuleParts[_2170].x);
                    int _2202 = int(capsuleParts[_2170].y);
                    float _2204;
                    _2204 = _2167;
                    float _2205;
                    int _2207 = _2199;
                    for (;;)
                    {
                        bool _2216;
                        if (_2207 < (_2199 + _2202))
                        {
                            _2216 = _2207 < 96;
                        }
                        else
                        {
                            _2216 = false;
                        }
                        if (_2216)
                        {
                            float _2281;
                            do
                            {
                                vec3 _2224 = capsuleFrom[_2207].xyz - pass_TEXCOORD0;
                                vec3 _2228 = capsuleTo[_2207].xyz - capsuleFrom[_2207].xyz;
                                float _2230 = max(dot(_2228, _2228), 9.9999999392252902907785028219223e-09);
                                float _2231 = dot(_1536, _2228);
                                float _2233 = dot(_2228, _2224);
                                float _2235 = _2230 - (_2231 * _2231);
                                vec3 _2240 = _2224 + (_2228 * clamp((-_2233) / _2230, 0.0, 1.0));
                                if (dot(_2240, _2240) < ((2.25 * capsuleFrom[_2207].w) * capsuleFrom[_2207].w))
                                {
                                    _2281 = 1.0;
                                    break;
                                }
                                float _2256;
                                if (_2235 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2256 = clamp(((dot(_1536, _2224) * _2230) - (_2231 * _2233)) / _2235, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2256 = 0.0;
                                }
                                vec3 _2262 = _2224 + (_2228 * clamp(((_2231 * _2256) - _2233) / _2230, 0.0, 1.0));
                                float _2264 = clamp(dot(_1536, _2262), 0.0, 10000.0);
                                float _2265 = max(_2264, capsuleFrom[_2207].w);
                                float _2269 = length(_2262 - (_1536 * _2264)) / _2265;
                                float _2270 = capsuleFrom[_2207].w / _2265;
                                _2281 = 1.0 - clamp((min(_2269 + _2270, _2165) - max(_2269 - _2270, -_2165)) / (2.0 * _2165), 0.0, 1.0);
                                break;
                            } while(false);
                            _2205 = _2204 * _2281;
                            _2204 = _2205;
                            _2207++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2168 = _2204;
                    int _2171 = _2170 + 1;
                    _2167 = _2168;
                    _2170 = _2171;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2283 = _2121 * _2167;
        }
        else
        {
            _2283 = _2121;
        }
        float _2284 = dot(_1383, _1536);
        vec3 _2287 = normalize(_1536 + _1445);
        vec3 _2288 = cross(_1383, _2287);
        float _2290 = clamp(dot(_1536, _2287), 0.0, 1.0);
        float _2293 = clamp(dot(_1383, _2287), 0.0, 1.0) * _1538;
        float _2297 = _1538 / (dot(_2288, _2288) + (_2293 * _2293));
        float _2360;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2360 = 1.0;
                break;
            }
            vec2 _2337 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2339 = abs(_2337 - vec2(0.5));
            _2360 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2337, 0.0).x, clamp((0.5 - max(_2339.x, _2339.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2364 = _1860 + ((((sunColor * clamp(_2284, 0.0, 1.0)) * (_1523 + (_1531 * min((_2297 * _2297) / (max(_2290 * _2290, 0.100000001490116119384765625) * ((_1538 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1523) * (surfaceGlow.w * clamp(-_2284, 0.0, 1.0)))) * (_2283 * _2360));
    }
    else
    {
        _2364 = _1860;
    }
    vec3 _2366;
    _2366 = _2364;
    vec3 _2367;
    int _2369 = 0;
    for (;;)
    {
        bool _2379;
        if (_2369 < 32)
        {
            _2379 = _2369 < lightCount;
        }
        else
        {
            _2379 = false;
        }
        if (_2379)
        {
            vec3 _2384 = lightPlace[_2369].xyz - pass_TEXCOORD0;
            float _2385 = dot(_2384, _2384);
            float _2388 = lightPlace[_2369].w * lightPlace[_2369].w;
            if (_2385 < _2388)
            {
                int _2400 = int(lightColor[_2369].w) & 3;
                vec3 _2413;
                if (_2400 >= 2)
                {
                    _2413 = _2384 + (lightSide[_2369].xyz * clamp((-dot(_2384, lightSide[_2369].xyz)) / max(dot(lightSide[_2369].xyz, lightSide[_2369].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2413 = _2384;
                }
                float _2414 = dot(_2413, _2413);
                vec3 _2417 = _2413 * inversesqrt(max(_2414, 9.9999999747524270787835121154785e-07));
                float _2418 = _2385 / _2388;
                float _2421 = clamp(1.0 - (_2418 * _2418), 0.0, 1.0);
                float _2427 = (_2421 * _2421) / max(_2414, max(lightAim[_2369].w * lightAim[_2369].w, 0.00999999977648258209228515625));
                float _2451;
                if (_2400 == 1)
                {
                    float _2439 = clamp((dot(-_2417, lightAim[_2369].xyz) - lightSide[_2369].x) * lightSide[_2369].y, 0.0, 1.0);
                    _2451 = _2427 * (_2439 * _2439);
                }
                else
                {
                    float _2450;
                    if (_2400 == 2)
                    {
                        _2450 = _2427 * clamp(-dot(_2417, lightAim[_2369].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2450 = _2427;
                    }
                    _2451 = _2450;
                }
                bvec3 _2460 = bvec3((int(lightColor[_2369].w) & 64) != 0);
                vec3 _2465 = normalize(_2417 + _1445);
                vec3 _2466 = cross(_1383, _2465);
                float _2468 = clamp(dot(_2417, _2465), 0.0, 1.0);
                float _2471 = clamp(dot(_1383, _2465), 0.0, 1.0) * _1538;
                float _2475 = _1538 / (dot(_2466, _2466) + (_2471 * _2471));
                vec3 _2487 = (min(lightColor[_2369].xyz * _2451, vec3(1000.0)) * clamp(dot(_1383, _2417), 0.0, 1.0)) * (vec3(_2460.x ? vec3(0.0).x : _1523.x, _2460.y ? vec3(0.0).y : _1523.y, _2460.z ? vec3(0.0).z : _1523.z) + (_1531 * min((_2475 * _2475) / (max(_2468 * _2468, 0.100000001490116119384765625) * ((_1538 * 4.0) + 2.0)), 64.0)));
                bool _2493;
                if (lightColor[_2369].w >= 128.0)
                {
                    _2493 = any(greaterThan(_2487, vec3(0.0)));
                }
                else
                {
                    _2493 = false;
                }
                vec3 _2622;
                if (_2493)
                {
                    float _2497 = max(length(_2384), 0.001000000047497451305389404296875);
                    vec3 _2499 = _2384 / vec3(_2497);
                    float _2504 = max(max(lightAim[_2369].w, 0.0199999995529651641845703125) / _2497, 0.00200000009499490261077880859375);
                    float _2506;
                    _2506 = 1.0;
                    float _2507;
                    int _2509 = 0;
                    for (;;)
                    {
                        bool _2519;
                        if (_2509 < 16)
                        {
                            _2519 = _2509 < capsuleCount;
                        }
                        else
                        {
                            _2519 = false;
                        }
                        if (_2519)
                        {
                            vec3 _2524 = capsuleBodies[_2509].xyz - pass_TEXCOORD0;
                            vec3 _2528 = _2524 - (_2499 * clamp(dot(_2524, _2499), 0.0, _2497));
                            if (dot(_2528, _2528) > (capsuleParts[_2509].z * capsuleParts[_2509].z))
                            {
                                _2507 = _2506;
                                int _2510 = _2509 + 1;
                                _2506 = _2507;
                                _2509 = _2510;
                                continue;
                            }
                            int _2538 = int(capsuleParts[_2509].x);
                            int _2541 = int(capsuleParts[_2509].y);
                            float _2543;
                            _2543 = _2506;
                            float _2544;
                            int _2546 = _2538;
                            for (;;)
                            {
                                bool _2555;
                                if (_2546 < (_2538 + _2541))
                                {
                                    _2555 = _2546 < 96;
                                }
                                else
                                {
                                    _2555 = false;
                                }
                                if (_2555)
                                {
                                    float _2620;
                                    do
                                    {
                                        vec3 _2563 = capsuleFrom[_2546].xyz - pass_TEXCOORD0;
                                        vec3 _2567 = capsuleTo[_2546].xyz - capsuleFrom[_2546].xyz;
                                        float _2569 = max(dot(_2567, _2567), 9.9999999392252902907785028219223e-09);
                                        float _2570 = dot(_2499, _2567);
                                        float _2572 = dot(_2567, _2563);
                                        float _2574 = _2569 - (_2570 * _2570);
                                        vec3 _2579 = _2563 + (_2567 * clamp((-_2572) / _2569, 0.0, 1.0));
                                        if (dot(_2579, _2579) < ((2.25 * capsuleFrom[_2546].w) * capsuleFrom[_2546].w))
                                        {
                                            _2620 = 1.0;
                                            break;
                                        }
                                        float _2595;
                                        if (_2574 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2595 = clamp(((dot(_2499, _2563) * _2569) - (_2570 * _2572)) / _2574, 0.0, _2497);
                                        }
                                        else
                                        {
                                            _2595 = 0.0;
                                        }
                                        vec3 _2601 = _2563 + (_2567 * clamp(((_2570 * _2595) - _2572) / _2569, 0.0, 1.0));
                                        float _2603 = clamp(dot(_2499, _2601), 0.0, _2497);
                                        float _2604 = max(_2603, capsuleFrom[_2546].w);
                                        float _2608 = length(_2601 - (_2499 * _2603)) / _2604;
                                        float _2609 = capsuleFrom[_2546].w / _2604;
                                        _2620 = 1.0 - clamp((min(_2608 + _2609, _2504) - max(_2608 - _2609, -_2504)) / (2.0 * _2504), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2544 = _2543 * _2620;
                                    _2543 = _2544;
                                    _2546++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _2507 = _2543;
                            int _2510 = _2509 + 1;
                            _2506 = _2507;
                            _2509 = _2510;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2622 = _2487 * _2506;
                }
                else
                {
                    _2622 = _2487;
                }
                _2367 = _2366 + _2622;
            }
            else
            {
                _2367 = _2366;
            }
            _2366 = _2367;
            _2369++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2642;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2635 = texture(texture5, pass_TEXCOORD1).xyz;
        _2642 = surfaceGlow.xyz * (_2635 * ((_2635 * ((_2635 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2642 = surfaceGlow.xyz;
    }
    vec3 _2646 = (_2366 + _2642) * exposure;
    vec3 _2719;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2719 = _2646;
            break;
        }
        vec3 _2654 = pass_TEXCOORD0 - viewPos;
        float _2656 = max(length(_2654), 0.001000000047497451305389404296875);
        float _2658 = dot(_2654, sunDirection) / _2656;
        float _2661 = airAhead * airAhead;
        float _2667 = inversesqrt(max((1.0 + _2661) - ((2.0 * airAhead) * _2658), 9.9999997473787516355514526367188e-05));
        float _2696 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2699 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2700 = _2699 - _2696;
        float _2714;
        if (abs(_2700) > 0.001000000047497451305389404296875)
        {
            _2714 = (exp(-_2696) - exp(-_2699)) / _2700;
        }
        else
        {
            _2714 = exp(-_2696);
        }
        _2719 = mix(((airEven * (1.0 + (_2658 * _2658))) + (airForward * ((((1.0 - _2661) * _2667) * _2667) * _2667))) + airAround, _2646, exp((-airHides) * (_2656 * _2714)));
        break;
    } while(false);
    vec3 _2757;
    if (isUnbounded != 0)
    {
        _2757 = _2719;
    }
    else
    {
        vec3 _2756;
        do
        {
            float _2732 = max(_2719.x, max(_2719.y, _2719.z));
            if (_2732 < 0.7599999904632568359375)
            {
                _2756 = _2719;
                break;
            }
            float _2738 = 1.0 - (0.0576000027358531951904296875 / (_2732 + (-0.519999980926513671875)));
            _2756 = mix(mix(vec3(_2738), (_2719 * _2738) / vec3(_2732), vec3(1.0 / ((0.1500000059604644775390625 * (_2732 - _2738)) + 1.0))), mix(_2719, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2719, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2719)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2757 = _2756;
    }
    vec3 _2829;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2829 = _2757;
            break;
        }
        vec3 _2765 = pass_TEXCOORD0 - viewPos;
        float _2770 = sqrt(dot(_2765, _2765) * dot(sunDirection.xz, sunDirection.xz));
        float _2779;
        if (_2770 > 9.9999997473787516355514526367188e-05)
        {
            _2779 = clamp(dot(_2765.xz, sunDirection.xz) / _2770, 0.0, 1.0);
        }
        else
        {
            _2779 = 0.0;
        }
        float _2806 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2809 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2810 = _2809 - _2806;
        float _2824;
        if (abs(_2810) > 0.001000000047497451305389404296875)
        {
            _2824 = (exp(-_2806) - exp(-_2809)) / _2810;
        }
        else
        {
            _2824 = exp(-_2806);
        }
        _2829 = mix(mix(fogColor, fogSunColor, vec3(_2779)) + (fogGlow * pow(clamp(dot(normalize(_2765), sunDirection), 0.0, 1.0), 12.0)), _2757, vec3(exp(((-fogThickness) * length(_2765)) * _2824)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2829, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
