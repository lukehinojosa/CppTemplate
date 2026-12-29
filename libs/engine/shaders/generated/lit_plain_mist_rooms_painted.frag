// Made from lit_plain_mist_rooms_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 8fe9cec326930a0d
vec3 _269;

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
    float _1459 = clamp(mix(_1320.x / _1374, 1.0, _1377), 0.07999999821186065673828125, 1.0);
    vec3 _1460 = dFdx(_1383);
    vec3 _1461 = dFdy(_1383);
    float _1466 = _1459 * _1459;
    float _1472 = sqrt(sqrt(clamp((_1466 * _1466) + min(0.25 * (dot(_1460, _1460) + dot(_1461, _1461)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1474 = _1439 * (1.0 - _1458);
    vec3 _1482 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1439, vec3(_1458)) * _1380;
    vec3 _1487 = normalize(sunDirection);
    float _1488 = _1472 * _1472;
    float _1489 = max(_1488, 0.02999999932944774627685546875);
    vec3 _1490 = _1383 * _1383;
    float _1496 = _1490.x;
    float _1503 = _1490.y;
    float _1511 = _1490.z;
    vec3 _1514 = (((ambientCube[int(_1383.x < 0.0)] * _1496) + (ambientCube[(_1383.y < 0.0) ? 3 : 2] * _1503)) + (ambientCube[(_1383.z < 0.0) ? 5 : 4] * _1511)).xyz;
    float _1559;
    vec3 _1560;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1523 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1528 = _306 * _306;
        vec3 _1553 = ((_1523 * _1523) * bakedRange) * clamp(_1514 / max((((ambientCube[int(_326 < 0.0)] * _1528.x) + (ambientCube[(_352 < 0.0) ? 3 : 2] * _1528.y)) + (ambientCube[(_328 < 0.0) ? 5 : 4] * _1528.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1559 = clamp(dot(_1553, vec3(0.333000004291534423828125)) / max(dot(_1514, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1560 = _1553;
    }
    else
    {
        _1559 = 1.0;
        _1560 = _1514;
    }
    vec3 _1569 = -_1383;
    vec3 _1590 = (((ambientCube[int(_1569.x < 0.0)] * _1496) + (ambientCube[(_1569.y < 0.0) ? 3 : 2] * _1503)) + (ambientCube[(_1569.z < 0.0) ? 5 : 4] * _1511)).xyz;
    vec3 _1597 = reflect(-_1445, _1383);
    vec4 _1599 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1472) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1600 = _1599.x;
    vec2 _1610 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1600 * _1600, exp2((-9.27999973297119140625) * max(dot(_1383, _1445), 0.001000000047497451305389404296875))) * _1600) + _1599.y)) + _1599.zw;
    vec3 _1818;
    do
    {
        vec3 _1765;
        bool _1766;
        int _1624 = 0;
        for (;;)
        {
            bool _1635;
            if (_1624 < 4)
            {
                _1635 = _1624 < roomCount;
            }
            else
            {
                _1635 = false;
            }
            if (_1635)
            {
                bool _1651;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1624].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1651 = all(lessThan(pass_TEXCOORD0, roomHigh[_1624].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1651 = false;
                }
                if (_1651)
                {
                    float _1658 = _1597.x;
                    float _1665;
                    if (_1658 < 0.0)
                    {
                        _1665 = min(_1658, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1665 = max(_1658, 9.9999997473787516355514526367188e-06);
                    }
                    float _1666 = _1597.y;
                    float _1673;
                    if (_1666 < 0.0)
                    {
                        _1673 = min(_1666, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1673 = max(_1666, 9.9999997473787516355514526367188e-06);
                    }
                    float _1674 = _1597.z;
                    float _1681;
                    if (_1674 < 0.0)
                    {
                        _1681 = min(_1674, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1681 = max(_1674, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1682 = vec3(_1665, _1673, _1681);
                    vec3 _1690 = max((roomLow[_1624].xyz - pass_TEXCOORD0) / _1682, (roomHigh[_1624].xyz - pass_TEXCOORD0) / _1682);
                    vec3 _1703 = normalize((pass_TEXCOORD0 + (_1682 * max(min(_1690.x, min(_1690.y, _1690.z)), 0.0))) - roomPlace[_1624].xyz);
                    float _1707 = exp2(-floor((clamp((_1472 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1713 = reflectionSize * _1707;
                    vec3 _1723 = _1703 / vec3((abs(_1703.x) + abs(_1703.y)) + abs(_1703.z));
                    vec2 _1741;
                    if (_1723.y >= 0.0)
                    {
                        _1741 = _1723.xz;
                    }
                    else
                    {
                        _1741 = (vec2(1.0) - abs(_1723.zx)) * vec2((_1723.x < 0.0) ? (-1.0) : 1.0, (_1723.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1765 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1707), float(_1624)) + ((((((_1741 * 0.5) + vec2(0.5)) * (_1713 - 2.0)) + vec2(1.0)) / vec2(_1713)) * _1707)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1559, clamp(_1472 * 2.0, 0.0, 1.0));
                    _1766 = true;
                    break;
                }
                _1624++;
                continue;
            }
            else
            {
                _1765 = _269;
                _1766 = false;
                break;
            }
        }
        if (_1766)
        {
            _1818 = _1765;
            break;
        }
        vec3 _1816;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1775 = _1597 * _1597;
                _1816 = (((ambientCube[int(_1597.x < 0.0)] * _1775.x) + (ambientCube[(_1597.y < 0.0) ? 3 : 2] * _1775.y)) + (ambientCube[(_1597.z < 0.0) ? 5 : 4] * _1775.z)).xyz;
                break;
            }
            float _1804 = _1597.y;
            _1816 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1804, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1488, 0.0199999995529651641845703125 + _1488, _1804)));
            break;
        } while(false);
        _1818 = _1816 * _1559;
        break;
    } while(false);
    vec3 _1821 = ((((_1560 * (1.0 + (surfaceMoreSky + (_1377 * paintLook.z)))) + (_1590 * (_1377 * paintLook.w))) * _1474) + (_1818 * ((_1482 * _1610.x) + vec3(_1610.y * clamp(50.0 * _1482.y, 0.0, 1.0))))) * _1392;
    vec3 _1831;
    if (surfaceGlow.w > 0.0)
    {
        _1831 = _1821 + (((_1590 * surfaceGlow.w) * _1474) * _1392);
    }
    else
    {
        _1831 = _1821;
    }
    vec3 _2173;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _2080;
        do
        {
            vec3 _1846 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1847 = dFdx(_1846);
            vec3 _1848 = dFdy(_1846);
            if (shadowsEnabled == 0)
            {
                _2080 = 0.0;
                break;
            }
            float _1854 = dot(_306, _1487);
            if (_1854 <= 0.0)
            {
                _2080 = 1.0;
                break;
            }
            float _1858 = _1846.z;
            if (_1858 > 1.0)
            {
                _2080 = 0.0;
                break;
            }
            float _1865 = 1.0 - (32.0 * shadowTexel);
            vec2 _1869 = _1846.xy - vec2(0.5);
            vec2 _1874 = abs((_1869 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1878 = max(_1874.x, _1874.y) * 2.0;
            bool _1885;
            if (_1878 >= _1865)
            {
                _1885 = shadowCount > 1;
            }
            else
            {
                _1885 = false;
            }
            int _1886 = int(_1885);
            bool _1887 = false;
            bool _1888 = true;
            float _1904;
            if (!_1885)
            {
                _1904 = _1878;
            }
            else
            {
                vec2 _1899 = abs((_1869 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1904 = max(_1899.x, _1899.y) * 2.0;
            }
            if (_1904 >= _1865)
            {
                _2080 = 0.0;
                break;
            }
            float _1912 = sqrt(1.0 - min(_1854 * _1854, 1.0)) / _1854;
            float _1913 = _1847.x;
            float _1914 = _1848.y;
            float _1916 = _1847.y;
            float _1917 = _1848.x;
            float _1920 = _1847.z;
            float _1922 = _1848.z;
            vec3 _1955 = vec3(_1847.xy * shadowAreas[_1886].x, _1920);
            vec3 _1960 = vec3(_1848.xy * shadowAreas[_1886].x, _1922);
            int _1963 = 0;
            int _1964 = 0;
            float _1970 = shadowTexel * 0.75;
            float _1971 = _1858 - ((shadowTexelDepth / shadowAreas[_1886].x) * (1.0 + (2.5 * min(max(_1912, min(((length(vec2((_1920 * _1914) - (_1916 * _1922), (_1913 * _1922) - (_1920 * _1917))) / max(abs((_1913 * _1914) - (_1916 * _1917)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_1912 * 1.5) + 1.0)), 5.0))));
            vec2 _1977 = abs(_1955.xy) + abs(_1960.xy);
            float _1981 = max(max(_1977.x, _1977.y), 1.0000000116860974230803549289703e-07);
            float _1984 = min(1.0, (10.0 * shadowTexel) / _1981);
            float _1985 = 0.560000002384185791015625 * _1984;
            vec3 _1986 = _1955 * _1985;
            float _1987 = 0.189999997615814208984375 * _1984;
            vec3 _1988 = _1955 * _1987;
            vec3 _1989 = _1960 * _1985;
            vec3 _1990 = _1960 * _1987;
            float _1992 = shadowTexel * (-0.75);
            vec3 _1994 = (_1988 + _1989) + vec3(_1992, _1992, 0.0);
            vec2 _1998 = vec2(float(_1886 - 2 * (_1886 / 2)), 0.0) + vec3(((_1869 * shadowAreas[_1886].x) + vec2(0.5)) + shadowAreas[_1886].yz, _1971).xy;
            vec3 _2011 = (_1986 - _1990) + vec3(_1970, _1992, 0.0);
            vec3 _2025 = (_1990 - _1986) + vec3(_1992, _1970, 0.0);
            vec3 _2039 = (vec3(_1970, _1970, 0.0) - _1988) - _1989;
            float _2052 = 2.5 * shadowTexel;
            float _2063 = clamp(((((((textureLod(shadowMap, vec3((_1998 + _1994.xy) * shadowSpace, _1971 + min(_1994.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1998 + _2011.xy) * shadowSpace, _1971 + min(_2011.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1998 + _2025.xy) * shadowSpace, _1971 + min(_2025.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1998 + _2039.xy) * shadowSpace, _1971 + min(_2039.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2052 / clamp(1.5 * _1981, shadowTexel * 0.3125, _2052), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _2064 = 2;
            int _2065 = 1;
            float _2079;
            if ((_1885 ? 2 : 1) < shadowCount)
            {
                _2079 = 1.0 - _2063;
            }
            else
            {
                _2079 = (1.0 - _2063) * clamp((_1865 - _1904) * 8.3333339691162109375, 0.0, 1.0);
            }
            _2080 = _2079;
            break;
        } while(false);
        float _2085 = max(min(0.20000000298023223876953125, _1487.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _2093 = dot(_1383, _1487);
        vec3 _2096 = normalize(_1487 + _1445);
        vec3 _2097 = cross(_1383, _2096);
        float _2099 = clamp(dot(_1487, _2096), 0.0, 1.0);
        float _2102 = clamp(dot(_1383, _2096), 0.0, 1.0) * _1489;
        float _2106 = _1489 / (dot(_2097, _2097) + (_2102 * _2102));
        float _2169;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2169 = 1.0;
                break;
            }
            vec2 _2146 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2148 = abs(_2146 - vec2(0.5));
            _2169 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2146, 0.0).x, clamp((0.5 - max(_2148.x, _2148.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2173 = _1831 + ((((sunColor * clamp(_2093, 0.0, 1.0)) * (_1474 + (_1482 * min((_2106 * _2106) / (max(_2099 * _2099, 0.100000001490116119384765625) * ((_1489 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1474) * (surfaceGlow.w * clamp(-_2093, 0.0, 1.0)))) * (((1.0 - _2080) * (smoothstep(0.0, _2085, dot(_306, _1487)) * smoothstep(0.0, _2085 * 0.5, dot(normalize(_316), _1487)))) * _2169));
    }
    else
    {
        _2173 = _1831;
    }
    vec3 _2175;
    _2175 = _2173;
    vec3 _2176;
    int _2178 = 0;
    for (;;)
    {
        bool _2188;
        if (_2178 < 32)
        {
            _2188 = _2178 < lightCount;
        }
        else
        {
            _2188 = false;
        }
        if (_2188)
        {
            vec3 _2193 = lightPlace[_2178].xyz - pass_TEXCOORD0;
            float _2194 = dot(_2193, _2193);
            float _2197 = lightPlace[_2178].w * lightPlace[_2178].w;
            if (_2194 < _2197)
            {
                int _2209 = int(lightColor[_2178].w) & 3;
                vec3 _2222;
                if (_2209 >= 2)
                {
                    _2222 = _2193 + (lightSide[_2178].xyz * clamp((-dot(_2193, lightSide[_2178].xyz)) / max(dot(lightSide[_2178].xyz, lightSide[_2178].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2222 = _2193;
                }
                float _2223 = dot(_2222, _2222);
                vec3 _2226 = _2222 * inversesqrt(max(_2223, 9.9999999747524270787835121154785e-07));
                float _2227 = _2194 / _2197;
                float _2230 = clamp(1.0 - (_2227 * _2227), 0.0, 1.0);
                float _2236 = (_2230 * _2230) / max(_2223, max(lightAim[_2178].w * lightAim[_2178].w, 0.00999999977648258209228515625));
                float _2260;
                if (_2209 == 1)
                {
                    float _2248 = clamp((dot(-_2226, lightAim[_2178].xyz) - lightSide[_2178].x) * lightSide[_2178].y, 0.0, 1.0);
                    _2260 = _2236 * (_2248 * _2248);
                }
                else
                {
                    float _2259;
                    if (_2209 == 2)
                    {
                        _2259 = _2236 * clamp(-dot(_2226, lightAim[_2178].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2259 = _2236;
                    }
                    _2260 = _2259;
                }
                bvec3 _2269 = bvec3((int(lightColor[_2178].w) & 64) != 0);
                vec3 _2274 = normalize(_2226 + _1445);
                vec3 _2275 = cross(_1383, _2274);
                float _2277 = clamp(dot(_2226, _2274), 0.0, 1.0);
                float _2280 = clamp(dot(_1383, _2274), 0.0, 1.0) * _1489;
                float _2284 = _1489 / (dot(_2275, _2275) + (_2280 * _2280));
                _2176 = _2175 + ((min(lightColor[_2178].xyz * _2260, vec3(1000.0)) * clamp(dot(_1383, _2226), 0.0, 1.0)) * (vec3(_2269.x ? vec3(0.0).x : _1474.x, _2269.y ? vec3(0.0).y : _1474.y, _2269.z ? vec3(0.0).z : _1474.z) + (_1482 * min((_2284 * _2284) / (max(_2277 * _2277, 0.100000001490116119384765625) * ((_1489 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _2176 = _2175;
            }
            _2175 = _2176;
            _2178++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2316;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2309 = texture(texture5, pass_TEXCOORD1).xyz;
        _2316 = surfaceGlow.xyz * (_2309 * ((_2309 * ((_2309 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2316 = surfaceGlow.xyz;
    }
    vec3 _2320 = (_2175 + _2316) * exposure;
    vec3 _2393;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2393 = _2320;
            break;
        }
        vec3 _2328 = pass_TEXCOORD0 - viewPos;
        float _2330 = max(length(_2328), 0.001000000047497451305389404296875);
        float _2332 = dot(_2328, sunDirection) / _2330;
        float _2335 = airAhead * airAhead;
        float _2341 = inversesqrt(max((1.0 + _2335) - ((2.0 * airAhead) * _2332), 9.9999997473787516355514526367188e-05));
        float _2370 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2373 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2374 = _2373 - _2370;
        float _2388;
        if (abs(_2374) > 0.001000000047497451305389404296875)
        {
            _2388 = (exp(-_2370) - exp(-_2373)) / _2374;
        }
        else
        {
            _2388 = exp(-_2370);
        }
        _2393 = mix(((airEven * (1.0 + (_2332 * _2332))) + (airForward * ((((1.0 - _2335) * _2341) * _2341) * _2341))) + airAround, _2320, exp((-airHides) * (_2330 * _2388)));
        break;
    } while(false);
    vec3 _2431;
    if (isUnbounded != 0)
    {
        _2431 = _2393;
    }
    else
    {
        vec3 _2430;
        do
        {
            float _2406 = max(_2393.x, max(_2393.y, _2393.z));
            if (_2406 < 0.7599999904632568359375)
            {
                _2430 = _2393;
                break;
            }
            float _2412 = 1.0 - (0.0576000027358531951904296875 / (_2406 + (-0.519999980926513671875)));
            _2430 = mix(mix(vec3(_2412), (_2393 * _2412) / vec3(_2406), vec3(1.0 / ((0.1500000059604644775390625 * (_2406 - _2412)) + 1.0))), mix(_2393, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2393, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2393)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2431 = _2430;
    }
    bool _2436;
    vec3 _2454;
    do
    {
        _2436 = mistAhead.w <= 0.0;
        if (_2436)
        {
            _2454 = viewPos;
            break;
        }
        vec3 _2441 = pass_TEXCOORD0 - mistEye;
        _2454 = mistEye + (_2441 * min(1.0 / max(dot(_2441, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2526;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2526 = _2431;
            break;
        }
        vec3 _2462 = pass_TEXCOORD0 - _2454;
        float _2467 = sqrt(dot(_2462, _2462) * dot(sunDirection.xz, sunDirection.xz));
        float _2476;
        if (_2467 > 9.9999997473787516355514526367188e-05)
        {
            _2476 = clamp(dot(_2462.xz, sunDirection.xz) / _2467, 0.0, 1.0);
        }
        else
        {
            _2476 = 0.0;
        }
        float _2503 = max((_2454.y - fogFloor) * fogThinning, -4.0);
        float _2506 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2507 = _2506 - _2503;
        float _2521;
        if (abs(_2507) > 0.001000000047497451305389404296875)
        {
            _2521 = (exp(-_2503) - exp(-_2506)) / _2507;
        }
        else
        {
            _2521 = exp(-_2503);
        }
        _2526 = mix(mix(fogColor, fogSunColor, vec3(_2476)) + (fogGlow * pow(clamp(dot(normalize(_2462), sunDirection), 0.0, 1.0), 12.0)), _2431, vec3(exp(((-fogThickness) * length(_2462)) * _2521)));
        break;
    } while(false);
    vec3 _2660;
    do
    {
        if (_2436)
        {
            _2660 = _2526;
            break;
        }
        vec3 _2533 = pass_TEXCOORD0 - mistEye;
        float _2537 = dot(_2533, mistAhead.xyz);
        vec2 _2551 = vec2(0.5) + ((vec2(dot(_2533, mistAcross.xyz), dot(_2533, mistUpward.xyz)) * 0.5) / vec2(max(_2537, 9.9999997473787516355514526367188e-05)));
        float _2559 = sqrt(clamp(_2537 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2562 = floor(_2559 + (-0.5));
        float _2563 = (_2559 - 1.0) - _2562;
        float _2564 = _2562 - 1.0;
        vec4 _2589;
        do
        {
            if (_2564 < 0.0)
            {
                _2589 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2579 = mistTile.xy * 0.5;
            _2589 = textureLod(mistMap, (vec2(_2564 - mistTile.z * trunc(_2564 / mistTile.z), floor(_2564 / mistTile.z)) + clamp(_2551, _2579, vec2(1.0) - _2579)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2590 = 0.5 - _2563;
        float _2596 = min(_2562 + 1.0, mistUpward.w - 1.0);
        vec4 _2621;
        do
        {
            if (_2596 < 0.0)
            {
                _2621 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2611 = mistTile.xy * 0.5;
            _2621 = textureLod(mistMap, (vec2(_2596 - mistTile.z * trunc(_2596 / mistTile.z), floor(_2596 / mistTile.z)) + clamp(_2551, _2611, vec2(1.0) - _2611)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2622 = 0.5 + _2563;
        vec4 _2650;
        do
        {
            if (_2562 < 0.0)
            {
                _2650 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2640 = mistTile.xy * 0.5;
            _2650 = textureLod(mistMap, (vec2(_2562 - mistTile.z * trunc(_2562 / mistTile.z), floor(_2562 / mistTile.z)) + clamp(_2551, _2640, vec2(1.0) - _2640)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2655 = ((_2589 * ((0.5 * _2590) * _2590)) + (_2650 * (0.75 - (_2563 * _2563)))) + (_2621 * ((0.5 * _2622) * _2622));
        _2660 = (_2526 * _2655.w) + _2655.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2660, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
