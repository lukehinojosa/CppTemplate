// Made from lit_plain_mist_capsules_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 5f7ffe11a9ffc423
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
    vec3 _305 = normalize(pass_TEXCOORD3);
    vec3 _306 = dFdx(pass_TEXCOORD0);
    vec3 _307 = dFdy(pass_TEXCOORD0);
    vec3 _308 = cross(_306, _307);
    vec3 _315;
    if (dot(_308, _305) < 0.0)
    {
        _315 = -_308;
    }
    else
    {
        _315 = _308;
    }
    vec2 _320 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _321 = _306.xz;
    vec2 _322 = _321 * paintLook.x;
    vec2 _323 = _307.xz;
    vec2 _324 = _323 * paintLook.x;
    float _325 = _305.x;
    float _327 = _305.z;
    bool _329 = abs(_325) > abs(_327);
    vec2 _335;
    if (_329)
    {
        _335 = pass_TEXCOORD0.zy;
    }
    else
    {
        _335 = pass_TEXCOORD0.xy;
    }
    vec2 _336 = _335 * paintLook.x;
    vec2 _342;
    if (_329)
    {
        _342 = _306.zy;
    }
    else
    {
        _342 = _306.xy;
    }
    vec2 _343 = _342 * paintLook.x;
    vec2 _349;
    if (_329)
    {
        _349 = _307.zy;
    }
    else
    {
        _349 = _307.xy;
    }
    vec2 _350 = _349 * paintLook.x;
    float _351 = _305.y;
    float _352 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _351);
    float _353 = 1.0 - _352;
    float _354 = _320.x;
    float _356 = _320.y;
    vec2 _363 = vec2((_354 * 0.800000011920928955078125) - (_356 * 0.60000002384185791015625), (_354 * 0.60000002384185791015625) + (_356 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _364 = _322.x;
    float _366 = _322.y;
    vec2 _373 = vec2((_364 * 0.800000011920928955078125) - (_366 * 0.60000002384185791015625), (_364 * 0.60000002384185791015625) + (_366 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _374 = _324.x;
    float _376 = _324.y;
    vec2 _383 = vec2((_374 * 0.800000011920928955078125) - (_376 * 0.60000002384185791015625), (_374 * 0.60000002384185791015625) + (_376 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _295[5];
    _295[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _295[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _295[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _295[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _295[0] = clamp((((1.0 - _295[1]) - _295[2]) - _295[3]) - _295[4], 0.0, 1.0);
    float _413;
    float _416;
    _413 = paintLayers[3].w;
    _416 = 0.0;
    vec4 _296[5];
    vec3 _297[5];
    vec3 _298[5];
    float _414;
    float _417;
    for (int _418 = 0; _418 < 5; _413 = _414, _416 = _417, _418++)
    {
        _296[_418] = vec4(0.0);
        _297[_418] = vec3(0.0);
        _298[_418] = vec3(1.0);
        if (_295[_418] > 0.0040000001899898052215576171875)
        {
            vec4 _470;
            if (_353 < 1.0)
            {
                vec4 _469;
                do
                {
                    if (_418 == 0)
                    {
                        _469 = textureGrad(texture0, _320, _322, _324);
                        break;
                    }
                    if (_418 == 1)
                    {
                        _469 = textureGrad(texture1, _320, _322, _324);
                        break;
                    }
                    if (_418 == 2)
                    {
                        _469 = textureGrad(texture2, _320, _322, _324);
                        break;
                    }
                    if (_418 == 3)
                    {
                        _469 = textureGrad(texture3, _320, _322, _324);
                        break;
                    }
                    _469 = textureGrad(texture4, _320, _322, _324);
                    break;
                } while(false);
                _470 = _469;
            }
            else
            {
                _470 = vec4(0.0);
            }
            vec4 _510;
            if (_353 > 0.0)
            {
                vec4 _509;
                do
                {
                    if (_418 == 0)
                    {
                        _509 = textureGrad(texture0, _336, _343, _350);
                        break;
                    }
                    if (_418 == 1)
                    {
                        _509 = textureGrad(texture1, _336, _343, _350);
                        break;
                    }
                    if (_418 == 2)
                    {
                        _509 = textureGrad(texture2, _336, _343, _350);
                        break;
                    }
                    if (_418 == 3)
                    {
                        _509 = textureGrad(texture3, _336, _343, _350);
                        break;
                    }
                    _509 = textureGrad(texture4, _336, _343, _350);
                    break;
                } while(false);
                _510 = _509;
            }
            else
            {
                _510 = vec4(0.0);
            }
            _296[_418] = mix(_470, _510, vec4(_353));
            vec4 _547;
            do
            {
                if (_418 == 0)
                {
                    _547 = textureGrad(texture0, _363, _373, _383);
                    break;
                }
                if (_418 == 1)
                {
                    _547 = textureGrad(texture1, _363, _373, _383);
                    break;
                }
                if (_418 == 2)
                {
                    _547 = textureGrad(texture2, _363, _373, _383);
                    break;
                }
                if (_418 == 3)
                {
                    _547 = textureGrad(texture3, _363, _373, _383);
                    break;
                }
                _547 = textureGrad(texture4, _363, _373, _383);
                break;
            } while(false);
            _296[_418].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _547.z));
            vec2 _558 = ((_470.xy * 2.0) - vec2(1.0)) * (_352 * 2.0);
            vec2 _563 = ((_510.xy * 2.0) - vec2(1.0)) * (_353 * 2.0);
            vec3 _576;
            if (_329)
            {
                _576 = vec3(0.0, _563.yx);
            }
            else
            {
                _576 = vec3(_563, 0.0);
            }
            _297[_418] = vec3(_558.x, 0.0, _558.y) + _576;
            float _1304;
            if (_418 == 3)
            {
                float _581 = length(_306);
                float _582 = length(_307);
                float _586 = max(min(_581, _582), max(_581, _582) * 0.300000011920928955078125);
                vec2 _590 = pass_TEXCOORD0.xz - paintSand[0].xy;
                vec2 _614;
                if (paintSand[1].x > 0.0)
                {
                    vec2 _598 = abs(_590 - paintSand[0].zw);
                    _614 = textureLod(texture5, _590 * paintSand[1].x, 0.0).xy * (1.0 - smoothstep(0.85000002384185791015625, 1.0, max(_598.x, _598.y) / paintSand[1].y));
                }
                else
                {
                    _614 = vec2(0.0);
                }
                float _616 = smoothstep(0.0500000007450580596923828125, 0.60000002384185791015625, _614.x);
                float _618 = (1.0 - _616) * _352;
                vec2 _1023;
                float _1024;
                if (_618 > 0.0)
                {
                    vec3 _1015;
                    do
                    {
                        vec2 _627 = pass_TEXCOORD0.xz * 1.0499999523162841796875;
                        vec2 _628 = floor(_627);
                        ivec2 _629 = ivec2(_628);
                        vec2 _630 = _627 - _628;
                        vec2 _634 = (_630 * _630) * (vec2(3.0) - (_630 * 2.0));
                        uint _645 = ((uint(_629.x) * 73856093u) ^ (uint(_629.y) * 19349663u)) ^ 250478373u;
                        uint _648 = (_645 ^ (_645 >> 15u)) * 2246822519u;
                        uint _651 = (_648 ^ (_648 >> 13u)) * 3266489917u;
                        float _656 = float((_651 ^ (_651 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _657 = _629 + ivec2(1, 0);
                        uint _665 = ((uint(_657.x) * 73856093u) ^ (uint(_657.y) * 19349663u)) ^ 250478373u;
                        uint _668 = (_665 ^ (_665 >> 15u)) * 2246822519u;
                        uint _671 = (_668 ^ (_668 >> 13u)) * 3266489917u;
                        float _676 = float((_671 ^ (_671 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _677 = _629 + ivec2(0, 1);
                        uint _685 = ((uint(_677.x) * 73856093u) ^ (uint(_677.y) * 19349663u)) ^ 250478373u;
                        uint _688 = (_685 ^ (_685 >> 15u)) * 2246822519u;
                        uint _691 = (_688 ^ (_688 >> 13u)) * 3266489917u;
                        float _696 = float((_691 ^ (_691 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _699 = _629 + ivec2(1);
                        uint _707 = ((uint(_699.x) * 73856093u) ^ (uint(_699.y) * 19349663u)) ^ 250478373u;
                        uint _710 = (_707 ^ (_707 >> 15u)) * 2246822519u;
                        uint _713 = (_710 ^ (_710 >> 13u)) * 3266489917u;
                        float _719 = ((_656 - _676) - _696) + (float((_713 ^ (_713 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _720 = _676 - _656;
                        float _721 = _696 - _656;
                        float _728 = _634.x;
                        float _731 = _634.y;
                        float _738 = ((((_656 + (_720 * _728)) + (_721 * _731)) + ((_719 * _728) * _731)) * 2.0) - 1.0;
                        vec2 _742 = pass_TEXCOORD0.xz * 3.099999904632568359375;
                        vec2 _743 = floor(_742);
                        ivec2 _744 = ivec2(_743);
                        vec2 _745 = _742 - _743;
                        vec2 _749 = (_745 * _745) * (vec2(3.0) - (_745 * 2.0));
                        uint _760 = ((uint(_744.x) * 73856093u) ^ (uint(_744.y) * 19349663u)) ^ 417463955u;
                        uint _763 = (_760 ^ (_760 >> 15u)) * 2246822519u;
                        uint _766 = (_763 ^ (_763 >> 13u)) * 3266489917u;
                        float _771 = float((_766 ^ (_766 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _772 = _744 + ivec2(1, 0);
                        uint _780 = ((uint(_772.x) * 73856093u) ^ (uint(_772.y) * 19349663u)) ^ 417463955u;
                        uint _783 = (_780 ^ (_780 >> 15u)) * 2246822519u;
                        uint _786 = (_783 ^ (_783 >> 13u)) * 3266489917u;
                        float _791 = float((_786 ^ (_786 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _792 = _744 + ivec2(0, 1);
                        uint _800 = ((uint(_792.x) * 73856093u) ^ (uint(_792.y) * 19349663u)) ^ 417463955u;
                        uint _803 = (_800 ^ (_800 >> 15u)) * 2246822519u;
                        uint _806 = (_803 ^ (_803 >> 13u)) * 3266489917u;
                        float _811 = float((_806 ^ (_806 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _814 = _744 + ivec2(1);
                        uint _822 = ((uint(_814.x) * 73856093u) ^ (uint(_814.y) * 19349663u)) ^ 417463955u;
                        uint _825 = (_822 ^ (_822 >> 15u)) * 2246822519u;
                        uint _828 = (_825 ^ (_825 >> 13u)) * 3266489917u;
                        float _834 = ((_771 - _791) - _811) + (float((_828 ^ (_828 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _835 = _791 - _771;
                        float _836 = _811 - _771;
                        float _843 = _749.x;
                        float _846 = _749.y;
                        float _853 = ((((_771 + (_835 * _843)) + (_836 * _846)) + ((_834 * _843) * _846)) * 2.0) - 1.0;
                        vec2 _869 = ((paintSand[1].zw * vec2(10.5263156890869140625)) + (vec3((((_630 * 6.0) * (vec2(1.0) - _630)) * (vec2(_720, _721) + (_634.yx * _719))) * 2.0, _738).xy * 1.5750000476837158203125)) + (vec3((((_745 * 6.0) * (vec2(1.0) - _745)) * (vec2(_835, _836) + (_749.yx * _834))) * 2.0, _853).xy * 0.99199998378753662109375);
                        float _874 = abs(dot(_869, _321)) + abs(dot(_869, _323));
                        float _876 = 1.0 - smoothstep(0.25, 0.699999988079071044921875, _874);
                        if (_876 <= 0.0)
                        {
                            _1015 = vec3(0.0, 0.0, 0.4000000059604644775390625);
                            break;
                        }
                        vec2 _880 = pass_TEXCOORD0.xz * 0.800000011920928955078125;
                        vec2 _881 = floor(_880);
                        ivec2 _882 = ivec2(_881);
                        vec2 _883 = _880 - _881;
                        vec2 _887 = (_883 * _883) * (vec2(3.0) - (_883 * 2.0));
                        uint _895 = ((uint(_882.x) * 73856093u) ^ (uint(_882.y) * 19349663u)) ^ 584449537u;
                        uint _898 = (_895 ^ (_895 >> 15u)) * 2246822519u;
                        uint _901 = (_898 ^ (_898 >> 13u)) * 3266489917u;
                        float _906 = float((_901 ^ (_901 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _907 = _882 + ivec2(1, 0);
                        uint _915 = ((uint(_907.x) * 73856093u) ^ (uint(_907.y) * 19349663u)) ^ 584449537u;
                        uint _918 = (_915 ^ (_915 >> 15u)) * 2246822519u;
                        uint _921 = (_918 ^ (_918 >> 13u)) * 3266489917u;
                        float _926 = float((_921 ^ (_921 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _927 = _882 + ivec2(0, 1);
                        uint _935 = ((uint(_927.x) * 73856093u) ^ (uint(_927.y) * 19349663u)) ^ 584449537u;
                        uint _938 = (_935 ^ (_935 >> 15u)) * 2246822519u;
                        uint _941 = (_938 ^ (_938 >> 13u)) * 3266489917u;
                        float _946 = float((_941 ^ (_941 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _949 = _882 + ivec2(1);
                        uint _957 = ((uint(_949.x) * 73856093u) ^ (uint(_949.y) * 19349663u)) ^ 584449537u;
                        uint _960 = (_957 ^ (_957 >> 15u)) * 2246822519u;
                        uint _963 = (_960 ^ (_960 >> 13u)) * 3266489917u;
                        float _971 = _887.x;
                        float _975 = _887.y;
                        float _987 = 0.4000000059604644775390625 + (0.60000002384185791015625 * clamp(((((((_906 + ((_926 - _906) * _971)) + ((_946 - _906) * _975)) + (((((_906 - _926) - _946) + (float((_963 ^ (_963 >> 16u)) >> 8u) * 5.9604644775390625e-08)) * _971) * _975)) * 2.0) - 1.0) * 0.89999997615814208984375) + 0.550000011920928955078125, 0.0, 1.0));
                        float _988 = fract(((dot(pass_TEXCOORD0.xz, paintSand[1].zw) * 10.5263156890869140625) + (_738 * 1.5)) + (_853 * 0.319999992847442626953125));
                        float _990 = clamp(_988 * 1.470588207244873046875, 0.0, 1.0);
                        float _995 = max(0.0500000007450580596923828125, _874 * 0.5);
                        float _998 = smoothstep(0.680000007152557373046875 - _995, 0.680000007152557373046875 + _995, _988);
                        float _1000 = 1.0 - clamp((_988 - 0.680000007152557373046875) * 3.125, 0.0, 1.0);
                        vec2 _1009 = _869 * (((mix(_990 * 2.94117641448974609375, _1000 * (-6.25), _998) * 0.0089999996125698089599609375) * _987) * _876);
                        _1015 = vec3(_1009, mix(0.4000000059604644775390625, mix(_990 * _990, _1000 * _1000, _998), _987 * _876));
                        break;
                    } while(false);
                    vec3 _1016 = _1015 * _618;
                    _1023 = _1016.xy;
                    _1024 = 1.0 + ((_1016.z - (0.4000000059604644775390625 * _618)) * 0.119999997317790985107421875);
                }
                else
                {
                    _1023 = vec2(0.0);
                    _1024 = 1.0;
                }
                float _1028 = (_616 * mix(0.25, 1.0, _614.y)) * _351;
                float _1031 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _586 * 33.33333587646484375);
                vec3 _1152;
                if (_1031 > 0.0)
                {
                    vec2 _1036 = pass_TEXCOORD0.xz * vec2(33.33333587646484375);
                    vec2 _1037 = floor(_1036);
                    ivec2 _1038 = ivec2(_1037);
                    vec2 _1039 = _1036 - _1037;
                    vec2 _1043 = (_1039 * _1039) * (vec2(3.0) - (_1039 * 2.0));
                    uint _1054 = ((uint(_1038.x) * 73856093u) ^ (uint(_1038.y) * 19349663u)) ^ 918420701u;
                    uint _1057 = (_1054 ^ (_1054 >> 15u)) * 2246822519u;
                    uint _1060 = (_1057 ^ (_1057 >> 13u)) * 3266489917u;
                    float _1065 = float((_1060 ^ (_1060 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1066 = _1038 + ivec2(1, 0);
                    uint _1074 = ((uint(_1066.x) * 73856093u) ^ (uint(_1066.y) * 19349663u)) ^ 918420701u;
                    uint _1077 = (_1074 ^ (_1074 >> 15u)) * 2246822519u;
                    uint _1080 = (_1077 ^ (_1077 >> 13u)) * 3266489917u;
                    float _1085 = float((_1080 ^ (_1080 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1086 = _1038 + ivec2(0, 1);
                    uint _1094 = ((uint(_1086.x) * 73856093u) ^ (uint(_1086.y) * 19349663u)) ^ 918420701u;
                    uint _1097 = (_1094 ^ (_1094 >> 15u)) * 2246822519u;
                    uint _1100 = (_1097 ^ (_1097 >> 13u)) * 3266489917u;
                    float _1105 = float((_1100 ^ (_1100 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1108 = _1038 + ivec2(1);
                    uint _1116 = ((uint(_1108.x) * 73856093u) ^ (uint(_1108.y) * 19349663u)) ^ 918420701u;
                    uint _1119 = (_1116 ^ (_1116 >> 15u)) * 2246822519u;
                    uint _1122 = (_1119 ^ (_1119 >> 13u)) * 3266489917u;
                    float _1128 = ((_1065 - _1085) - _1105) + (float((_1122 ^ (_1122 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1129 = _1085 - _1065;
                    float _1130 = _1105 - _1065;
                    float _1137 = _1043.x;
                    float _1140 = _1043.y;
                    _1152 = vec3((((_1039 * 6.0) * (vec2(1.0) - _1039)) * (vec2(_1129, _1130) + (_1043.yx * _1128))) * 2.0, ((((_1065 + (_1129 * _1137)) + (_1130 * _1140)) + ((_1128 * _1137) * _1140)) * 2.0) - 1.0) * _1031;
                }
                else
                {
                    _1152 = vec3(0.0);
                }
                float _1159 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _586 * 249.9999847412109375);
                vec3 _1280;
                if (_1159 > 0.0)
                {
                    vec2 _1164 = pass_TEXCOORD0.xz * vec2(249.9999847412109375);
                    vec2 _1165 = floor(_1164);
                    ivec2 _1166 = ivec2(_1165);
                    vec2 _1167 = _1164 - _1165;
                    vec2 _1171 = (_1167 * _1167) * (vec2(3.0) - (_1167 * 2.0));
                    uint _1182 = ((uint(_1166.x) * 73856093u) ^ (uint(_1166.y) * 19349663u)) ^ 1419377447u;
                    uint _1185 = (_1182 ^ (_1182 >> 15u)) * 2246822519u;
                    uint _1188 = (_1185 ^ (_1185 >> 13u)) * 3266489917u;
                    float _1193 = float((_1188 ^ (_1188 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1194 = _1166 + ivec2(1, 0);
                    uint _1202 = ((uint(_1194.x) * 73856093u) ^ (uint(_1194.y) * 19349663u)) ^ 1419377447u;
                    uint _1205 = (_1202 ^ (_1202 >> 15u)) * 2246822519u;
                    uint _1208 = (_1205 ^ (_1205 >> 13u)) * 3266489917u;
                    float _1213 = float((_1208 ^ (_1208 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1214 = _1166 + ivec2(0, 1);
                    uint _1222 = ((uint(_1214.x) * 73856093u) ^ (uint(_1214.y) * 19349663u)) ^ 1419377447u;
                    uint _1225 = (_1222 ^ (_1222 >> 15u)) * 2246822519u;
                    uint _1228 = (_1225 ^ (_1225 >> 13u)) * 3266489917u;
                    float _1233 = float((_1228 ^ (_1228 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1236 = _1166 + ivec2(1);
                    uint _1244 = ((uint(_1236.x) * 73856093u) ^ (uint(_1236.y) * 19349663u)) ^ 1419377447u;
                    uint _1247 = (_1244 ^ (_1244 >> 15u)) * 2246822519u;
                    uint _1250 = (_1247 ^ (_1247 >> 13u)) * 3266489917u;
                    float _1256 = ((_1193 - _1213) - _1233) + (float((_1250 ^ (_1250 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1257 = _1213 - _1193;
                    float _1258 = _1233 - _1193;
                    float _1265 = _1171.x;
                    float _1268 = _1171.y;
                    _1280 = vec3((((_1167 * 6.0) * (vec2(1.0) - _1167)) * (vec2(_1257, _1258) + (_1171.yx * _1256))) * 2.0, ((((_1193 + (_1257 * _1265)) + (_1258 * _1268)) + ((_1256 * _1265) * _1268)) * 2.0) - 1.0) * _1159;
                }
                else
                {
                    _1280 = vec3(0.0);
                }
                vec2 _1283 = (_1023 + (_1152.xy * mix(0.02999999932944774627685546875, 0.119999997317790985107421875, _1028))) + (_1280.xy * 0.100000001490116119384765625);
                float _1294 = smoothstep(0.0500000007450580596923828125, 0.75, _614.y + ((_1152.z * 0.1500000059604644775390625) * _614.y));
                _298[_418] = mix(vec3(1.0), vec3(0.4699999988079071044921875, 0.439999997615814208984375, 0.4199999868869781494140625), vec3(_1294)) * (_1024 + ((_1280.z * 0.0500000007450580596923828125) + (_1152.z * mix(0.014999999664723873138427734375, 0.0500000007450580596923828125, _1028))));
                _297[_418] += vec3(_1283.x, 0.0, _1283.y);
                _1304 = mix(paintLayers[3].w, 0.62000000476837158203125, _1294);
            }
            else
            {
                _1304 = _413;
            }
            _414 = _1304;
            _417 = max(_416, _296[_418].w + (_295[_418] * 1.60000002384185791015625));
        }
        else
        {
            _414 = _413;
            _417 = _416;
        }
    }
    vec2 _1312;
    vec3 _1315;
    vec3 _1317;
    float _1319;
    _1312 = vec2(0.0);
    _1315 = vec3(0.0);
    _1317 = vec3(0.0);
    _1319 = 0.0;
    vec2 _1313;
    vec3 _1316;
    vec3 _1318;
    float _1320;
    for (int _1321 = 0; _1321 < 5; _1312 = _1313, _1315 = _1316, _1317 = _1318, _1319 = _1320, _1321++)
    {
        float _1340;
        if (_295[_1321] > 0.0040000001899898052215576171875)
        {
            _1340 = max(((_296[_1321].w + (_295[_1321] * 1.60000002384185791015625)) - _416) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _1340 = 0.0;
        }
        _1316 = _1315 + ((paintLayers[_1321].xyz * _298[_1321]) * ((_296[_1321].z * 2.0) * _1340));
        _1318 = _1317 + (_297[_1321] * _1340);
        float _1361;
        if (_1321 == 3)
        {
            _1361 = _413;
        }
        else
        {
            _1361 = paintLayers[_1321].w;
        }
        _1313 = _1312 + (vec2(_1361, _296[_1321].w) * _1340);
        _1320 = _1319 + _1340;
    }
    float _1366 = max(_1319, 9.9999997473787516355514526367188e-05);
    float _1369 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _1370 = vec3(_1366);
    float _1372 = 1.0 - _1369;
    vec3 _1375 = normalize(_305 - ((_1317 / _1370) * _1372));
    float _1393;
    if (_295[0] > 0.0040000001899898052215576171875)
    {
        _1393 = 0.5 + _296[0].z;
    }
    else
    {
        _1393 = 1.0;
    }
    vec3 _1395;
    _1395 = vec3(0.0);
    for (int _1398 = 0; _1398 < 5; )
    {
        _1395 += (max((pow(max(paintLayers[_1398].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _295[_1398]);
        _1398++;
        continue;
    }
    vec3 _1423 = clamp((pass_TEXCOORD2.xyz - (_1395 * _1372)) / vec3(max(_1369, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _1431 = mix(_1315 / _1370, (_1423 * ((_1423 * ((_1423 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _1393, vec3(_1369));
    vec3 _1437 = normalize(viewPos - pass_TEXCOORD0);
    float _1450;
    if ((surfaceMaps & 1) != 0)
    {
        _1450 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _1450 = surfaceNumbers.x;
    }
    float _1451 = clamp(mix(_1312.x / _1366, 1.0, _1369), 0.07999999821186065673828125, 1.0);
    vec3 _1452 = dFdx(_1375);
    vec3 _1453 = dFdy(_1375);
    float _1458 = _1451 * _1451;
    float _1464 = sqrt(sqrt(clamp((_1458 * _1458) + min(0.25 * (dot(_1452, _1452) + dot(_1453, _1453)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1466 = _1431 * (1.0 - _1450);
    vec3 _1474 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1431, vec3(_1450)) * _1372;
    vec3 _1479 = normalize(sunDirection);
    float _1480 = _1464 * _1464;
    float _1481 = max(_1480, 0.02999999932944774627685546875);
    vec3 _1482 = _1375 * _1375;
    float _1488 = _1482.x;
    float _1495 = _1482.y;
    float _1503 = _1482.z;
    vec3 _1506 = (((ambientCube[int(_1375.x < 0.0)] * _1488) + (ambientCube[(_1375.y < 0.0) ? 3 : 2] * _1495)) + (ambientCube[(_1375.z < 0.0) ? 5 : 4] * _1503)).xyz;
    float _1551;
    vec3 _1552;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1515 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1520 = _305 * _305;
        vec3 _1545 = ((_1515 * _1515) * bakedRange) * clamp(_1506 / max((((ambientCube[int(_325 < 0.0)] * _1520.x) + (ambientCube[(_351 < 0.0) ? 3 : 2] * _1520.y)) + (ambientCube[(_327 < 0.0) ? 5 : 4] * _1520.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1551 = clamp(dot(_1545, vec3(0.333000004291534423828125)) / max(dot(_1506, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1552 = _1545;
    }
    else
    {
        _1551 = 1.0;
        _1552 = _1506;
    }
    vec3 _1561 = -_1375;
    vec3 _1582 = (((ambientCube[int(_1561.x < 0.0)] * _1488) + (ambientCube[(_1561.y < 0.0) ? 3 : 2] * _1495)) + (ambientCube[(_1561.z < 0.0) ? 5 : 4] * _1503)).xyz;
    vec3 _1589 = reflect(-_1437, _1375);
    vec4 _1591 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1464) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1592 = _1591.x;
    vec2 _1602 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1592 * _1592, exp2((-9.27999973297119140625) * max(dot(_1375, _1437), 0.001000000047497451305389404296875))) * _1592) + _1591.y)) + _1591.zw;
    float _1613;
    _1613 = 0.0;
    float _1614;
    int _1616 = 0;
    for (;;)
    {
        bool _1626;
        if (_1616 < 16)
        {
            _1626 = _1616 < capsuleCount;
        }
        else
        {
            _1626 = false;
        }
        if (_1626)
        {
            vec3 _1631 = capsuleBodies[_1616].xyz - pass_TEXCOORD0;
            if (dot(_1631, _1631) > (capsuleBodies[_1616].w * capsuleBodies[_1616].w))
            {
                _1614 = _1613;
                int _1617 = _1616 + 1;
                _1613 = _1614;
                _1616 = _1617;
                continue;
            }
            int _1641 = int(capsuleParts[_1616].x);
            int _1644 = int(capsuleParts[_1616].y);
            float _1646;
            _1646 = _1613;
            float _1647;
            int _1649 = _1641;
            for (;;)
            {
                bool _1658;
                if (_1649 < (_1641 + _1644))
                {
                    _1658 = _1649 < 96;
                }
                else
                {
                    _1658 = false;
                }
                if (_1658)
                {
                    vec3 _1668 = ((capsuleFrom[_1649].xyz + capsuleTo[_1649].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1668, _1668) < (capsuleTo[_1649].w * capsuleTo[_1649].w))
                    {
                        vec3 _1677 = capsuleFrom[_1649].xyz - pass_TEXCOORD0;
                        vec3 _1678 = capsuleTo[_1649].xyz - pass_TEXCOORD0;
                        vec3 _1679 = _1678 - _1677;
                        float _1681 = max(dot(_1679, _1679), 9.9999999392252902907785028219223e-09);
                        float _1684 = (-dot(_1677, _1679)) / _1681;
                        vec3 _1687 = _1677 + (_1679 * clamp(_1684, 0.0, 1.0));
                        float _1689 = max(length(_1687), capsuleFrom[_1649].w);
                        float _1694 = inversesqrt(_1681);
                        vec3 _1695 = _1679 * _1694;
                        float _1697 = max(length(_1677), capsuleFrom[_1649].w);
                        float _1699 = max(length(_1678), capsuleFrom[_1649].w);
                        float _1725 = capsuleTo[_1649].w - ((0.5 * _1681) * _1694);
                        _1647 = _1646 + ((clamp((((dot(_1375, _1677) / _1697) + (dot(_1375, _1678) / _1699)) + ((2.0 * dot(_1375, _1687)) / _1689)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1689) * _1689) / max(_1725 * _1725, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1649].w * capsuleFrom[_1649].w) / (_1689 * _1689)) + (((0.6366198062896728515625 * capsuleFrom[_1649].w) / max(length(_1677 + (_1679 * _1684)), capsuleFrom[_1649].w)) * abs((dot(_1678, _1695) / _1699) - (dot(_1677, _1695) / _1697)))));
                    }
                    else
                    {
                        _1647 = _1646;
                    }
                    _1646 = _1647;
                    _1649++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1614 = _1646;
            int _1617 = _1616 + 1;
            _1613 = _1614;
            _1616 = _1617;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1739 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _1312.y / _1366)), 1.0, _1369) * exp(-_1613);
    vec3 _1789;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1748 = _1589 * _1589;
            _1789 = (((ambientCube[int(_1589.x < 0.0)] * _1748.x) + (ambientCube[(_1589.y < 0.0) ? 3 : 2] * _1748.y)) + (ambientCube[(_1589.z < 0.0) ? 5 : 4] * _1748.z)).xyz;
            break;
        }
        float _1777 = _1589.y;
        _1789 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1777, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1480, 0.0199999995529651641845703125 + _1480, _1777)));
        break;
    } while(false);
    vec3 _1793 = ((((_1552 * (1.0 + (surfaceMoreSky + (_1369 * paintLook.z)))) + (_1582 * (_1369 * paintLook.w))) * _1466) + ((_1789 * _1551) * ((_1474 * _1602.x) + vec3(_1602.y * clamp(50.0 * _1474.y, 0.0, 1.0))))) * _1739;
    vec3 _1803;
    if (surfaceGlow.w > 0.0)
    {
        _1803 = _1793 + (((_1582 * surfaceGlow.w) * _1466) * _1739);
    }
    else
    {
        _1803 = _1793;
    }
    vec3 _2307;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1818;
        int _1822;
        float _2052;
        do
        {
            _1818 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1819 = dFdx(_1818);
            vec3 _1820 = dFdy(_1818);
            _1822 = shadowsEnabled;
            if (_1822 == 0)
            {
                _2052 = 0.0;
                break;
            }
            float _1826 = dot(_305, _1479);
            if (_1826 <= 0.0)
            {
                _2052 = 1.0;
                break;
            }
            if (_1818.z > 1.0)
            {
                _2052 = 0.0;
                break;
            }
            float _1837 = 1.0 - (32.0 * shadowTexel);
            vec2 _1841 = _1818.xy - vec2(0.5);
            vec2 _1846 = abs((_1841 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1850 = max(_1846.x, _1846.y) * 2.0;
            bool _1857;
            if (_1850 >= _1837)
            {
                _1857 = shadowCount > 1;
            }
            else
            {
                _1857 = false;
            }
            int _1858 = int(_1857);
            bool _1859 = false;
            bool _1860 = true;
            float _1876;
            if (!_1857)
            {
                _1876 = _1850;
            }
            else
            {
                vec2 _1871 = abs((_1841 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1876 = max(_1871.x, _1871.y) * 2.0;
            }
            if (_1876 >= _1837)
            {
                _2052 = 0.0;
                break;
            }
            float _1884 = sqrt(1.0 - min(_1826 * _1826, 1.0)) / _1826;
            float _1885 = _1819.x;
            float _1886 = _1820.y;
            float _1888 = _1819.y;
            float _1889 = _1820.x;
            float _1892 = _1819.z;
            float _1894 = _1820.z;
            vec3 _1927 = vec3(_1819.xy * shadowAreas[_1858].x, _1892);
            vec3 _1932 = vec3(_1820.xy * shadowAreas[_1858].x, _1894);
            int _1935 = 0;
            int _1936 = 0;
            float _1942 = shadowTexel * 0.75;
            float _1943 = _1818.z - ((shadowTexelDepth / shadowAreas[_1858].x) * (1.0 + (2.5 * min(max(_1884, min(((length(vec2((_1892 * _1886) - (_1888 * _1894), (_1885 * _1894) - (_1892 * _1889))) / max(abs((_1885 * _1886) - (_1888 * _1889)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_1884 * 1.5) + 1.0)), 5.0))));
            vec2 _1949 = abs(_1927.xy) + abs(_1932.xy);
            float _1953 = max(max(_1949.x, _1949.y), 1.0000000116860974230803549289703e-07);
            float _1956 = min(1.0, (10.0 * shadowTexel) / _1953);
            float _1957 = 0.560000002384185791015625 * _1956;
            vec3 _1958 = _1927 * _1957;
            float _1959 = 0.189999997615814208984375 * _1956;
            vec3 _1960 = _1927 * _1959;
            vec3 _1961 = _1932 * _1957;
            vec3 _1962 = _1932 * _1959;
            float _1964 = shadowTexel * (-0.75);
            vec3 _1966 = (_1960 + _1961) + vec3(_1964, _1964, 0.0);
            vec2 _1970 = vec2(float(_1858 - 2 * (_1858 / 2)), 0.0) + vec3(((_1841 * shadowAreas[_1858].x) + vec2(0.5)) + shadowAreas[_1858].yz, _1943).xy;
            vec3 _1983 = (_1958 - _1962) + vec3(_1942, _1964, 0.0);
            vec3 _1997 = (_1962 - _1958) + vec3(_1964, _1942, 0.0);
            vec3 _2011 = (vec3(_1942, _1942, 0.0) - _1960) - _1961;
            float _2024 = 2.5 * shadowTexel;
            float _2035 = clamp(((((((textureLod(shadowMap, vec3((_1970 + _1966.xy) * shadowSpace, _1943 + min(_1966.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1970 + _1983.xy) * shadowSpace, _1943 + min(_1983.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1970 + _1997.xy) * shadowSpace, _1943 + min(_1997.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1970 + _2011.xy) * shadowSpace, _1943 + min(_2011.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2024 / clamp(1.5 * _1953, shadowTexel * 0.3125, _2024), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _2036 = 2;
            int _2037 = 1;
            float _2051;
            if ((_1857 ? 2 : 1) < shadowCount)
            {
                _2051 = 1.0 - _2035;
            }
            else
            {
                _2051 = (1.0 - _2035) * clamp((_1837 - _1876) * 8.3333339691162109375, 0.0, 1.0);
            }
            _2052 = _2051;
            break;
        } while(false);
        float _2057 = max(min(0.20000000298023223876953125, _1479.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _2064 = (1.0 - _2052) * (smoothstep(0.0, _2057, dot(_305, _1479)) * smoothstep(0.0, _2057 * 0.5, dot(normalize(_315), _1479)));
        bool _2071;
        if (_1822 != 0)
        {
            _2071 = shadowCount == 0;
        }
        else
        {
            _2071 = true;
        }
        bool _2077;
        if (!_2071)
        {
            _2077 = _1818.z > 1.0;
        }
        else
        {
            _2077 = true;
        }
        bool _2102;
        if (!_2077)
        {
            int _2083 = shadowCount - 1;
            vec2 _2092 = abs(((_1818.xy - vec2(0.5)) * shadowAreas[_2083].x) + shadowAreas[_2083].yz);
            _2102 = (max(_2092.x, _2092.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _2102 = true;
        }
        float _2226;
        if (_2102)
        {
            float _2108 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2110;
            _2110 = 1.0;
            float _2111;
            int _2113 = 0;
            for (;;)
            {
                bool _2123;
                if (_2113 < 16)
                {
                    _2123 = _2113 < capsuleCount;
                }
                else
                {
                    _2123 = false;
                }
                if (_2123)
                {
                    vec3 _2128 = capsuleBodies[_2113].xyz - pass_TEXCOORD0;
                    vec3 _2132 = _2128 - (_1479 * clamp(dot(_2128, _1479), 0.0, 10000.0));
                    if (dot(_2132, _2132) > (capsuleParts[_2113].z * capsuleParts[_2113].z))
                    {
                        _2111 = _2110;
                        int _2114 = _2113 + 1;
                        _2110 = _2111;
                        _2113 = _2114;
                        continue;
                    }
                    int _2142 = int(capsuleParts[_2113].x);
                    int _2145 = int(capsuleParts[_2113].y);
                    float _2147;
                    _2147 = _2110;
                    float _2148;
                    int _2150 = _2142;
                    for (;;)
                    {
                        bool _2159;
                        if (_2150 < (_2142 + _2145))
                        {
                            _2159 = _2150 < 96;
                        }
                        else
                        {
                            _2159 = false;
                        }
                        if (_2159)
                        {
                            float _2224;
                            do
                            {
                                vec3 _2167 = capsuleFrom[_2150].xyz - pass_TEXCOORD0;
                                vec3 _2171 = capsuleTo[_2150].xyz - capsuleFrom[_2150].xyz;
                                float _2173 = max(dot(_2171, _2171), 9.9999999392252902907785028219223e-09);
                                float _2174 = dot(_1479, _2171);
                                float _2176 = dot(_2171, _2167);
                                float _2178 = _2173 - (_2174 * _2174);
                                vec3 _2183 = _2167 + (_2171 * clamp((-_2176) / _2173, 0.0, 1.0));
                                if (dot(_2183, _2183) < ((2.25 * capsuleFrom[_2150].w) * capsuleFrom[_2150].w))
                                {
                                    _2224 = 1.0;
                                    break;
                                }
                                float _2199;
                                if (_2178 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2199 = clamp(((dot(_1479, _2167) * _2173) - (_2174 * _2176)) / _2178, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2199 = 0.0;
                                }
                                vec3 _2205 = _2167 + (_2171 * clamp(((_2174 * _2199) - _2176) / _2173, 0.0, 1.0));
                                float _2207 = clamp(dot(_1479, _2205), 0.0, 10000.0);
                                float _2208 = max(_2207, capsuleFrom[_2150].w);
                                float _2212 = length(_2205 - (_1479 * _2207)) / _2208;
                                float _2213 = capsuleFrom[_2150].w / _2208;
                                _2224 = 1.0 - clamp((min(_2212 + _2213, _2108) - max(_2212 - _2213, -_2108)) / (2.0 * _2108), 0.0, 1.0);
                                break;
                            } while(false);
                            _2148 = _2147 * _2224;
                            _2147 = _2148;
                            _2150++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2111 = _2147;
                    int _2114 = _2113 + 1;
                    _2110 = _2111;
                    _2113 = _2114;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2226 = _2064 * _2110;
        }
        else
        {
            _2226 = _2064;
        }
        float _2227 = dot(_1375, _1479);
        vec3 _2230 = normalize(_1479 + _1437);
        vec3 _2231 = cross(_1375, _2230);
        float _2233 = clamp(dot(_1479, _2230), 0.0, 1.0);
        float _2236 = clamp(dot(_1375, _2230), 0.0, 1.0) * _1481;
        float _2240 = _1481 / (dot(_2231, _2231) + (_2236 * _2236));
        float _2303;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2303 = 1.0;
                break;
            }
            vec2 _2280 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2282 = abs(_2280 - vec2(0.5));
            _2303 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2280, 0.0).x, clamp((0.5 - max(_2282.x, _2282.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2307 = _1803 + ((((sunColor * clamp(_2227, 0.0, 1.0)) * (_1466 + (_1474 * min((_2240 * _2240) / (max(_2233 * _2233, 0.100000001490116119384765625) * ((_1481 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1466) * (surfaceGlow.w * clamp(-_2227, 0.0, 1.0)))) * (_2226 * _2303));
    }
    else
    {
        _2307 = _1803;
    }
    vec3 _2309;
    _2309 = _2307;
    vec3 _2310;
    int _2312 = 0;
    for (;;)
    {
        bool _2322;
        if (_2312 < 32)
        {
            _2322 = _2312 < lightCount;
        }
        else
        {
            _2322 = false;
        }
        if (_2322)
        {
            vec3 _2327 = lightPlace[_2312].xyz - pass_TEXCOORD0;
            float _2328 = dot(_2327, _2327);
            float _2331 = lightPlace[_2312].w * lightPlace[_2312].w;
            if (_2328 < _2331)
            {
                int _2343 = int(lightColor[_2312].w) & 3;
                vec3 _2356;
                if (_2343 >= 2)
                {
                    _2356 = _2327 + (lightSide[_2312].xyz * clamp((-dot(_2327, lightSide[_2312].xyz)) / max(dot(lightSide[_2312].xyz, lightSide[_2312].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2356 = _2327;
                }
                float _2357 = dot(_2356, _2356);
                vec3 _2360 = _2356 * inversesqrt(max(_2357, 9.9999999747524270787835121154785e-07));
                float _2361 = _2328 / _2331;
                float _2364 = clamp(1.0 - (_2361 * _2361), 0.0, 1.0);
                float _2370 = (_2364 * _2364) / max(_2357, max(lightAim[_2312].w * lightAim[_2312].w, 0.00999999977648258209228515625));
                float _2394;
                if (_2343 == 1)
                {
                    float _2382 = clamp((dot(-_2360, lightAim[_2312].xyz) - lightSide[_2312].x) * lightSide[_2312].y, 0.0, 1.0);
                    _2394 = _2370 * (_2382 * _2382);
                }
                else
                {
                    float _2393;
                    if (_2343 == 2)
                    {
                        _2393 = _2370 * clamp(-dot(_2360, lightAim[_2312].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2393 = _2370;
                    }
                    _2394 = _2393;
                }
                bvec3 _2403 = bvec3((int(lightColor[_2312].w) & 64) != 0);
                vec3 _2408 = normalize(_2360 + _1437);
                vec3 _2409 = cross(_1375, _2408);
                float _2411 = clamp(dot(_2360, _2408), 0.0, 1.0);
                float _2414 = clamp(dot(_1375, _2408), 0.0, 1.0) * _1481;
                float _2418 = _1481 / (dot(_2409, _2409) + (_2414 * _2414));
                vec3 _2430 = (min(lightColor[_2312].xyz * _2394, vec3(1000.0)) * clamp(dot(_1375, _2360), 0.0, 1.0)) * (vec3(_2403.x ? vec3(0.0).x : _1466.x, _2403.y ? vec3(0.0).y : _1466.y, _2403.z ? vec3(0.0).z : _1466.z) + (_1474 * min((_2418 * _2418) / (max(_2411 * _2411, 0.100000001490116119384765625) * ((_1481 * 4.0) + 2.0)), 64.0)));
                bool _2436;
                if (lightColor[_2312].w >= 128.0)
                {
                    _2436 = any(greaterThan(_2430, vec3(0.0)));
                }
                else
                {
                    _2436 = false;
                }
                vec3 _2565;
                if (_2436)
                {
                    float _2440 = max(length(_2327), 0.001000000047497451305389404296875);
                    vec3 _2442 = _2327 / vec3(_2440);
                    float _2447 = max(max(lightAim[_2312].w, 0.0199999995529651641845703125) / _2440, 0.00200000009499490261077880859375);
                    float _2449;
                    _2449 = 1.0;
                    float _2450;
                    int _2452 = 0;
                    for (;;)
                    {
                        bool _2462;
                        if (_2452 < 16)
                        {
                            _2462 = _2452 < capsuleCount;
                        }
                        else
                        {
                            _2462 = false;
                        }
                        if (_2462)
                        {
                            vec3 _2467 = capsuleBodies[_2452].xyz - pass_TEXCOORD0;
                            vec3 _2471 = _2467 - (_2442 * clamp(dot(_2467, _2442), 0.0, _2440));
                            if (dot(_2471, _2471) > (capsuleParts[_2452].z * capsuleParts[_2452].z))
                            {
                                _2450 = _2449;
                                int _2453 = _2452 + 1;
                                _2449 = _2450;
                                _2452 = _2453;
                                continue;
                            }
                            int _2481 = int(capsuleParts[_2452].x);
                            int _2484 = int(capsuleParts[_2452].y);
                            float _2486;
                            _2486 = _2449;
                            float _2487;
                            int _2489 = _2481;
                            for (;;)
                            {
                                bool _2498;
                                if (_2489 < (_2481 + _2484))
                                {
                                    _2498 = _2489 < 96;
                                }
                                else
                                {
                                    _2498 = false;
                                }
                                if (_2498)
                                {
                                    float _2563;
                                    do
                                    {
                                        vec3 _2506 = capsuleFrom[_2489].xyz - pass_TEXCOORD0;
                                        vec3 _2510 = capsuleTo[_2489].xyz - capsuleFrom[_2489].xyz;
                                        float _2512 = max(dot(_2510, _2510), 9.9999999392252902907785028219223e-09);
                                        float _2513 = dot(_2442, _2510);
                                        float _2515 = dot(_2510, _2506);
                                        float _2517 = _2512 - (_2513 * _2513);
                                        vec3 _2522 = _2506 + (_2510 * clamp((-_2515) / _2512, 0.0, 1.0));
                                        if (dot(_2522, _2522) < ((2.25 * capsuleFrom[_2489].w) * capsuleFrom[_2489].w))
                                        {
                                            _2563 = 1.0;
                                            break;
                                        }
                                        float _2538;
                                        if (_2517 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2538 = clamp(((dot(_2442, _2506) * _2512) - (_2513 * _2515)) / _2517, 0.0, _2440);
                                        }
                                        else
                                        {
                                            _2538 = 0.0;
                                        }
                                        vec3 _2544 = _2506 + (_2510 * clamp(((_2513 * _2538) - _2515) / _2512, 0.0, 1.0));
                                        float _2546 = clamp(dot(_2442, _2544), 0.0, _2440);
                                        float _2547 = max(_2546, capsuleFrom[_2489].w);
                                        float _2551 = length(_2544 - (_2442 * _2546)) / _2547;
                                        float _2552 = capsuleFrom[_2489].w / _2547;
                                        _2563 = 1.0 - clamp((min(_2551 + _2552, _2447) - max(_2551 - _2552, -_2447)) / (2.0 * _2447), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2487 = _2486 * _2563;
                                    _2486 = _2487;
                                    _2489++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _2450 = _2486;
                            int _2453 = _2452 + 1;
                            _2449 = _2450;
                            _2452 = _2453;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2565 = _2430 * _2449;
                }
                else
                {
                    _2565 = _2430;
                }
                _2310 = _2309 + _2565;
            }
            else
            {
                _2310 = _2309;
            }
            _2309 = _2310;
            _2312++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2585;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2578 = texture(texture5, pass_TEXCOORD1).xyz;
        _2585 = surfaceGlow.xyz * (_2578 * ((_2578 * ((_2578 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2585 = surfaceGlow.xyz;
    }
    vec3 _2589 = (_2309 + _2585) * exposure;
    vec3 _2662;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2662 = _2589;
            break;
        }
        vec3 _2597 = pass_TEXCOORD0 - viewPos;
        float _2599 = max(length(_2597), 0.001000000047497451305389404296875);
        float _2601 = dot(_2597, sunDirection) / _2599;
        float _2604 = airAhead * airAhead;
        float _2610 = inversesqrt(max((1.0 + _2604) - ((2.0 * airAhead) * _2601), 9.9999997473787516355514526367188e-05));
        float _2639 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2642 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2643 = _2642 - _2639;
        float _2657;
        if (abs(_2643) > 0.001000000047497451305389404296875)
        {
            _2657 = (exp(-_2639) - exp(-_2642)) / _2643;
        }
        else
        {
            _2657 = exp(-_2639);
        }
        _2662 = mix(((airEven * (1.0 + (_2601 * _2601))) + (airForward * ((((1.0 - _2604) * _2610) * _2610) * _2610))) + airAround, _2589, exp((-airHides) * (_2599 * _2657)));
        break;
    } while(false);
    vec3 _2700;
    if (isUnbounded != 0)
    {
        _2700 = _2662;
    }
    else
    {
        vec3 _2699;
        do
        {
            float _2675 = max(_2662.x, max(_2662.y, _2662.z));
            if (_2675 < 0.7599999904632568359375)
            {
                _2699 = _2662;
                break;
            }
            float _2681 = 1.0 - (0.0576000027358531951904296875 / (_2675 + (-0.519999980926513671875)));
            _2699 = mix(mix(vec3(_2681), (_2662 * _2681) / vec3(_2675), vec3(1.0 / ((0.1500000059604644775390625 * (_2675 - _2681)) + 1.0))), mix(_2662, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2662, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2662)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2700 = _2699;
    }
    bool _2705;
    vec3 _2723;
    do
    {
        _2705 = mistAhead.w <= 0.0;
        if (_2705)
        {
            _2723 = viewPos;
            break;
        }
        vec3 _2710 = pass_TEXCOORD0 - mistEye;
        _2723 = mistEye + (_2710 * min(1.0 / max(dot(_2710, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2795;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2795 = _2700;
            break;
        }
        vec3 _2731 = pass_TEXCOORD0 - _2723;
        float _2736 = sqrt(dot(_2731, _2731) * dot(sunDirection.xz, sunDirection.xz));
        float _2745;
        if (_2736 > 9.9999997473787516355514526367188e-05)
        {
            _2745 = clamp(dot(_2731.xz, sunDirection.xz) / _2736, 0.0, 1.0);
        }
        else
        {
            _2745 = 0.0;
        }
        float _2772 = max((_2723.y - fogFloor) * fogThinning, -4.0);
        float _2775 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2776 = _2775 - _2772;
        float _2790;
        if (abs(_2776) > 0.001000000047497451305389404296875)
        {
            _2790 = (exp(-_2772) - exp(-_2775)) / _2776;
        }
        else
        {
            _2790 = exp(-_2772);
        }
        _2795 = mix(mix(fogColor, fogSunColor, vec3(_2745)) + (fogGlow * pow(clamp(dot(normalize(_2731), sunDirection), 0.0, 1.0), 12.0)), _2700, vec3(exp(((-fogThickness) * length(_2731)) * _2790)));
        break;
    } while(false);
    vec3 _2929;
    do
    {
        if (_2705)
        {
            _2929 = _2795;
            break;
        }
        vec3 _2802 = pass_TEXCOORD0 - mistEye;
        float _2806 = dot(_2802, mistAhead.xyz);
        vec2 _2820 = vec2(0.5) + ((vec2(dot(_2802, mistAcross.xyz), dot(_2802, mistUpward.xyz)) * 0.5) / vec2(max(_2806, 9.9999997473787516355514526367188e-05)));
        float _2828 = sqrt(clamp(_2806 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2831 = floor(_2828 + (-0.5));
        float _2832 = (_2828 - 1.0) - _2831;
        float _2833 = _2831 - 1.0;
        vec4 _2858;
        do
        {
            if (_2833 < 0.0)
            {
                _2858 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2848 = mistTile.xy * 0.5;
            _2858 = textureLod(mistMap, (vec2(_2833 - mistTile.z * trunc(_2833 / mistTile.z), floor(_2833 / mistTile.z)) + clamp(_2820, _2848, vec2(1.0) - _2848)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2859 = 0.5 - _2832;
        float _2865 = min(_2831 + 1.0, mistUpward.w - 1.0);
        vec4 _2890;
        do
        {
            if (_2865 < 0.0)
            {
                _2890 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2880 = mistTile.xy * 0.5;
            _2890 = textureLod(mistMap, (vec2(_2865 - mistTile.z * trunc(_2865 / mistTile.z), floor(_2865 / mistTile.z)) + clamp(_2820, _2880, vec2(1.0) - _2880)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2891 = 0.5 + _2832;
        vec4 _2919;
        do
        {
            if (_2831 < 0.0)
            {
                _2919 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2909 = mistTile.xy * 0.5;
            _2919 = textureLod(mistMap, (vec2(_2831 - mistTile.z * trunc(_2831 / mistTile.z), floor(_2831 / mistTile.z)) + clamp(_2820, _2909, vec2(1.0) - _2909)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2924 = ((_2858 * ((0.5 * _2859) * _2859)) + (_2919 * (0.75 - (_2832 * _2832)))) + (_2890 * ((0.5 * _2891) * _2891));
        _2929 = (_2795 * _2924.w) + _2924.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2929, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
