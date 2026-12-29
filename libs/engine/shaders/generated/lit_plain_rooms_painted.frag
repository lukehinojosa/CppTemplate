// Made from lit_plain_rooms_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 38c42d78a8059ca7
vec3 _271;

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
    float _1392 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _1320.y / _1374)), 1.0, _1377);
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
    vec3 _1867;
    do
    {
        vec3 _1814;
        bool _1815;
        int _1673 = 0;
        for (;;)
        {
            bool _1684;
            if (_1673 < 4)
            {
                _1684 = _1673 < roomCount;
            }
            else
            {
                _1684 = false;
            }
            if (_1684)
            {
                bool _1700;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1673].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1700 = all(lessThan(pass_TEXCOORD0, roomHigh[_1673].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1700 = false;
                }
                if (_1700)
                {
                    float _1707 = _1646.x;
                    float _1714;
                    if (_1707 < 0.0)
                    {
                        _1714 = min(_1707, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1714 = max(_1707, 9.9999997473787516355514526367188e-06);
                    }
                    float _1715 = _1646.y;
                    float _1722;
                    if (_1715 < 0.0)
                    {
                        _1722 = min(_1715, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1722 = max(_1715, 9.9999997473787516355514526367188e-06);
                    }
                    float _1723 = _1646.z;
                    float _1730;
                    if (_1723 < 0.0)
                    {
                        _1730 = min(_1723, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1730 = max(_1723, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1731 = vec3(_1714, _1722, _1730);
                    vec3 _1739 = max((roomLow[_1673].xyz - pass_TEXCOORD0) / _1731, (roomHigh[_1673].xyz - pass_TEXCOORD0) / _1731);
                    vec3 _1752 = normalize((pass_TEXCOORD0 + (_1731 * max(min(_1739.x, min(_1739.y, _1739.z)), 0.0))) - roomPlace[_1673].xyz);
                    float _1756 = exp2(-floor((clamp((_1521 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1762 = reflectionSize * _1756;
                    vec3 _1772 = _1752 / vec3((abs(_1752.x) + abs(_1752.y)) + abs(_1752.z));
                    vec2 _1790;
                    if (_1772.y >= 0.0)
                    {
                        _1790 = _1772.xz;
                    }
                    else
                    {
                        _1790 = (vec2(1.0) - abs(_1772.zx)) * vec2((_1772.x < 0.0) ? (-1.0) : 1.0, (_1772.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1814 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1756), float(_1673)) + ((((((_1790 * 0.5) + vec2(0.5)) * (_1762 - 2.0)) + vec2(1.0)) / vec2(_1762)) * _1756)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1608, clamp(_1521 * 2.0, 0.0, 1.0));
                    _1815 = true;
                    break;
                }
                _1673++;
                continue;
            }
            else
            {
                _1814 = _271;
                _1815 = false;
                break;
            }
        }
        if (_1815)
        {
            _1867 = _1814;
            break;
        }
        vec3 _1865;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1824 = _1646 * _1646;
                _1865 = (((ambientCube[int(_1646.x < 0.0)] * _1824.x) + (ambientCube[(_1646.y < 0.0) ? 3 : 2] * _1824.y)) + (ambientCube[(_1646.z < 0.0) ? 5 : 4] * _1824.z)).xyz;
                break;
            }
            float _1853 = _1646.y;
            _1865 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1853, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1537, 0.0199999995529651641845703125 + _1537, _1853)));
            break;
        } while(false);
        _1867 = _1865 * _1608;
        break;
    } while(false);
    vec3 _1870 = ((((_1609 * (1.0 + (surfaceMoreSky + (_1377 * paintLook.z)))) + (_1639 * (_1377 * paintLook.w))) * _1523) + (_1867 * ((_1531 * _1659.x) + vec3(_1659.y * clamp(50.0 * _1531.y, 0.0, 1.0))))) * _1392;
    vec3 _1880;
    if (surfaceGlow.w > 0.0)
    {
        _1880 = _1870 + (((_1639 * surfaceGlow.w) * _1523) * _1392);
    }
    else
    {
        _1880 = _1870;
    }
    vec3 _2222;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _2129;
        do
        {
            vec3 _1895 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1896 = dFdx(_1895);
            vec3 _1897 = dFdy(_1895);
            if (shadowsEnabled == 0)
            {
                _2129 = 0.0;
                break;
            }
            float _1903 = dot(_306, _1536);
            if (_1903 <= 0.0)
            {
                _2129 = 1.0;
                break;
            }
            float _1907 = _1895.z;
            if (_1907 > 1.0)
            {
                _2129 = 0.0;
                break;
            }
            float _1914 = 1.0 - (32.0 * shadowTexel);
            vec2 _1918 = _1895.xy - vec2(0.5);
            vec2 _1923 = abs((_1918 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1927 = max(_1923.x, _1923.y) * 2.0;
            bool _1934;
            if (_1927 >= _1914)
            {
                _1934 = shadowCount > 1;
            }
            else
            {
                _1934 = false;
            }
            int _1935 = int(_1934);
            bool _1936 = false;
            bool _1937 = true;
            float _1953;
            if (!_1934)
            {
                _1953 = _1927;
            }
            else
            {
                vec2 _1948 = abs((_1918 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1953 = max(_1948.x, _1948.y) * 2.0;
            }
            if (_1953 >= _1914)
            {
                _2129 = 0.0;
                break;
            }
            float _1961 = sqrt(1.0 - min(_1903 * _1903, 1.0)) / _1903;
            float _1962 = _1896.x;
            float _1963 = _1897.y;
            float _1965 = _1896.y;
            float _1966 = _1897.x;
            float _1969 = _1896.z;
            float _1971 = _1897.z;
            vec3 _2004 = vec3(_1896.xy * shadowAreas[_1935].x, _1969);
            vec3 _2009 = vec3(_1897.xy * shadowAreas[_1935].x, _1971);
            int _2012 = 0;
            int _2013 = 0;
            float _2019 = shadowTexel * 0.75;
            float _2020 = _1907 - ((shadowTexelDepth / shadowAreas[_1935].x) * (1.0 + (2.5 * min(max(_1961, min(((length(vec2((_1969 * _1963) - (_1965 * _1971), (_1962 * _1971) - (_1969 * _1966))) / max(abs((_1962 * _1963) - (_1965 * _1966)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_1961 * 1.5) + 1.0)), 5.0))));
            vec2 _2026 = abs(_2004.xy) + abs(_2009.xy);
            float _2030 = max(max(_2026.x, _2026.y), 1.0000000116860974230803549289703e-07);
            float _2033 = min(1.0, (10.0 * shadowTexel) / _2030);
            float _2034 = 0.560000002384185791015625 * _2033;
            vec3 _2035 = _2004 * _2034;
            float _2036 = 0.189999997615814208984375 * _2033;
            vec3 _2037 = _2004 * _2036;
            vec3 _2038 = _2009 * _2034;
            vec3 _2039 = _2009 * _2036;
            float _2041 = shadowTexel * (-0.75);
            vec3 _2043 = (_2037 + _2038) + vec3(_2041, _2041, 0.0);
            vec2 _2047 = vec2(float(_1935 - 2 * (_1935 / 2)), 0.0) + vec3(((_1918 * shadowAreas[_1935].x) + vec2(0.5)) + shadowAreas[_1935].yz, _2020).xy;
            vec3 _2060 = (_2035 - _2039) + vec3(_2019, _2041, 0.0);
            vec3 _2074 = (_2039 - _2035) + vec3(_2041, _2019, 0.0);
            vec3 _2088 = (vec3(_2019, _2019, 0.0) - _2037) - _2038;
            float _2101 = 2.5 * shadowTexel;
            float _2112 = clamp(((((((textureLod(shadowMap, vec3((_2047 + _2043.xy) * shadowSpace, _2020 + min(_2043.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2047 + _2060.xy) * shadowSpace, _2020 + min(_2060.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2047 + _2074.xy) * shadowSpace, _2020 + min(_2074.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2047 + _2088.xy) * shadowSpace, _2020 + min(_2088.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2101 / clamp(1.5 * _2030, shadowTexel * 0.3125, _2101), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _2113 = 2;
            int _2114 = 1;
            float _2128;
            if ((_1934 ? 2 : 1) < shadowCount)
            {
                _2128 = 1.0 - _2112;
            }
            else
            {
                _2128 = (1.0 - _2112) * clamp((_1914 - _1953) * 8.3333339691162109375, 0.0, 1.0);
            }
            _2129 = _2128;
            break;
        } while(false);
        float _2134 = max(min(0.20000000298023223876953125, _1536.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _2142 = dot(_1383, _1536);
        vec3 _2145 = normalize(_1536 + _1445);
        vec3 _2146 = cross(_1383, _2145);
        float _2148 = clamp(dot(_1536, _2145), 0.0, 1.0);
        float _2151 = clamp(dot(_1383, _2145), 0.0, 1.0) * _1538;
        float _2155 = _1538 / (dot(_2146, _2146) + (_2151 * _2151));
        float _2218;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2218 = 1.0;
                break;
            }
            vec2 _2195 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2197 = abs(_2195 - vec2(0.5));
            _2218 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2195, 0.0).x, clamp((0.5 - max(_2197.x, _2197.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2222 = _1880 + ((((sunColor * clamp(_2142, 0.0, 1.0)) * (_1523 + (_1531 * min((_2155 * _2155) / (max(_2148 * _2148, 0.100000001490116119384765625) * ((_1538 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1523) * (surfaceGlow.w * clamp(-_2142, 0.0, 1.0)))) * (((1.0 - _2129) * (smoothstep(0.0, _2134, dot(_306, _1536)) * smoothstep(0.0, _2134 * 0.5, dot(normalize(_316), _1536)))) * _2218));
    }
    else
    {
        _2222 = _1880;
    }
    vec3 _2224;
    _2224 = _2222;
    vec3 _2225;
    int _2227 = 0;
    for (;;)
    {
        bool _2237;
        if (_2227 < 32)
        {
            _2237 = _2227 < lightCount;
        }
        else
        {
            _2237 = false;
        }
        if (_2237)
        {
            vec3 _2242 = lightPlace[_2227].xyz - pass_TEXCOORD0;
            float _2243 = dot(_2242, _2242);
            float _2246 = lightPlace[_2227].w * lightPlace[_2227].w;
            if (_2243 < _2246)
            {
                int _2258 = int(lightColor[_2227].w) & 3;
                vec3 _2271;
                if (_2258 >= 2)
                {
                    _2271 = _2242 + (lightSide[_2227].xyz * clamp((-dot(_2242, lightSide[_2227].xyz)) / max(dot(lightSide[_2227].xyz, lightSide[_2227].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2271 = _2242;
                }
                float _2272 = dot(_2271, _2271);
                vec3 _2275 = _2271 * inversesqrt(max(_2272, 9.9999999747524270787835121154785e-07));
                float _2276 = _2243 / _2246;
                float _2279 = clamp(1.0 - (_2276 * _2276), 0.0, 1.0);
                float _2285 = (_2279 * _2279) / max(_2272, max(lightAim[_2227].w * lightAim[_2227].w, 0.00999999977648258209228515625));
                float _2309;
                if (_2258 == 1)
                {
                    float _2297 = clamp((dot(-_2275, lightAim[_2227].xyz) - lightSide[_2227].x) * lightSide[_2227].y, 0.0, 1.0);
                    _2309 = _2285 * (_2297 * _2297);
                }
                else
                {
                    float _2308;
                    if (_2258 == 2)
                    {
                        _2308 = _2285 * clamp(-dot(_2275, lightAim[_2227].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2308 = _2285;
                    }
                    _2309 = _2308;
                }
                bvec3 _2318 = bvec3((int(lightColor[_2227].w) & 64) != 0);
                vec3 _2323 = normalize(_2275 + _1445);
                vec3 _2324 = cross(_1383, _2323);
                float _2326 = clamp(dot(_2275, _2323), 0.0, 1.0);
                float _2329 = clamp(dot(_1383, _2323), 0.0, 1.0) * _1538;
                float _2333 = _1538 / (dot(_2324, _2324) + (_2329 * _2329));
                _2225 = _2224 + ((min(lightColor[_2227].xyz * _2309, vec3(1000.0)) * clamp(dot(_1383, _2275), 0.0, 1.0)) * (vec3(_2318.x ? vec3(0.0).x : _1523.x, _2318.y ? vec3(0.0).y : _1523.y, _2318.z ? vec3(0.0).z : _1523.z) + (_1531 * min((_2333 * _2333) / (max(_2326 * _2326, 0.100000001490116119384765625) * ((_1538 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _2225 = _2224;
            }
            _2224 = _2225;
            _2227++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2365;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2358 = texture(texture5, pass_TEXCOORD1).xyz;
        _2365 = surfaceGlow.xyz * (_2358 * ((_2358 * ((_2358 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2365 = surfaceGlow.xyz;
    }
    vec3 _2369 = (_2224 + _2365) * exposure;
    vec3 _2442;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2442 = _2369;
            break;
        }
        vec3 _2377 = pass_TEXCOORD0 - viewPos;
        float _2379 = max(length(_2377), 0.001000000047497451305389404296875);
        float _2381 = dot(_2377, sunDirection) / _2379;
        float _2384 = airAhead * airAhead;
        float _2390 = inversesqrt(max((1.0 + _2384) - ((2.0 * airAhead) * _2381), 9.9999997473787516355514526367188e-05));
        float _2419 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2422 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2423 = _2422 - _2419;
        float _2437;
        if (abs(_2423) > 0.001000000047497451305389404296875)
        {
            _2437 = (exp(-_2419) - exp(-_2422)) / _2423;
        }
        else
        {
            _2437 = exp(-_2419);
        }
        _2442 = mix(((airEven * (1.0 + (_2381 * _2381))) + (airForward * ((((1.0 - _2384) * _2390) * _2390) * _2390))) + airAround, _2369, exp((-airHides) * (_2379 * _2437)));
        break;
    } while(false);
    vec3 _2480;
    if (isUnbounded != 0)
    {
        _2480 = _2442;
    }
    else
    {
        vec3 _2479;
        do
        {
            float _2455 = max(_2442.x, max(_2442.y, _2442.z));
            if (_2455 < 0.7599999904632568359375)
            {
                _2479 = _2442;
                break;
            }
            float _2461 = 1.0 - (0.0576000027358531951904296875 / (_2455 + (-0.519999980926513671875)));
            _2479 = mix(mix(vec3(_2461), (_2442 * _2461) / vec3(_2455), vec3(1.0 / ((0.1500000059604644775390625 * (_2455 - _2461)) + 1.0))), mix(_2442, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2442, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2442)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2480 = _2479;
    }
    vec3 _2552;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2552 = _2480;
            break;
        }
        vec3 _2488 = pass_TEXCOORD0 - viewPos;
        float _2493 = sqrt(dot(_2488, _2488) * dot(sunDirection.xz, sunDirection.xz));
        float _2502;
        if (_2493 > 9.9999997473787516355514526367188e-05)
        {
            _2502 = clamp(dot(_2488.xz, sunDirection.xz) / _2493, 0.0, 1.0);
        }
        else
        {
            _2502 = 0.0;
        }
        float _2529 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2532 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2533 = _2532 - _2529;
        float _2547;
        if (abs(_2533) > 0.001000000047497451305389404296875)
        {
            _2547 = (exp(-_2529) - exp(-_2532)) / _2533;
        }
        else
        {
            _2547 = exp(-_2529);
        }
        _2552 = mix(mix(fogColor, fogSunColor, vec3(_2502)) + (fogGlow * pow(clamp(dot(normalize(_2488), sunDirection), 0.0, 1.0), 12.0)), _2480, vec3(exp(((-fogThickness) * length(_2488)) * _2547)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2552, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
