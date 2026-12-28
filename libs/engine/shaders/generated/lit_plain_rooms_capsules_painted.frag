// Made from lit_plain_rooms_capsules_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 7a1ed1f2efb9a8c8
vec3 _272;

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
    vec3 _308 = normalize(pass_TEXCOORD3);
    vec3 _309 = dFdx(pass_TEXCOORD0);
    vec3 _310 = dFdy(pass_TEXCOORD0);
    vec3 _311 = cross(_309, _310);
    vec3 _318;
    if (dot(_311, _308) < 0.0)
    {
        _318 = -_311;
    }
    else
    {
        _318 = _311;
    }
    vec2 _323 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _324 = _309.xz;
    vec2 _325 = _324 * paintLook.x;
    vec2 _326 = _310.xz;
    vec2 _327 = _326 * paintLook.x;
    float _328 = _308.x;
    float _330 = _308.z;
    bool _332 = abs(_328) > abs(_330);
    vec2 _338;
    if (_332)
    {
        _338 = pass_TEXCOORD0.zy;
    }
    else
    {
        _338 = pass_TEXCOORD0.xy;
    }
    vec2 _339 = _338 * paintLook.x;
    vec2 _345;
    if (_332)
    {
        _345 = _309.zy;
    }
    else
    {
        _345 = _309.xy;
    }
    vec2 _346 = _345 * paintLook.x;
    vec2 _352;
    if (_332)
    {
        _352 = _310.zy;
    }
    else
    {
        _352 = _310.xy;
    }
    vec2 _353 = _352 * paintLook.x;
    float _354 = _308.y;
    float _355 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _354);
    float _356 = 1.0 - _355;
    float _357 = _323.x;
    float _359 = _323.y;
    vec2 _366 = vec2((_357 * 0.800000011920928955078125) - (_359 * 0.60000002384185791015625), (_357 * 0.60000002384185791015625) + (_359 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _367 = _325.x;
    float _369 = _325.y;
    vec2 _376 = vec2((_367 * 0.800000011920928955078125) - (_369 * 0.60000002384185791015625), (_367 * 0.60000002384185791015625) + (_369 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _377 = _327.x;
    float _379 = _327.y;
    vec2 _386 = vec2((_377 * 0.800000011920928955078125) - (_379 * 0.60000002384185791015625), (_377 * 0.60000002384185791015625) + (_379 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _298[5];
    _298[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _298[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _298[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _298[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _298[0] = clamp((((1.0 - _298[1]) - _298[2]) - _298[3]) - _298[4], 0.0, 1.0);
    float _416;
    float _419;
    _416 = paintLayers[3].w;
    _419 = 0.0;
    vec4 _299[5];
    vec3 _300[5];
    vec3 _301[5];
    float _417;
    float _420;
    for (int _421 = 0; _421 < 5; _416 = _417, _419 = _420, _421++)
    {
        _299[_421] = vec4(0.0);
        _300[_421] = vec3(0.0);
        _301[_421] = vec3(1.0);
        if (_298[_421] > 0.0040000001899898052215576171875)
        {
            vec4 _473;
            if (_356 < 1.0)
            {
                vec4 _472;
                do
                {
                    if (_421 == 0)
                    {
                        _472 = textureGrad(texture0, _323, _325, _327);
                        break;
                    }
                    if (_421 == 1)
                    {
                        _472 = textureGrad(texture1, _323, _325, _327);
                        break;
                    }
                    if (_421 == 2)
                    {
                        _472 = textureGrad(texture2, _323, _325, _327);
                        break;
                    }
                    if (_421 == 3)
                    {
                        _472 = textureGrad(texture3, _323, _325, _327);
                        break;
                    }
                    _472 = textureGrad(texture4, _323, _325, _327);
                    break;
                } while(false);
                _473 = _472;
            }
            else
            {
                _473 = vec4(0.0);
            }
            vec4 _513;
            if (_356 > 0.0)
            {
                vec4 _512;
                do
                {
                    if (_421 == 0)
                    {
                        _512 = textureGrad(texture0, _339, _346, _353);
                        break;
                    }
                    if (_421 == 1)
                    {
                        _512 = textureGrad(texture1, _339, _346, _353);
                        break;
                    }
                    if (_421 == 2)
                    {
                        _512 = textureGrad(texture2, _339, _346, _353);
                        break;
                    }
                    if (_421 == 3)
                    {
                        _512 = textureGrad(texture3, _339, _346, _353);
                        break;
                    }
                    _512 = textureGrad(texture4, _339, _346, _353);
                    break;
                } while(false);
                _513 = _512;
            }
            else
            {
                _513 = vec4(0.0);
            }
            _299[_421] = mix(_473, _513, vec4(_356));
            vec4 _550;
            do
            {
                if (_421 == 0)
                {
                    _550 = textureGrad(texture0, _366, _376, _386);
                    break;
                }
                if (_421 == 1)
                {
                    _550 = textureGrad(texture1, _366, _376, _386);
                    break;
                }
                if (_421 == 2)
                {
                    _550 = textureGrad(texture2, _366, _376, _386);
                    break;
                }
                if (_421 == 3)
                {
                    _550 = textureGrad(texture3, _366, _376, _386);
                    break;
                }
                _550 = textureGrad(texture4, _366, _376, _386);
                break;
            } while(false);
            _299[_421].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _550.z));
            vec2 _561 = ((_473.xy * 2.0) - vec2(1.0)) * (_355 * 2.0);
            vec2 _566 = ((_513.xy * 2.0) - vec2(1.0)) * (_356 * 2.0);
            vec3 _579;
            if (_332)
            {
                _579 = vec3(0.0, _566.yx);
            }
            else
            {
                _579 = vec3(_566, 0.0);
            }
            _300[_421] = vec3(_561.x, 0.0, _561.y) + _579;
            float _1307;
            if (_421 == 3)
            {
                float _584 = length(_309);
                float _585 = length(_310);
                float _589 = max(min(_584, _585), max(_584, _585) * 0.300000011920928955078125);
                vec2 _593 = pass_TEXCOORD0.xz - paintSand[0].xy;
                vec2 _617;
                if (paintSand[1].x > 0.0)
                {
                    vec2 _601 = abs(_593 - paintSand[0].zw);
                    _617 = textureLod(texture5, _593 * paintSand[1].x, 0.0).xy * (1.0 - smoothstep(0.85000002384185791015625, 1.0, max(_601.x, _601.y) / paintSand[1].y));
                }
                else
                {
                    _617 = vec2(0.0);
                }
                float _619 = smoothstep(0.0500000007450580596923828125, 0.60000002384185791015625, _617.x);
                float _621 = (1.0 - _619) * _355;
                vec2 _1026;
                float _1027;
                if (_621 > 0.0)
                {
                    vec3 _1018;
                    do
                    {
                        vec2 _630 = pass_TEXCOORD0.xz * 1.0499999523162841796875;
                        vec2 _631 = floor(_630);
                        ivec2 _632 = ivec2(_631);
                        vec2 _633 = _630 - _631;
                        vec2 _637 = (_633 * _633) * (vec2(3.0) - (_633 * 2.0));
                        uint _648 = ((uint(_632.x) * 73856093u) ^ (uint(_632.y) * 19349663u)) ^ 250478373u;
                        uint _651 = (_648 ^ (_648 >> 15u)) * 2246822519u;
                        uint _654 = (_651 ^ (_651 >> 13u)) * 3266489917u;
                        float _659 = float((_654 ^ (_654 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _660 = _632 + ivec2(1, 0);
                        uint _668 = ((uint(_660.x) * 73856093u) ^ (uint(_660.y) * 19349663u)) ^ 250478373u;
                        uint _671 = (_668 ^ (_668 >> 15u)) * 2246822519u;
                        uint _674 = (_671 ^ (_671 >> 13u)) * 3266489917u;
                        float _679 = float((_674 ^ (_674 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _680 = _632 + ivec2(0, 1);
                        uint _688 = ((uint(_680.x) * 73856093u) ^ (uint(_680.y) * 19349663u)) ^ 250478373u;
                        uint _691 = (_688 ^ (_688 >> 15u)) * 2246822519u;
                        uint _694 = (_691 ^ (_691 >> 13u)) * 3266489917u;
                        float _699 = float((_694 ^ (_694 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _702 = _632 + ivec2(1);
                        uint _710 = ((uint(_702.x) * 73856093u) ^ (uint(_702.y) * 19349663u)) ^ 250478373u;
                        uint _713 = (_710 ^ (_710 >> 15u)) * 2246822519u;
                        uint _716 = (_713 ^ (_713 >> 13u)) * 3266489917u;
                        float _722 = ((_659 - _679) - _699) + (float((_716 ^ (_716 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _723 = _679 - _659;
                        float _724 = _699 - _659;
                        float _731 = _637.x;
                        float _734 = _637.y;
                        float _741 = ((((_659 + (_723 * _731)) + (_724 * _734)) + ((_722 * _731) * _734)) * 2.0) - 1.0;
                        vec2 _745 = pass_TEXCOORD0.xz * 3.099999904632568359375;
                        vec2 _746 = floor(_745);
                        ivec2 _747 = ivec2(_746);
                        vec2 _748 = _745 - _746;
                        vec2 _752 = (_748 * _748) * (vec2(3.0) - (_748 * 2.0));
                        uint _763 = ((uint(_747.x) * 73856093u) ^ (uint(_747.y) * 19349663u)) ^ 417463955u;
                        uint _766 = (_763 ^ (_763 >> 15u)) * 2246822519u;
                        uint _769 = (_766 ^ (_766 >> 13u)) * 3266489917u;
                        float _774 = float((_769 ^ (_769 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _775 = _747 + ivec2(1, 0);
                        uint _783 = ((uint(_775.x) * 73856093u) ^ (uint(_775.y) * 19349663u)) ^ 417463955u;
                        uint _786 = (_783 ^ (_783 >> 15u)) * 2246822519u;
                        uint _789 = (_786 ^ (_786 >> 13u)) * 3266489917u;
                        float _794 = float((_789 ^ (_789 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _795 = _747 + ivec2(0, 1);
                        uint _803 = ((uint(_795.x) * 73856093u) ^ (uint(_795.y) * 19349663u)) ^ 417463955u;
                        uint _806 = (_803 ^ (_803 >> 15u)) * 2246822519u;
                        uint _809 = (_806 ^ (_806 >> 13u)) * 3266489917u;
                        float _814 = float((_809 ^ (_809 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _817 = _747 + ivec2(1);
                        uint _825 = ((uint(_817.x) * 73856093u) ^ (uint(_817.y) * 19349663u)) ^ 417463955u;
                        uint _828 = (_825 ^ (_825 >> 15u)) * 2246822519u;
                        uint _831 = (_828 ^ (_828 >> 13u)) * 3266489917u;
                        float _837 = ((_774 - _794) - _814) + (float((_831 ^ (_831 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _838 = _794 - _774;
                        float _839 = _814 - _774;
                        float _846 = _752.x;
                        float _849 = _752.y;
                        float _856 = ((((_774 + (_838 * _846)) + (_839 * _849)) + ((_837 * _846) * _849)) * 2.0) - 1.0;
                        vec2 _872 = ((paintSand[1].zw * vec2(10.5263156890869140625)) + (vec3((((_633 * 6.0) * (vec2(1.0) - _633)) * (vec2(_723, _724) + (_637.yx * _722))) * 2.0, _741).xy * 1.5750000476837158203125)) + (vec3((((_748 * 6.0) * (vec2(1.0) - _748)) * (vec2(_838, _839) + (_752.yx * _837))) * 2.0, _856).xy * 0.99199998378753662109375);
                        float _877 = abs(dot(_872, _324)) + abs(dot(_872, _326));
                        float _879 = 1.0 - smoothstep(0.25, 0.699999988079071044921875, _877);
                        if (_879 <= 0.0)
                        {
                            _1018 = vec3(0.0, 0.0, 0.4000000059604644775390625);
                            break;
                        }
                        vec2 _883 = pass_TEXCOORD0.xz * 0.800000011920928955078125;
                        vec2 _884 = floor(_883);
                        ivec2 _885 = ivec2(_884);
                        vec2 _886 = _883 - _884;
                        vec2 _890 = (_886 * _886) * (vec2(3.0) - (_886 * 2.0));
                        uint _898 = ((uint(_885.x) * 73856093u) ^ (uint(_885.y) * 19349663u)) ^ 584449537u;
                        uint _901 = (_898 ^ (_898 >> 15u)) * 2246822519u;
                        uint _904 = (_901 ^ (_901 >> 13u)) * 3266489917u;
                        float _909 = float((_904 ^ (_904 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _910 = _885 + ivec2(1, 0);
                        uint _918 = ((uint(_910.x) * 73856093u) ^ (uint(_910.y) * 19349663u)) ^ 584449537u;
                        uint _921 = (_918 ^ (_918 >> 15u)) * 2246822519u;
                        uint _924 = (_921 ^ (_921 >> 13u)) * 3266489917u;
                        float _929 = float((_924 ^ (_924 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _930 = _885 + ivec2(0, 1);
                        uint _938 = ((uint(_930.x) * 73856093u) ^ (uint(_930.y) * 19349663u)) ^ 584449537u;
                        uint _941 = (_938 ^ (_938 >> 15u)) * 2246822519u;
                        uint _944 = (_941 ^ (_941 >> 13u)) * 3266489917u;
                        float _949 = float((_944 ^ (_944 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _952 = _885 + ivec2(1);
                        uint _960 = ((uint(_952.x) * 73856093u) ^ (uint(_952.y) * 19349663u)) ^ 584449537u;
                        uint _963 = (_960 ^ (_960 >> 15u)) * 2246822519u;
                        uint _966 = (_963 ^ (_963 >> 13u)) * 3266489917u;
                        float _974 = _890.x;
                        float _978 = _890.y;
                        float _990 = 0.4000000059604644775390625 + (0.60000002384185791015625 * clamp(((((((_909 + ((_929 - _909) * _974)) + ((_949 - _909) * _978)) + (((((_909 - _929) - _949) + (float((_966 ^ (_966 >> 16u)) >> 8u) * 5.9604644775390625e-08)) * _974) * _978)) * 2.0) - 1.0) * 0.89999997615814208984375) + 0.550000011920928955078125, 0.0, 1.0));
                        float _991 = fract(((dot(pass_TEXCOORD0.xz, paintSand[1].zw) * 10.5263156890869140625) + (_741 * 1.5)) + (_856 * 0.319999992847442626953125));
                        float _993 = clamp(_991 * 1.470588207244873046875, 0.0, 1.0);
                        float _998 = max(0.0500000007450580596923828125, _877 * 0.5);
                        float _1001 = smoothstep(0.680000007152557373046875 - _998, 0.680000007152557373046875 + _998, _991);
                        float _1003 = 1.0 - clamp((_991 - 0.680000007152557373046875) * 3.125, 0.0, 1.0);
                        vec2 _1012 = _872 * (((mix(_993 * 2.94117641448974609375, _1003 * (-6.25), _1001) * 0.0089999996125698089599609375) * _990) * _879);
                        _1018 = vec3(_1012, mix(0.4000000059604644775390625, mix(_993 * _993, _1003 * _1003, _1001), _990 * _879));
                        break;
                    } while(false);
                    vec3 _1019 = _1018 * _621;
                    _1026 = _1019.xy;
                    _1027 = 1.0 + ((_1019.z - (0.4000000059604644775390625 * _621)) * 0.119999997317790985107421875);
                }
                else
                {
                    _1026 = vec2(0.0);
                    _1027 = 1.0;
                }
                float _1031 = (_619 * mix(0.25, 1.0, _617.y)) * _354;
                float _1034 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _589 * 33.33333587646484375);
                vec3 _1155;
                if (_1034 > 0.0)
                {
                    vec2 _1039 = pass_TEXCOORD0.xz * vec2(33.33333587646484375);
                    vec2 _1040 = floor(_1039);
                    ivec2 _1041 = ivec2(_1040);
                    vec2 _1042 = _1039 - _1040;
                    vec2 _1046 = (_1042 * _1042) * (vec2(3.0) - (_1042 * 2.0));
                    uint _1057 = ((uint(_1041.x) * 73856093u) ^ (uint(_1041.y) * 19349663u)) ^ 918420701u;
                    uint _1060 = (_1057 ^ (_1057 >> 15u)) * 2246822519u;
                    uint _1063 = (_1060 ^ (_1060 >> 13u)) * 3266489917u;
                    float _1068 = float((_1063 ^ (_1063 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1069 = _1041 + ivec2(1, 0);
                    uint _1077 = ((uint(_1069.x) * 73856093u) ^ (uint(_1069.y) * 19349663u)) ^ 918420701u;
                    uint _1080 = (_1077 ^ (_1077 >> 15u)) * 2246822519u;
                    uint _1083 = (_1080 ^ (_1080 >> 13u)) * 3266489917u;
                    float _1088 = float((_1083 ^ (_1083 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1089 = _1041 + ivec2(0, 1);
                    uint _1097 = ((uint(_1089.x) * 73856093u) ^ (uint(_1089.y) * 19349663u)) ^ 918420701u;
                    uint _1100 = (_1097 ^ (_1097 >> 15u)) * 2246822519u;
                    uint _1103 = (_1100 ^ (_1100 >> 13u)) * 3266489917u;
                    float _1108 = float((_1103 ^ (_1103 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1111 = _1041 + ivec2(1);
                    uint _1119 = ((uint(_1111.x) * 73856093u) ^ (uint(_1111.y) * 19349663u)) ^ 918420701u;
                    uint _1122 = (_1119 ^ (_1119 >> 15u)) * 2246822519u;
                    uint _1125 = (_1122 ^ (_1122 >> 13u)) * 3266489917u;
                    float _1131 = ((_1068 - _1088) - _1108) + (float((_1125 ^ (_1125 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1132 = _1088 - _1068;
                    float _1133 = _1108 - _1068;
                    float _1140 = _1046.x;
                    float _1143 = _1046.y;
                    _1155 = vec3((((_1042 * 6.0) * (vec2(1.0) - _1042)) * (vec2(_1132, _1133) + (_1046.yx * _1131))) * 2.0, ((((_1068 + (_1132 * _1140)) + (_1133 * _1143)) + ((_1131 * _1140) * _1143)) * 2.0) - 1.0) * _1034;
                }
                else
                {
                    _1155 = vec3(0.0);
                }
                float _1162 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _589 * 249.9999847412109375);
                vec3 _1283;
                if (_1162 > 0.0)
                {
                    vec2 _1167 = pass_TEXCOORD0.xz * vec2(249.9999847412109375);
                    vec2 _1168 = floor(_1167);
                    ivec2 _1169 = ivec2(_1168);
                    vec2 _1170 = _1167 - _1168;
                    vec2 _1174 = (_1170 * _1170) * (vec2(3.0) - (_1170 * 2.0));
                    uint _1185 = ((uint(_1169.x) * 73856093u) ^ (uint(_1169.y) * 19349663u)) ^ 1419377447u;
                    uint _1188 = (_1185 ^ (_1185 >> 15u)) * 2246822519u;
                    uint _1191 = (_1188 ^ (_1188 >> 13u)) * 3266489917u;
                    float _1196 = float((_1191 ^ (_1191 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1197 = _1169 + ivec2(1, 0);
                    uint _1205 = ((uint(_1197.x) * 73856093u) ^ (uint(_1197.y) * 19349663u)) ^ 1419377447u;
                    uint _1208 = (_1205 ^ (_1205 >> 15u)) * 2246822519u;
                    uint _1211 = (_1208 ^ (_1208 >> 13u)) * 3266489917u;
                    float _1216 = float((_1211 ^ (_1211 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1217 = _1169 + ivec2(0, 1);
                    uint _1225 = ((uint(_1217.x) * 73856093u) ^ (uint(_1217.y) * 19349663u)) ^ 1419377447u;
                    uint _1228 = (_1225 ^ (_1225 >> 15u)) * 2246822519u;
                    uint _1231 = (_1228 ^ (_1228 >> 13u)) * 3266489917u;
                    float _1236 = float((_1231 ^ (_1231 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1239 = _1169 + ivec2(1);
                    uint _1247 = ((uint(_1239.x) * 73856093u) ^ (uint(_1239.y) * 19349663u)) ^ 1419377447u;
                    uint _1250 = (_1247 ^ (_1247 >> 15u)) * 2246822519u;
                    uint _1253 = (_1250 ^ (_1250 >> 13u)) * 3266489917u;
                    float _1259 = ((_1196 - _1216) - _1236) + (float((_1253 ^ (_1253 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1260 = _1216 - _1196;
                    float _1261 = _1236 - _1196;
                    float _1268 = _1174.x;
                    float _1271 = _1174.y;
                    _1283 = vec3((((_1170 * 6.0) * (vec2(1.0) - _1170)) * (vec2(_1260, _1261) + (_1174.yx * _1259))) * 2.0, ((((_1196 + (_1260 * _1268)) + (_1261 * _1271)) + ((_1259 * _1268) * _1271)) * 2.0) - 1.0) * _1162;
                }
                else
                {
                    _1283 = vec3(0.0);
                }
                vec2 _1286 = (_1026 + (_1155.xy * mix(0.02999999932944774627685546875, 0.119999997317790985107421875, _1031))) + (_1283.xy * 0.100000001490116119384765625);
                float _1297 = smoothstep(0.0500000007450580596923828125, 0.75, _617.y + ((_1155.z * 0.1500000059604644775390625) * _617.y));
                _301[_421] = mix(vec3(1.0), vec3(0.4699999988079071044921875, 0.439999997615814208984375, 0.4199999868869781494140625), vec3(_1297)) * (_1027 + ((_1283.z * 0.0500000007450580596923828125) + (_1155.z * mix(0.014999999664723873138427734375, 0.0500000007450580596923828125, _1031))));
                _300[_421] += vec3(_1286.x, 0.0, _1286.y);
                _1307 = mix(paintLayers[3].w, 0.62000000476837158203125, _1297);
            }
            else
            {
                _1307 = _416;
            }
            _417 = _1307;
            _420 = max(_419, _299[_421].w + (_298[_421] * 1.60000002384185791015625));
        }
        else
        {
            _417 = _416;
            _420 = _419;
        }
    }
    vec2 _1315;
    vec3 _1318;
    vec3 _1320;
    float _1322;
    _1315 = vec2(0.0);
    _1318 = vec3(0.0);
    _1320 = vec3(0.0);
    _1322 = 0.0;
    vec2 _1316;
    vec3 _1319;
    vec3 _1321;
    float _1323;
    for (int _1324 = 0; _1324 < 5; _1315 = _1316, _1318 = _1319, _1320 = _1321, _1322 = _1323, _1324++)
    {
        float _1343;
        if (_298[_1324] > 0.0040000001899898052215576171875)
        {
            _1343 = max(((_299[_1324].w + (_298[_1324] * 1.60000002384185791015625)) - _419) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _1343 = 0.0;
        }
        _1319 = _1318 + ((paintLayers[_1324].xyz * _301[_1324]) * ((_299[_1324].z * 2.0) * _1343));
        _1321 = _1320 + (_300[_1324] * _1343);
        float _1364;
        if (_1324 == 3)
        {
            _1364 = _416;
        }
        else
        {
            _1364 = paintLayers[_1324].w;
        }
        _1316 = _1315 + (vec2(_1364, _299[_1324].w) * _1343);
        _1323 = _1322 + _1343;
    }
    float _1369 = max(_1322, 9.9999997473787516355514526367188e-05);
    float _1372 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _1373 = vec3(_1369);
    float _1375 = 1.0 - _1372;
    vec3 _1378 = normalize(_308 - ((_1320 / _1373) * _1375));
    float _1396;
    if (_298[0] > 0.0040000001899898052215576171875)
    {
        _1396 = 0.5 + _299[0].z;
    }
    else
    {
        _1396 = 1.0;
    }
    vec3 _1398;
    _1398 = vec3(0.0);
    for (int _1401 = 0; _1401 < 5; )
    {
        _1398 += (max((pow(max(paintLayers[_1401].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _298[_1401]);
        _1401++;
        continue;
    }
    vec3 _1426 = clamp((pass_TEXCOORD2.xyz - (_1398 * _1375)) / vec3(max(_1372, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _1434 = mix(_1318 / _1373, (_1426 * ((_1426 * ((_1426 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _1396, vec3(_1372));
    vec3 _1440 = normalize(viewPos - pass_TEXCOORD0);
    float _1453;
    if ((surfaceMaps & 1) != 0)
    {
        _1453 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _1453 = surfaceNumbers.x;
    }
    float _1454 = clamp(mix(_1315.x / _1369, 1.0, _1372), 0.07999999821186065673828125, 1.0);
    vec3 _1455 = dFdx(_1378);
    vec3 _1456 = dFdy(_1378);
    float _1461 = _1454 * _1454;
    float _1467 = sqrt(sqrt(clamp((_1461 * _1461) + min(0.25 * (dot(_1455, _1455) + dot(_1456, _1456)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1469 = _1434 * (1.0 - _1453);
    vec3 _1477 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1434, vec3(_1453)) * _1375;
    vec3 _1482 = normalize(sunDirection);
    float _1483 = _1467 * _1467;
    float _1484 = max(_1483, 0.02999999932944774627685546875);
    vec3 _1485 = _1378 * _1378;
    float _1491 = _1485.x;
    float _1498 = _1485.y;
    float _1506 = _1485.z;
    vec3 _1509 = (((ambientCube[int(_1378.x < 0.0)] * _1491) + (ambientCube[(_1378.y < 0.0) ? 3 : 2] * _1498)) + (ambientCube[(_1378.z < 0.0) ? 5 : 4] * _1506)).xyz;
    float _1554;
    vec3 _1555;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1518 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1523 = _308 * _308;
        vec3 _1548 = ((_1518 * _1518) * bakedRange) * clamp(_1509 / max((((ambientCube[int(_328 < 0.0)] * _1523.x) + (ambientCube[(_354 < 0.0) ? 3 : 2] * _1523.y)) + (ambientCube[(_330 < 0.0) ? 5 : 4] * _1523.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1554 = clamp(dot(_1548, vec3(0.333000004291534423828125)) / max(dot(_1509, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1555 = _1548;
    }
    else
    {
        _1554 = 1.0;
        _1555 = _1509;
    }
    vec3 _1564 = -_1378;
    vec3 _1585 = (((ambientCube[int(_1564.x < 0.0)] * _1491) + (ambientCube[(_1564.y < 0.0) ? 3 : 2] * _1498)) + (ambientCube[(_1564.z < 0.0) ? 5 : 4] * _1506)).xyz;
    vec3 _1592 = reflect(-_1440, _1378);
    vec4 _1594 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1467) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1595 = _1594.x;
    vec2 _1605 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1595 * _1595, exp2((-9.27999973297119140625) * max(dot(_1378, _1440), 0.001000000047497451305389404296875))) * _1595) + _1594.y)) + _1594.zw;
    float _1616;
    _1616 = 0.0;
    float _1617;
    int _1619 = 0;
    for (;;)
    {
        bool _1629;
        if (_1619 < 16)
        {
            _1629 = _1619 < capsuleCount;
        }
        else
        {
            _1629 = false;
        }
        if (_1629)
        {
            vec3 _1634 = capsuleBodies[_1619].xyz - pass_TEXCOORD0;
            if (dot(_1634, _1634) > (capsuleBodies[_1619].w * capsuleBodies[_1619].w))
            {
                _1617 = _1616;
                int _1620 = _1619 + 1;
                _1616 = _1617;
                _1619 = _1620;
                continue;
            }
            int _1644 = int(capsuleParts[_1619].x);
            int _1647 = int(capsuleParts[_1619].y);
            float _1649;
            _1649 = _1616;
            float _1650;
            int _1652 = _1644;
            for (;;)
            {
                bool _1661;
                if (_1652 < (_1644 + _1647))
                {
                    _1661 = _1652 < 96;
                }
                else
                {
                    _1661 = false;
                }
                if (_1661)
                {
                    vec3 _1671 = ((capsuleFrom[_1652].xyz + capsuleTo[_1652].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1671, _1671) < (capsuleTo[_1652].w * capsuleTo[_1652].w))
                    {
                        vec3 _1680 = capsuleFrom[_1652].xyz - pass_TEXCOORD0;
                        vec3 _1681 = capsuleTo[_1652].xyz - pass_TEXCOORD0;
                        vec3 _1682 = _1681 - _1680;
                        float _1684 = max(dot(_1682, _1682), 9.9999999392252902907785028219223e-09);
                        float _1687 = (-dot(_1680, _1682)) / _1684;
                        vec3 _1690 = _1680 + (_1682 * clamp(_1687, 0.0, 1.0));
                        float _1692 = max(length(_1690), capsuleFrom[_1652].w);
                        float _1697 = inversesqrt(_1684);
                        vec3 _1698 = _1682 * _1697;
                        float _1700 = max(length(_1680), capsuleFrom[_1652].w);
                        float _1702 = max(length(_1681), capsuleFrom[_1652].w);
                        float _1728 = capsuleTo[_1652].w - ((0.5 * _1684) * _1697);
                        _1650 = _1649 + ((clamp((((dot(_1378, _1680) / _1700) + (dot(_1378, _1681) / _1702)) + ((2.0 * dot(_1378, _1690)) / _1692)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1692) * _1692) / max(_1728 * _1728, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1652].w * capsuleFrom[_1652].w) / (_1692 * _1692)) + (((0.6366198062896728515625 * capsuleFrom[_1652].w) / max(length(_1680 + (_1682 * _1687)), capsuleFrom[_1652].w)) * abs((dot(_1681, _1698) / _1702) - (dot(_1680, _1698) / _1700)))));
                    }
                    else
                    {
                        _1650 = _1649;
                    }
                    _1649 = _1650;
                    _1652++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1617 = _1649;
            int _1620 = _1619 + 1;
            _1616 = _1617;
            _1619 = _1620;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1742 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _1315.y / _1369)), 1.0, _1372) * exp(-_1616);
    vec3 _1941;
    do
    {
        vec3 _1888;
        bool _1889;
        int _1747 = 0;
        for (;;)
        {
            bool _1758;
            if (_1747 < 4)
            {
                _1758 = _1747 < roomCount;
            }
            else
            {
                _1758 = false;
            }
            if (_1758)
            {
                bool _1774;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1747].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1774 = all(lessThan(pass_TEXCOORD0, roomHigh[_1747].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1774 = false;
                }
                if (_1774)
                {
                    float _1781 = _1592.x;
                    float _1788;
                    if (_1781 < 0.0)
                    {
                        _1788 = min(_1781, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1788 = max(_1781, 9.9999997473787516355514526367188e-06);
                    }
                    float _1789 = _1592.y;
                    float _1796;
                    if (_1789 < 0.0)
                    {
                        _1796 = min(_1789, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1796 = max(_1789, 9.9999997473787516355514526367188e-06);
                    }
                    float _1797 = _1592.z;
                    float _1804;
                    if (_1797 < 0.0)
                    {
                        _1804 = min(_1797, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1804 = max(_1797, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1805 = vec3(_1788, _1796, _1804);
                    vec3 _1813 = max((roomLow[_1747].xyz - pass_TEXCOORD0) / _1805, (roomHigh[_1747].xyz - pass_TEXCOORD0) / _1805);
                    vec3 _1826 = normalize((pass_TEXCOORD0 + (_1805 * max(min(_1813.x, min(_1813.y, _1813.z)), 0.0))) - roomPlace[_1747].xyz);
                    float _1830 = exp2(-floor((clamp((_1467 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1836 = reflectionSize * _1830;
                    vec3 _1846 = _1826 / vec3((abs(_1826.x) + abs(_1826.y)) + abs(_1826.z));
                    vec2 _1864;
                    if (_1846.y >= 0.0)
                    {
                        _1864 = _1846.xz;
                    }
                    else
                    {
                        _1864 = (vec2(1.0) - abs(_1846.zx)) * vec2((_1846.x < 0.0) ? (-1.0) : 1.0, (_1846.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1888 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1830), float(_1747)) + ((((((_1864 * 0.5) + vec2(0.5)) * (_1836 - 2.0)) + vec2(1.0)) / vec2(_1836)) * _1830)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1554, clamp(_1467 * 2.0, 0.0, 1.0));
                    _1889 = true;
                    break;
                }
                _1747++;
                continue;
            }
            else
            {
                _1888 = _272;
                _1889 = false;
                break;
            }
        }
        if (_1889)
        {
            _1941 = _1888;
            break;
        }
        vec3 _1939;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1898 = _1592 * _1592;
                _1939 = (((ambientCube[int(_1592.x < 0.0)] * _1898.x) + (ambientCube[(_1592.y < 0.0) ? 3 : 2] * _1898.y)) + (ambientCube[(_1592.z < 0.0) ? 5 : 4] * _1898.z)).xyz;
                break;
            }
            float _1927 = _1592.y;
            _1939 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1927, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1483, 0.0199999995529651641845703125 + _1483, _1927)));
            break;
        } while(false);
        _1941 = _1939 * _1554;
        break;
    } while(false);
    vec3 _1944 = ((((_1555 * (1.0 + (surfaceMoreSky + (_1372 * paintLook.z)))) + (_1585 * (_1372 * paintLook.w))) * _1469) + (_1941 * ((_1477 * _1605.x) + vec3(_1605.y * clamp(50.0 * _1477.y, 0.0, 1.0))))) * _1742;
    vec3 _1954;
    if (surfaceGlow.w > 0.0)
    {
        _1954 = _1944 + (((_1585 * surfaceGlow.w) * _1469) * _1742);
    }
    else
    {
        _1954 = _1944;
    }
    vec3 _2458;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1969;
        int _1973;
        float _2203;
        do
        {
            _1969 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1970 = dFdx(_1969);
            vec3 _1971 = dFdy(_1969);
            _1973 = shadowsEnabled;
            if (_1973 == 0)
            {
                _2203 = 0.0;
                break;
            }
            float _1977 = dot(_308, _1482);
            if (_1977 <= 0.0)
            {
                _2203 = 1.0;
                break;
            }
            if (_1969.z > 1.0)
            {
                _2203 = 0.0;
                break;
            }
            float _1988 = 1.0 - (32.0 * shadowTexel);
            vec2 _1992 = _1969.xy - vec2(0.5);
            vec2 _1997 = abs((_1992 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _2001 = max(_1997.x, _1997.y) * 2.0;
            bool _2008;
            if (_2001 >= _1988)
            {
                _2008 = shadowCount > 1;
            }
            else
            {
                _2008 = false;
            }
            int _2009 = int(_2008);
            bool _2010 = false;
            bool _2011 = true;
            float _2027;
            if (!_2008)
            {
                _2027 = _2001;
            }
            else
            {
                vec2 _2022 = abs((_1992 * shadowAreas[1].x) + shadowAreas[1].yz);
                _2027 = max(_2022.x, _2022.y) * 2.0;
            }
            if (_2027 >= _1988)
            {
                _2203 = 0.0;
                break;
            }
            float _2035 = sqrt(1.0 - min(_1977 * _1977, 1.0)) / _1977;
            float _2036 = _1970.x;
            float _2037 = _1971.y;
            float _2039 = _1970.y;
            float _2040 = _1971.x;
            float _2043 = _1970.z;
            float _2045 = _1971.z;
            vec3 _2078 = vec3(_1970.xy * shadowAreas[_2009].x, _2043);
            vec3 _2083 = vec3(_1971.xy * shadowAreas[_2009].x, _2045);
            int _2086 = 0;
            int _2087 = 0;
            float _2093 = shadowTexel * 0.75;
            float _2094 = _1969.z - ((shadowTexelDepth / shadowAreas[_2009].x) * (1.0 + (2.5 * min(max(_2035, min(((length(vec2((_2043 * _2037) - (_2039 * _2045), (_2036 * _2045) - (_2043 * _2040))) / max(abs((_2036 * _2037) - (_2039 * _2040)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_2035 * 1.5) + 1.0)), 5.0))));
            vec2 _2100 = abs(_2078.xy) + abs(_2083.xy);
            float _2104 = max(max(_2100.x, _2100.y), 1.0000000116860974230803549289703e-07);
            float _2107 = min(1.0, (10.0 * shadowTexel) / _2104);
            float _2108 = 0.560000002384185791015625 * _2107;
            vec3 _2109 = _2078 * _2108;
            float _2110 = 0.189999997615814208984375 * _2107;
            vec3 _2111 = _2078 * _2110;
            vec3 _2112 = _2083 * _2108;
            vec3 _2113 = _2083 * _2110;
            float _2115 = shadowTexel * (-0.75);
            vec3 _2117 = (_2111 + _2112) + vec3(_2115, _2115, 0.0);
            vec2 _2121 = vec2(float(_2009 - 2 * (_2009 / 2)), 0.0) + vec3(((_1992 * shadowAreas[_2009].x) + vec2(0.5)) + shadowAreas[_2009].yz, _2094).xy;
            vec3 _2134 = (_2109 - _2113) + vec3(_2093, _2115, 0.0);
            vec3 _2148 = (_2113 - _2109) + vec3(_2115, _2093, 0.0);
            vec3 _2162 = (vec3(_2093, _2093, 0.0) - _2111) - _2112;
            float _2175 = 2.5 * shadowTexel;
            float _2186 = clamp(((((((textureLod(shadowMap, vec3((_2121 + _2117.xy) * shadowSpace, _2094 + min(_2117.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2121 + _2134.xy) * shadowSpace, _2094 + min(_2134.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2121 + _2148.xy) * shadowSpace, _2094 + min(_2148.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2121 + _2162.xy) * shadowSpace, _2094 + min(_2162.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2175 / clamp(1.5 * _2104, shadowTexel * 0.3125, _2175), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _2187 = 2;
            int _2188 = 1;
            float _2202;
            if ((_2008 ? 2 : 1) < shadowCount)
            {
                _2202 = 1.0 - _2186;
            }
            else
            {
                _2202 = (1.0 - _2186) * clamp((_1988 - _2027) * 8.3333339691162109375, 0.0, 1.0);
            }
            _2203 = _2202;
            break;
        } while(false);
        float _2208 = max(min(0.20000000298023223876953125, _1482.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _2215 = (1.0 - _2203) * (smoothstep(0.0, _2208, dot(_308, _1482)) * smoothstep(0.0, _2208 * 0.5, dot(normalize(_318), _1482)));
        bool _2222;
        if (_1973 != 0)
        {
            _2222 = shadowCount == 0;
        }
        else
        {
            _2222 = true;
        }
        bool _2228;
        if (!_2222)
        {
            _2228 = _1969.z > 1.0;
        }
        else
        {
            _2228 = true;
        }
        bool _2253;
        if (!_2228)
        {
            int _2234 = shadowCount - 1;
            vec2 _2243 = abs(((_1969.xy - vec2(0.5)) * shadowAreas[_2234].x) + shadowAreas[_2234].yz);
            _2253 = (max(_2243.x, _2243.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _2253 = true;
        }
        float _2377;
        if (_2253)
        {
            float _2259 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2261;
            _2261 = 1.0;
            float _2262;
            int _2264 = 0;
            for (;;)
            {
                bool _2274;
                if (_2264 < 16)
                {
                    _2274 = _2264 < capsuleCount;
                }
                else
                {
                    _2274 = false;
                }
                if (_2274)
                {
                    vec3 _2279 = capsuleBodies[_2264].xyz - pass_TEXCOORD0;
                    vec3 _2283 = _2279 - (_1482 * clamp(dot(_2279, _1482), 0.0, 10000.0));
                    if (dot(_2283, _2283) > (capsuleParts[_2264].z * capsuleParts[_2264].z))
                    {
                        _2262 = _2261;
                        int _2265 = _2264 + 1;
                        _2261 = _2262;
                        _2264 = _2265;
                        continue;
                    }
                    int _2293 = int(capsuleParts[_2264].x);
                    int _2296 = int(capsuleParts[_2264].y);
                    float _2298;
                    _2298 = _2261;
                    float _2299;
                    int _2301 = _2293;
                    for (;;)
                    {
                        bool _2310;
                        if (_2301 < (_2293 + _2296))
                        {
                            _2310 = _2301 < 96;
                        }
                        else
                        {
                            _2310 = false;
                        }
                        if (_2310)
                        {
                            float _2375;
                            do
                            {
                                vec3 _2318 = capsuleFrom[_2301].xyz - pass_TEXCOORD0;
                                vec3 _2322 = capsuleTo[_2301].xyz - capsuleFrom[_2301].xyz;
                                float _2324 = max(dot(_2322, _2322), 9.9999999392252902907785028219223e-09);
                                float _2325 = dot(_1482, _2322);
                                float _2327 = dot(_2322, _2318);
                                float _2329 = _2324 - (_2325 * _2325);
                                vec3 _2334 = _2318 + (_2322 * clamp((-_2327) / _2324, 0.0, 1.0));
                                if (dot(_2334, _2334) < ((2.25 * capsuleFrom[_2301].w) * capsuleFrom[_2301].w))
                                {
                                    _2375 = 1.0;
                                    break;
                                }
                                float _2350;
                                if (_2329 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2350 = clamp(((dot(_1482, _2318) * _2324) - (_2325 * _2327)) / _2329, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2350 = 0.0;
                                }
                                vec3 _2356 = _2318 + (_2322 * clamp(((_2325 * _2350) - _2327) / _2324, 0.0, 1.0));
                                float _2358 = clamp(dot(_1482, _2356), 0.0, 10000.0);
                                float _2359 = max(_2358, capsuleFrom[_2301].w);
                                float _2363 = length(_2356 - (_1482 * _2358)) / _2359;
                                float _2364 = capsuleFrom[_2301].w / _2359;
                                _2375 = 1.0 - clamp((min(_2363 + _2364, _2259) - max(_2363 - _2364, -_2259)) / (2.0 * _2259), 0.0, 1.0);
                                break;
                            } while(false);
                            _2299 = _2298 * _2375;
                            _2298 = _2299;
                            _2301++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2262 = _2298;
                    int _2265 = _2264 + 1;
                    _2261 = _2262;
                    _2264 = _2265;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2377 = _2215 * _2261;
        }
        else
        {
            _2377 = _2215;
        }
        float _2378 = dot(_1378, _1482);
        vec3 _2381 = normalize(_1482 + _1440);
        vec3 _2382 = cross(_1378, _2381);
        float _2384 = clamp(dot(_1482, _2381), 0.0, 1.0);
        float _2387 = clamp(dot(_1378, _2381), 0.0, 1.0) * _1484;
        float _2391 = _1484 / (dot(_2382, _2382) + (_2387 * _2387));
        float _2454;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2454 = 1.0;
                break;
            }
            vec2 _2431 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2433 = abs(_2431 - vec2(0.5));
            _2454 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2431, 0.0).x, clamp((0.5 - max(_2433.x, _2433.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2458 = _1954 + ((((sunColor * clamp(_2378, 0.0, 1.0)) * (_1469 + (_1477 * min((_2391 * _2391) / (max(_2384 * _2384, 0.100000001490116119384765625) * ((_1484 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1469) * (surfaceGlow.w * clamp(-_2378, 0.0, 1.0)))) * (_2377 * _2454));
    }
    else
    {
        _2458 = _1954;
    }
    vec3 _2460;
    _2460 = _2458;
    vec3 _2461;
    int _2463 = 0;
    for (;;)
    {
        bool _2473;
        if (_2463 < 32)
        {
            _2473 = _2463 < lightCount;
        }
        else
        {
            _2473 = false;
        }
        if (_2473)
        {
            vec3 _2478 = lightPlace[_2463].xyz - pass_TEXCOORD0;
            float _2479 = dot(_2478, _2478);
            float _2482 = lightPlace[_2463].w * lightPlace[_2463].w;
            if (_2479 < _2482)
            {
                int _2494 = int(lightColor[_2463].w) & 3;
                vec3 _2507;
                if (_2494 >= 2)
                {
                    _2507 = _2478 + (lightSide[_2463].xyz * clamp((-dot(_2478, lightSide[_2463].xyz)) / max(dot(lightSide[_2463].xyz, lightSide[_2463].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2507 = _2478;
                }
                float _2508 = dot(_2507, _2507);
                vec3 _2511 = _2507 * inversesqrt(max(_2508, 9.9999999747524270787835121154785e-07));
                float _2512 = _2479 / _2482;
                float _2515 = clamp(1.0 - (_2512 * _2512), 0.0, 1.0);
                float _2521 = (_2515 * _2515) / max(_2508, max(lightAim[_2463].w * lightAim[_2463].w, 0.00999999977648258209228515625));
                float _2545;
                if (_2494 == 1)
                {
                    float _2533 = clamp((dot(-_2511, lightAim[_2463].xyz) - lightSide[_2463].x) * lightSide[_2463].y, 0.0, 1.0);
                    _2545 = _2521 * (_2533 * _2533);
                }
                else
                {
                    float _2544;
                    if (_2494 == 2)
                    {
                        _2544 = _2521 * clamp(-dot(_2511, lightAim[_2463].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2544 = _2521;
                    }
                    _2545 = _2544;
                }
                bvec3 _2554 = bvec3((int(lightColor[_2463].w) & 64) != 0);
                vec3 _2559 = normalize(_2511 + _1440);
                vec3 _2560 = cross(_1378, _2559);
                float _2562 = clamp(dot(_2511, _2559), 0.0, 1.0);
                float _2565 = clamp(dot(_1378, _2559), 0.0, 1.0) * _1484;
                float _2569 = _1484 / (dot(_2560, _2560) + (_2565 * _2565));
                vec3 _2581 = (min(lightColor[_2463].xyz * _2545, vec3(1000.0)) * clamp(dot(_1378, _2511), 0.0, 1.0)) * (vec3(_2554.x ? vec3(0.0).x : _1469.x, _2554.y ? vec3(0.0).y : _1469.y, _2554.z ? vec3(0.0).z : _1469.z) + (_1477 * min((_2569 * _2569) / (max(_2562 * _2562, 0.100000001490116119384765625) * ((_1484 * 4.0) + 2.0)), 64.0)));
                bool _2587;
                if (lightColor[_2463].w >= 128.0)
                {
                    _2587 = any(greaterThan(_2581, vec3(0.0)));
                }
                else
                {
                    _2587 = false;
                }
                vec3 _2716;
                if (_2587)
                {
                    float _2591 = max(length(_2478), 0.001000000047497451305389404296875);
                    vec3 _2593 = _2478 / vec3(_2591);
                    float _2598 = max(max(lightAim[_2463].w, 0.0199999995529651641845703125) / _2591, 0.00200000009499490261077880859375);
                    float _2600;
                    _2600 = 1.0;
                    float _2601;
                    int _2603 = 0;
                    for (;;)
                    {
                        bool _2613;
                        if (_2603 < 16)
                        {
                            _2613 = _2603 < capsuleCount;
                        }
                        else
                        {
                            _2613 = false;
                        }
                        if (_2613)
                        {
                            vec3 _2618 = capsuleBodies[_2603].xyz - pass_TEXCOORD0;
                            vec3 _2622 = _2618 - (_2593 * clamp(dot(_2618, _2593), 0.0, _2591));
                            if (dot(_2622, _2622) > (capsuleParts[_2603].z * capsuleParts[_2603].z))
                            {
                                _2601 = _2600;
                                int _2604 = _2603 + 1;
                                _2600 = _2601;
                                _2603 = _2604;
                                continue;
                            }
                            int _2632 = int(capsuleParts[_2603].x);
                            int _2635 = int(capsuleParts[_2603].y);
                            float _2637;
                            _2637 = _2600;
                            float _2638;
                            int _2640 = _2632;
                            for (;;)
                            {
                                bool _2649;
                                if (_2640 < (_2632 + _2635))
                                {
                                    _2649 = _2640 < 96;
                                }
                                else
                                {
                                    _2649 = false;
                                }
                                if (_2649)
                                {
                                    float _2714;
                                    do
                                    {
                                        vec3 _2657 = capsuleFrom[_2640].xyz - pass_TEXCOORD0;
                                        vec3 _2661 = capsuleTo[_2640].xyz - capsuleFrom[_2640].xyz;
                                        float _2663 = max(dot(_2661, _2661), 9.9999999392252902907785028219223e-09);
                                        float _2664 = dot(_2593, _2661);
                                        float _2666 = dot(_2661, _2657);
                                        float _2668 = _2663 - (_2664 * _2664);
                                        vec3 _2673 = _2657 + (_2661 * clamp((-_2666) / _2663, 0.0, 1.0));
                                        if (dot(_2673, _2673) < ((2.25 * capsuleFrom[_2640].w) * capsuleFrom[_2640].w))
                                        {
                                            _2714 = 1.0;
                                            break;
                                        }
                                        float _2689;
                                        if (_2668 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2689 = clamp(((dot(_2593, _2657) * _2663) - (_2664 * _2666)) / _2668, 0.0, _2591);
                                        }
                                        else
                                        {
                                            _2689 = 0.0;
                                        }
                                        vec3 _2695 = _2657 + (_2661 * clamp(((_2664 * _2689) - _2666) / _2663, 0.0, 1.0));
                                        float _2697 = clamp(dot(_2593, _2695), 0.0, _2591);
                                        float _2698 = max(_2697, capsuleFrom[_2640].w);
                                        float _2702 = length(_2695 - (_2593 * _2697)) / _2698;
                                        float _2703 = capsuleFrom[_2640].w / _2698;
                                        _2714 = 1.0 - clamp((min(_2702 + _2703, _2598) - max(_2702 - _2703, -_2598)) / (2.0 * _2598), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2638 = _2637 * _2714;
                                    _2637 = _2638;
                                    _2640++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _2601 = _2637;
                            int _2604 = _2603 + 1;
                            _2600 = _2601;
                            _2603 = _2604;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2716 = _2581 * _2600;
                }
                else
                {
                    _2716 = _2581;
                }
                _2461 = _2460 + _2716;
            }
            else
            {
                _2461 = _2460;
            }
            _2460 = _2461;
            _2463++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2736;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2729 = texture(texture5, pass_TEXCOORD1).xyz;
        _2736 = surfaceGlow.xyz * (_2729 * ((_2729 * ((_2729 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2736 = surfaceGlow.xyz;
    }
    vec3 _2740 = (_2460 + _2736) * exposure;
    vec3 _2813;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2813 = _2740;
            break;
        }
        vec3 _2748 = pass_TEXCOORD0 - viewPos;
        float _2750 = max(length(_2748), 0.001000000047497451305389404296875);
        float _2752 = dot(_2748, sunDirection) / _2750;
        float _2755 = airAhead * airAhead;
        float _2761 = inversesqrt(max((1.0 + _2755) - ((2.0 * airAhead) * _2752), 9.9999997473787516355514526367188e-05));
        float _2790 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2793 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2794 = _2793 - _2790;
        float _2808;
        if (abs(_2794) > 0.001000000047497451305389404296875)
        {
            _2808 = (exp(-_2790) - exp(-_2793)) / _2794;
        }
        else
        {
            _2808 = exp(-_2790);
        }
        _2813 = mix(((airEven * (1.0 + (_2752 * _2752))) + (airForward * ((((1.0 - _2755) * _2761) * _2761) * _2761))) + airAround, _2740, exp((-airHides) * (_2750 * _2808)));
        break;
    } while(false);
    vec3 _2851;
    if (isUnbounded != 0)
    {
        _2851 = _2813;
    }
    else
    {
        vec3 _2850;
        do
        {
            float _2826 = max(_2813.x, max(_2813.y, _2813.z));
            if (_2826 < 0.7599999904632568359375)
            {
                _2850 = _2813;
                break;
            }
            float _2832 = 1.0 - (0.0576000027358531951904296875 / (_2826 + (-0.519999980926513671875)));
            _2850 = mix(mix(vec3(_2832), (_2813 * _2832) / vec3(_2826), vec3(1.0 / ((0.1500000059604644775390625 * (_2826 - _2832)) + 1.0))), mix(_2813, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2813, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2813)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2851 = _2850;
    }
    vec3 _2923;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2923 = _2851;
            break;
        }
        vec3 _2859 = pass_TEXCOORD0 - viewPos;
        float _2864 = sqrt(dot(_2859, _2859) * dot(sunDirection.xz, sunDirection.xz));
        float _2873;
        if (_2864 > 9.9999997473787516355514526367188e-05)
        {
            _2873 = clamp(dot(_2859.xz, sunDirection.xz) / _2864, 0.0, 1.0);
        }
        else
        {
            _2873 = 0.0;
        }
        float _2900 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2903 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2904 = _2903 - _2900;
        float _2918;
        if (abs(_2904) > 0.001000000047497451305389404296875)
        {
            _2918 = (exp(-_2900) - exp(-_2903)) / _2904;
        }
        else
        {
            _2918 = exp(-_2900);
        }
        _2923 = mix(mix(fogColor, fogSunColor, vec3(_2873)) + (fogGlow * pow(clamp(dot(normalize(_2859), sunDirection), 0.0, 1.0), 12.0)), _2851, vec3(exp(((-fogThickness) * length(_2859)) * _2918)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2923, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
