// Made from lit_plain_rooms_capsules_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. c50bdce3fd3b5825
vec3 _273;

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
    vec3 _309 = normalize(pass_TEXCOORD3);
    vec3 _310 = dFdx(pass_TEXCOORD0);
    vec3 _311 = dFdy(pass_TEXCOORD0);
    vec3 _312 = cross(_310, _311);
    vec3 _319;
    if (dot(_312, _309) < 0.0)
    {
        _319 = -_312;
    }
    else
    {
        _319 = _312;
    }
    vec2 _324 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _325 = _310.xz;
    vec2 _326 = _325 * paintLook.x;
    vec2 _327 = _311.xz;
    vec2 _328 = _327 * paintLook.x;
    float _329 = _309.x;
    float _331 = _309.z;
    bool _333 = abs(_329) > abs(_331);
    vec2 _339;
    if (_333)
    {
        _339 = pass_TEXCOORD0.zy;
    }
    else
    {
        _339 = pass_TEXCOORD0.xy;
    }
    vec2 _340 = _339 * paintLook.x;
    vec2 _346;
    if (_333)
    {
        _346 = _310.zy;
    }
    else
    {
        _346 = _310.xy;
    }
    vec2 _347 = _346 * paintLook.x;
    vec2 _353;
    if (_333)
    {
        _353 = _311.zy;
    }
    else
    {
        _353 = _311.xy;
    }
    vec2 _354 = _353 * paintLook.x;
    float _355 = _309.y;
    float _356 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _355);
    float _357 = 1.0 - _356;
    float _358 = _324.x;
    float _360 = _324.y;
    vec2 _367 = vec2((_358 * 0.800000011920928955078125) - (_360 * 0.60000002384185791015625), (_358 * 0.60000002384185791015625) + (_360 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _368 = _326.x;
    float _370 = _326.y;
    vec2 _377 = vec2((_368 * 0.800000011920928955078125) - (_370 * 0.60000002384185791015625), (_368 * 0.60000002384185791015625) + (_370 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _378 = _328.x;
    float _380 = _328.y;
    vec2 _387 = vec2((_378 * 0.800000011920928955078125) - (_380 * 0.60000002384185791015625), (_378 * 0.60000002384185791015625) + (_380 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _299[5];
    _299[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _299[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _299[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _299[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _299[0] = clamp((((1.0 - _299[1]) - _299[2]) - _299[3]) - _299[4], 0.0, 1.0);
    float _417;
    float _420;
    _417 = paintLayers[3].w;
    _420 = 0.0;
    vec4 _300[5];
    vec3 _301[5];
    vec3 _302[5];
    float _418;
    float _421;
    for (int _422 = 0; _422 < 5; _417 = _418, _420 = _421, _422++)
    {
        _300[_422] = vec4(0.0);
        _301[_422] = vec3(0.0);
        _302[_422] = vec3(1.0);
        if (_299[_422] > 0.0040000001899898052215576171875)
        {
            vec4 _474;
            if (_357 < 1.0)
            {
                vec4 _473;
                do
                {
                    if (_422 == 0)
                    {
                        _473 = textureGrad(texture0, _324, _326, _328);
                        break;
                    }
                    if (_422 == 1)
                    {
                        _473 = textureGrad(texture1, _324, _326, _328);
                        break;
                    }
                    if (_422 == 2)
                    {
                        _473 = textureGrad(texture2, _324, _326, _328);
                        break;
                    }
                    if (_422 == 3)
                    {
                        _473 = textureGrad(texture3, _324, _326, _328);
                        break;
                    }
                    _473 = textureGrad(texture4, _324, _326, _328);
                    break;
                } while(false);
                _474 = _473;
            }
            else
            {
                _474 = vec4(0.0);
            }
            vec4 _514;
            if (_357 > 0.0)
            {
                vec4 _513;
                do
                {
                    if (_422 == 0)
                    {
                        _513 = textureGrad(texture0, _340, _347, _354);
                        break;
                    }
                    if (_422 == 1)
                    {
                        _513 = textureGrad(texture1, _340, _347, _354);
                        break;
                    }
                    if (_422 == 2)
                    {
                        _513 = textureGrad(texture2, _340, _347, _354);
                        break;
                    }
                    if (_422 == 3)
                    {
                        _513 = textureGrad(texture3, _340, _347, _354);
                        break;
                    }
                    _513 = textureGrad(texture4, _340, _347, _354);
                    break;
                } while(false);
                _514 = _513;
            }
            else
            {
                _514 = vec4(0.0);
            }
            _300[_422] = mix(_474, _514, vec4(_357));
            vec4 _551;
            do
            {
                if (_422 == 0)
                {
                    _551 = textureGrad(texture0, _367, _377, _387);
                    break;
                }
                if (_422 == 1)
                {
                    _551 = textureGrad(texture1, _367, _377, _387);
                    break;
                }
                if (_422 == 2)
                {
                    _551 = textureGrad(texture2, _367, _377, _387);
                    break;
                }
                if (_422 == 3)
                {
                    _551 = textureGrad(texture3, _367, _377, _387);
                    break;
                }
                _551 = textureGrad(texture4, _367, _377, _387);
                break;
            } while(false);
            _300[_422].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _551.z));
            vec2 _562 = ((_474.xy * 2.0) - vec2(1.0)) * (_356 * 2.0);
            vec2 _567 = ((_514.xy * 2.0) - vec2(1.0)) * (_357 * 2.0);
            vec3 _580;
            if (_333)
            {
                _580 = vec3(0.0, _567.yx);
            }
            else
            {
                _580 = vec3(_567, 0.0);
            }
            _301[_422] = vec3(_562.x, 0.0, _562.y) + _580;
            float _1315;
            if (_422 == 3)
            {
                float _585 = length(_310);
                float _586 = length(_311);
                float _590 = max(min(_585, _586), max(_585, _586) * 0.300000011920928955078125);
                vec2 _594 = pass_TEXCOORD0.xz - paintSand[0].xy;
                vec3 _618;
                if (paintSand[1].x > 0.0)
                {
                    vec2 _602 = abs(_594 - paintSand[0].zw);
                    _618 = textureLod(texture5, _594 * paintSand[1].x, 0.0).xyz * (1.0 - smoothstep(0.85000002384185791015625, 1.0, max(_602.x, _602.y) / paintSand[1].y));
                }
                else
                {
                    _618 = vec3(0.0);
                }
                float _620 = smoothstep(0.0500000007450580596923828125, 0.60000002384185791015625, _618.x);
                float _622 = (1.0 - _620) * _356;
                vec2 _1027;
                float _1028;
                if (_622 > 0.0)
                {
                    vec3 _1019;
                    do
                    {
                        vec2 _631 = pass_TEXCOORD0.xz * 1.0499999523162841796875;
                        vec2 _632 = floor(_631);
                        ivec2 _633 = ivec2(_632);
                        vec2 _634 = _631 - _632;
                        vec2 _638 = (_634 * _634) * (vec2(3.0) - (_634 * 2.0));
                        uint _649 = ((uint(_633.x) * 73856093u) ^ (uint(_633.y) * 19349663u)) ^ 250478373u;
                        uint _652 = (_649 ^ (_649 >> 15u)) * 2246822519u;
                        uint _655 = (_652 ^ (_652 >> 13u)) * 3266489917u;
                        float _660 = float((_655 ^ (_655 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _661 = _633 + ivec2(1, 0);
                        uint _669 = ((uint(_661.x) * 73856093u) ^ (uint(_661.y) * 19349663u)) ^ 250478373u;
                        uint _672 = (_669 ^ (_669 >> 15u)) * 2246822519u;
                        uint _675 = (_672 ^ (_672 >> 13u)) * 3266489917u;
                        float _680 = float((_675 ^ (_675 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _681 = _633 + ivec2(0, 1);
                        uint _689 = ((uint(_681.x) * 73856093u) ^ (uint(_681.y) * 19349663u)) ^ 250478373u;
                        uint _692 = (_689 ^ (_689 >> 15u)) * 2246822519u;
                        uint _695 = (_692 ^ (_692 >> 13u)) * 3266489917u;
                        float _700 = float((_695 ^ (_695 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _703 = _633 + ivec2(1);
                        uint _711 = ((uint(_703.x) * 73856093u) ^ (uint(_703.y) * 19349663u)) ^ 250478373u;
                        uint _714 = (_711 ^ (_711 >> 15u)) * 2246822519u;
                        uint _717 = (_714 ^ (_714 >> 13u)) * 3266489917u;
                        float _723 = ((_660 - _680) - _700) + (float((_717 ^ (_717 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _724 = _680 - _660;
                        float _725 = _700 - _660;
                        float _732 = _638.x;
                        float _735 = _638.y;
                        float _742 = ((((_660 + (_724 * _732)) + (_725 * _735)) + ((_723 * _732) * _735)) * 2.0) - 1.0;
                        vec2 _746 = pass_TEXCOORD0.xz * 3.099999904632568359375;
                        vec2 _747 = floor(_746);
                        ivec2 _748 = ivec2(_747);
                        vec2 _749 = _746 - _747;
                        vec2 _753 = (_749 * _749) * (vec2(3.0) - (_749 * 2.0));
                        uint _764 = ((uint(_748.x) * 73856093u) ^ (uint(_748.y) * 19349663u)) ^ 417463955u;
                        uint _767 = (_764 ^ (_764 >> 15u)) * 2246822519u;
                        uint _770 = (_767 ^ (_767 >> 13u)) * 3266489917u;
                        float _775 = float((_770 ^ (_770 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _776 = _748 + ivec2(1, 0);
                        uint _784 = ((uint(_776.x) * 73856093u) ^ (uint(_776.y) * 19349663u)) ^ 417463955u;
                        uint _787 = (_784 ^ (_784 >> 15u)) * 2246822519u;
                        uint _790 = (_787 ^ (_787 >> 13u)) * 3266489917u;
                        float _795 = float((_790 ^ (_790 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _796 = _748 + ivec2(0, 1);
                        uint _804 = ((uint(_796.x) * 73856093u) ^ (uint(_796.y) * 19349663u)) ^ 417463955u;
                        uint _807 = (_804 ^ (_804 >> 15u)) * 2246822519u;
                        uint _810 = (_807 ^ (_807 >> 13u)) * 3266489917u;
                        float _815 = float((_810 ^ (_810 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _818 = _748 + ivec2(1);
                        uint _826 = ((uint(_818.x) * 73856093u) ^ (uint(_818.y) * 19349663u)) ^ 417463955u;
                        uint _829 = (_826 ^ (_826 >> 15u)) * 2246822519u;
                        uint _832 = (_829 ^ (_829 >> 13u)) * 3266489917u;
                        float _838 = ((_775 - _795) - _815) + (float((_832 ^ (_832 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _839 = _795 - _775;
                        float _840 = _815 - _775;
                        float _847 = _753.x;
                        float _850 = _753.y;
                        float _857 = ((((_775 + (_839 * _847)) + (_840 * _850)) + ((_838 * _847) * _850)) * 2.0) - 1.0;
                        vec2 _873 = ((paintSand[1].zw * vec2(10.5263156890869140625)) + (vec3((((_634 * 6.0) * (vec2(1.0) - _634)) * (vec2(_724, _725) + (_638.yx * _723))) * 2.0, _742).xy * 1.5750000476837158203125)) + (vec3((((_749 * 6.0) * (vec2(1.0) - _749)) * (vec2(_839, _840) + (_753.yx * _838))) * 2.0, _857).xy * 0.99199998378753662109375);
                        float _878 = abs(dot(_873, _325)) + abs(dot(_873, _327));
                        float _880 = 1.0 - smoothstep(0.25, 0.699999988079071044921875, _878);
                        if (_880 <= 0.0)
                        {
                            _1019 = vec3(0.0, 0.0, 0.4000000059604644775390625);
                            break;
                        }
                        vec2 _884 = pass_TEXCOORD0.xz * 0.800000011920928955078125;
                        vec2 _885 = floor(_884);
                        ivec2 _886 = ivec2(_885);
                        vec2 _887 = _884 - _885;
                        vec2 _891 = (_887 * _887) * (vec2(3.0) - (_887 * 2.0));
                        uint _899 = ((uint(_886.x) * 73856093u) ^ (uint(_886.y) * 19349663u)) ^ 584449537u;
                        uint _902 = (_899 ^ (_899 >> 15u)) * 2246822519u;
                        uint _905 = (_902 ^ (_902 >> 13u)) * 3266489917u;
                        float _910 = float((_905 ^ (_905 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _911 = _886 + ivec2(1, 0);
                        uint _919 = ((uint(_911.x) * 73856093u) ^ (uint(_911.y) * 19349663u)) ^ 584449537u;
                        uint _922 = (_919 ^ (_919 >> 15u)) * 2246822519u;
                        uint _925 = (_922 ^ (_922 >> 13u)) * 3266489917u;
                        float _930 = float((_925 ^ (_925 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _931 = _886 + ivec2(0, 1);
                        uint _939 = ((uint(_931.x) * 73856093u) ^ (uint(_931.y) * 19349663u)) ^ 584449537u;
                        uint _942 = (_939 ^ (_939 >> 15u)) * 2246822519u;
                        uint _945 = (_942 ^ (_942 >> 13u)) * 3266489917u;
                        float _950 = float((_945 ^ (_945 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _953 = _886 + ivec2(1);
                        uint _961 = ((uint(_953.x) * 73856093u) ^ (uint(_953.y) * 19349663u)) ^ 584449537u;
                        uint _964 = (_961 ^ (_961 >> 15u)) * 2246822519u;
                        uint _967 = (_964 ^ (_964 >> 13u)) * 3266489917u;
                        float _975 = _891.x;
                        float _979 = _891.y;
                        float _991 = 0.4000000059604644775390625 + (0.60000002384185791015625 * clamp(((((((_910 + ((_930 - _910) * _975)) + ((_950 - _910) * _979)) + (((((_910 - _930) - _950) + (float((_967 ^ (_967 >> 16u)) >> 8u) * 5.9604644775390625e-08)) * _975) * _979)) * 2.0) - 1.0) * 0.89999997615814208984375) + 0.550000011920928955078125, 0.0, 1.0));
                        float _992 = fract(((dot(pass_TEXCOORD0.xz, paintSand[1].zw) * 10.5263156890869140625) + (_742 * 1.5)) + (_857 * 0.319999992847442626953125));
                        float _994 = clamp(_992 * 1.470588207244873046875, 0.0, 1.0);
                        float _999 = max(0.0500000007450580596923828125, _878 * 0.5);
                        float _1002 = smoothstep(0.680000007152557373046875 - _999, 0.680000007152557373046875 + _999, _992);
                        float _1004 = 1.0 - clamp((_992 - 0.680000007152557373046875) * 3.125, 0.0, 1.0);
                        vec2 _1013 = _873 * (((mix(_994 * 2.94117641448974609375, _1004 * (-6.25), _1002) * 0.0089999996125698089599609375) * _991) * _880);
                        _1019 = vec3(_1013, mix(0.4000000059604644775390625, mix(_994 * _994, _1004 * _1004, _1002), _991 * _880));
                        break;
                    } while(false);
                    vec3 _1020 = _1019 * _622;
                    _1027 = _1020.xy;
                    _1028 = 1.0 + ((_1020.z - (0.4000000059604644775390625 * _622)) * 0.119999997317790985107421875);
                }
                else
                {
                    _1027 = vec2(0.0);
                    _1028 = 1.0;
                }
                float _1032 = (_620 * mix(0.25, 1.0, _618.y)) * _355;
                float _1035 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _590 * 33.33333587646484375);
                vec3 _1156;
                if (_1035 > 0.0)
                {
                    vec2 _1040 = pass_TEXCOORD0.xz * vec2(33.33333587646484375);
                    vec2 _1041 = floor(_1040);
                    ivec2 _1042 = ivec2(_1041);
                    vec2 _1043 = _1040 - _1041;
                    vec2 _1047 = (_1043 * _1043) * (vec2(3.0) - (_1043 * 2.0));
                    uint _1058 = ((uint(_1042.x) * 73856093u) ^ (uint(_1042.y) * 19349663u)) ^ 918420701u;
                    uint _1061 = (_1058 ^ (_1058 >> 15u)) * 2246822519u;
                    uint _1064 = (_1061 ^ (_1061 >> 13u)) * 3266489917u;
                    float _1069 = float((_1064 ^ (_1064 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1070 = _1042 + ivec2(1, 0);
                    uint _1078 = ((uint(_1070.x) * 73856093u) ^ (uint(_1070.y) * 19349663u)) ^ 918420701u;
                    uint _1081 = (_1078 ^ (_1078 >> 15u)) * 2246822519u;
                    uint _1084 = (_1081 ^ (_1081 >> 13u)) * 3266489917u;
                    float _1089 = float((_1084 ^ (_1084 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1090 = _1042 + ivec2(0, 1);
                    uint _1098 = ((uint(_1090.x) * 73856093u) ^ (uint(_1090.y) * 19349663u)) ^ 918420701u;
                    uint _1101 = (_1098 ^ (_1098 >> 15u)) * 2246822519u;
                    uint _1104 = (_1101 ^ (_1101 >> 13u)) * 3266489917u;
                    float _1109 = float((_1104 ^ (_1104 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1112 = _1042 + ivec2(1);
                    uint _1120 = ((uint(_1112.x) * 73856093u) ^ (uint(_1112.y) * 19349663u)) ^ 918420701u;
                    uint _1123 = (_1120 ^ (_1120 >> 15u)) * 2246822519u;
                    uint _1126 = (_1123 ^ (_1123 >> 13u)) * 3266489917u;
                    float _1132 = ((_1069 - _1089) - _1109) + (float((_1126 ^ (_1126 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1133 = _1089 - _1069;
                    float _1134 = _1109 - _1069;
                    float _1141 = _1047.x;
                    float _1144 = _1047.y;
                    _1156 = vec3((((_1043 * 6.0) * (vec2(1.0) - _1043)) * (vec2(_1133, _1134) + (_1047.yx * _1132))) * 2.0, ((((_1069 + (_1133 * _1141)) + (_1134 * _1144)) + ((_1132 * _1141) * _1144)) * 2.0) - 1.0) * _1035;
                }
                else
                {
                    _1156 = vec3(0.0);
                }
                float _1163 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _590 * 249.9999847412109375);
                vec3 _1284;
                if (_1163 > 0.0)
                {
                    vec2 _1168 = pass_TEXCOORD0.xz * vec2(249.9999847412109375);
                    vec2 _1169 = floor(_1168);
                    ivec2 _1170 = ivec2(_1169);
                    vec2 _1171 = _1168 - _1169;
                    vec2 _1175 = (_1171 * _1171) * (vec2(3.0) - (_1171 * 2.0));
                    uint _1186 = ((uint(_1170.x) * 73856093u) ^ (uint(_1170.y) * 19349663u)) ^ 1419377447u;
                    uint _1189 = (_1186 ^ (_1186 >> 15u)) * 2246822519u;
                    uint _1192 = (_1189 ^ (_1189 >> 13u)) * 3266489917u;
                    float _1197 = float((_1192 ^ (_1192 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1198 = _1170 + ivec2(1, 0);
                    uint _1206 = ((uint(_1198.x) * 73856093u) ^ (uint(_1198.y) * 19349663u)) ^ 1419377447u;
                    uint _1209 = (_1206 ^ (_1206 >> 15u)) * 2246822519u;
                    uint _1212 = (_1209 ^ (_1209 >> 13u)) * 3266489917u;
                    float _1217 = float((_1212 ^ (_1212 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1218 = _1170 + ivec2(0, 1);
                    uint _1226 = ((uint(_1218.x) * 73856093u) ^ (uint(_1218.y) * 19349663u)) ^ 1419377447u;
                    uint _1229 = (_1226 ^ (_1226 >> 15u)) * 2246822519u;
                    uint _1232 = (_1229 ^ (_1229 >> 13u)) * 3266489917u;
                    float _1237 = float((_1232 ^ (_1232 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1240 = _1170 + ivec2(1);
                    uint _1248 = ((uint(_1240.x) * 73856093u) ^ (uint(_1240.y) * 19349663u)) ^ 1419377447u;
                    uint _1251 = (_1248 ^ (_1248 >> 15u)) * 2246822519u;
                    uint _1254 = (_1251 ^ (_1251 >> 13u)) * 3266489917u;
                    float _1260 = ((_1197 - _1217) - _1237) + (float((_1254 ^ (_1254 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1261 = _1217 - _1197;
                    float _1262 = _1237 - _1197;
                    float _1269 = _1175.x;
                    float _1272 = _1175.y;
                    _1284 = vec3((((_1171 * 6.0) * (vec2(1.0) - _1171)) * (vec2(_1261, _1262) + (_1175.yx * _1260))) * 2.0, ((((_1197 + (_1261 * _1269)) + (_1262 * _1272)) + ((_1260 * _1269) * _1272)) * 2.0) - 1.0) * _1163;
                }
                else
                {
                    _1284 = vec3(0.0);
                }
                vec2 _1287 = (_1027 + (_1156.xy * mix(0.02999999932944774627685546875, 0.119999997317790985107421875, _1032))) + (_1284.xy * 0.100000001490116119384765625);
                float _1298 = smoothstep(0.0500000007450580596923828125, 0.75, _618.y + ((_1156.z * 0.1500000059604644775390625) * _618.y));
                _302[_422] = (mix(vec3(1.0), vec3(0.4699999988079071044921875, 0.439999997615814208984375, 0.4199999868869781494140625), vec3(_1298)) * (_1028 + ((_1284.z * 0.0500000007450580596923828125) + (_1156.z * mix(0.014999999664723873138427734375, 0.0500000007450580596923828125, _1032))))) * mix(1.0, 0.87999999523162841796875, _618.z);
                _301[_422] += (vec3(_1287.x, 0.0, _1287.y) * (1.0 - (0.800000011920928955078125 * _618.z)));
                _1315 = mix(mix(paintLayers[3].w, 0.62000000476837158203125, _1298), 0.119999997317790985107421875, _618.z);
            }
            else
            {
                _1315 = _417;
            }
            _418 = _1315;
            _421 = max(_420, _300[_422].w + (_299[_422] * 1.60000002384185791015625));
        }
        else
        {
            _418 = _417;
            _421 = _420;
        }
    }
    vec2 _1323;
    vec3 _1326;
    vec3 _1328;
    float _1330;
    _1323 = vec2(0.0);
    _1326 = vec3(0.0);
    _1328 = vec3(0.0);
    _1330 = 0.0;
    vec2 _1324;
    vec3 _1327;
    vec3 _1329;
    float _1331;
    for (int _1332 = 0; _1332 < 5; _1323 = _1324, _1326 = _1327, _1328 = _1329, _1330 = _1331, _1332++)
    {
        float _1351;
        if (_299[_1332] > 0.0040000001899898052215576171875)
        {
            _1351 = max(((_300[_1332].w + (_299[_1332] * 1.60000002384185791015625)) - _420) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _1351 = 0.0;
        }
        _1327 = _1326 + ((paintLayers[_1332].xyz * _302[_1332]) * ((_300[_1332].z * 2.0) * _1351));
        _1329 = _1328 + (_301[_1332] * _1351);
        float _1372;
        if (_1332 == 3)
        {
            _1372 = _417;
        }
        else
        {
            _1372 = paintLayers[_1332].w;
        }
        _1324 = _1323 + (vec2(_1372, _300[_1332].w) * _1351);
        _1331 = _1330 + _1351;
    }
    float _1377 = max(_1330, 9.9999997473787516355514526367188e-05);
    float _1380 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _1381 = vec3(_1377);
    float _1383 = 1.0 - _1380;
    vec3 _1386 = normalize(_309 - ((_1328 / _1381) * _1383));
    float _1404;
    if (_299[0] > 0.0040000001899898052215576171875)
    {
        _1404 = 0.5 + _300[0].z;
    }
    else
    {
        _1404 = 1.0;
    }
    vec3 _1406;
    _1406 = vec3(0.0);
    for (int _1409 = 0; _1409 < 5; )
    {
        _1406 += (max((pow(max(paintLayers[_1409].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _299[_1409]);
        _1409++;
        continue;
    }
    vec3 _1434 = clamp((pass_TEXCOORD2.xyz - (_1406 * _1383)) / vec3(max(_1380, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _1442 = mix(_1326 / _1381, (_1434 * ((_1434 * ((_1434 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _1404, vec3(_1380));
    vec3 _1448 = normalize(viewPos - pass_TEXCOORD0);
    float _1461;
    if ((surfaceMaps & 1) != 0)
    {
        _1461 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _1461 = surfaceNumbers.x;
    }
    float _1462 = clamp(mix(_1323.x / _1377, 1.0, _1380), 0.07999999821186065673828125, 1.0);
    vec3 _1463 = dFdx(_1386);
    vec3 _1464 = dFdy(_1386);
    float _1469 = _1462 * _1462;
    float _1475 = sqrt(sqrt(clamp((_1469 * _1469) + min(0.25 * (dot(_1463, _1463) + dot(_1464, _1464)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1477 = _1442 * (1.0 - _1461);
    vec3 _1485 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1442, vec3(_1461)) * _1383;
    vec3 _1490 = normalize(sunDirection);
    float _1491 = _1475 * _1475;
    float _1492 = max(_1491, 0.02999999932944774627685546875);
    vec3 _1493 = _1386 * _1386;
    float _1499 = _1493.x;
    float _1506 = _1493.y;
    float _1514 = _1493.z;
    vec3 _1517 = (((ambientCube[int(_1386.x < 0.0)] * _1499) + (ambientCube[(_1386.y < 0.0) ? 3 : 2] * _1506)) + (ambientCube[(_1386.z < 0.0) ? 5 : 4] * _1514)).xyz;
    float _1562;
    vec3 _1563;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1526 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1531 = _309 * _309;
        vec3 _1556 = ((_1526 * _1526) * bakedRange) * clamp(_1517 / max((((ambientCube[int(_329 < 0.0)] * _1531.x) + (ambientCube[(_355 < 0.0) ? 3 : 2] * _1531.y)) + (ambientCube[(_331 < 0.0) ? 5 : 4] * _1531.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1562 = clamp(dot(_1556, vec3(0.333000004291534423828125)) / max(dot(_1517, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1563 = _1556;
    }
    else
    {
        _1562 = 1.0;
        _1563 = _1517;
    }
    vec3 _1572 = -_1386;
    vec3 _1593 = (((ambientCube[int(_1572.x < 0.0)] * _1499) + (ambientCube[(_1572.y < 0.0) ? 3 : 2] * _1506)) + (ambientCube[(_1572.z < 0.0) ? 5 : 4] * _1514)).xyz;
    vec3 _1600 = reflect(-_1448, _1386);
    vec4 _1602 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1475) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1603 = _1602.x;
    vec2 _1613 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1603 * _1603, exp2((-9.27999973297119140625) * max(dot(_1386, _1448), 0.001000000047497451305389404296875))) * _1603) + _1602.y)) + _1602.zw;
    float _1624;
    _1624 = 0.0;
    float _1625;
    int _1627 = 0;
    for (;;)
    {
        bool _1637;
        if (_1627 < 16)
        {
            _1637 = _1627 < capsuleCount;
        }
        else
        {
            _1637 = false;
        }
        if (_1637)
        {
            vec3 _1642 = capsuleBodies[_1627].xyz - pass_TEXCOORD0;
            if (dot(_1642, _1642) > (capsuleBodies[_1627].w * capsuleBodies[_1627].w))
            {
                _1625 = _1624;
                int _1628 = _1627 + 1;
                _1624 = _1625;
                _1627 = _1628;
                continue;
            }
            int _1652 = int(capsuleParts[_1627].x);
            int _1655 = int(capsuleParts[_1627].y);
            float _1657;
            _1657 = _1624;
            float _1658;
            int _1660 = _1652;
            for (;;)
            {
                bool _1669;
                if (_1660 < (_1652 + _1655))
                {
                    _1669 = _1660 < 96;
                }
                else
                {
                    _1669 = false;
                }
                if (_1669)
                {
                    vec3 _1679 = ((capsuleFrom[_1660].xyz + capsuleTo[_1660].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1679, _1679) < (capsuleTo[_1660].w * capsuleTo[_1660].w))
                    {
                        vec3 _1688 = capsuleFrom[_1660].xyz - pass_TEXCOORD0;
                        vec3 _1689 = capsuleTo[_1660].xyz - pass_TEXCOORD0;
                        vec3 _1690 = _1689 - _1688;
                        float _1692 = max(dot(_1690, _1690), 9.9999999392252902907785028219223e-09);
                        float _1695 = (-dot(_1688, _1690)) / _1692;
                        vec3 _1698 = _1688 + (_1690 * clamp(_1695, 0.0, 1.0));
                        float _1700 = max(length(_1698), capsuleFrom[_1660].w);
                        float _1705 = inversesqrt(_1692);
                        vec3 _1706 = _1690 * _1705;
                        float _1708 = max(length(_1688), capsuleFrom[_1660].w);
                        float _1710 = max(length(_1689), capsuleFrom[_1660].w);
                        float _1736 = capsuleTo[_1660].w - ((0.5 * _1692) * _1705);
                        _1658 = _1657 + ((clamp((((dot(_1386, _1688) / _1708) + (dot(_1386, _1689) / _1710)) + ((2.0 * dot(_1386, _1698)) / _1700)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1700) * _1700) / max(_1736 * _1736, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1660].w * capsuleFrom[_1660].w) / (_1700 * _1700)) + (((0.6366198062896728515625 * capsuleFrom[_1660].w) / max(length(_1688 + (_1690 * _1695)), capsuleFrom[_1660].w)) * abs((dot(_1689, _1706) / _1710) - (dot(_1688, _1706) / _1708)))));
                    }
                    else
                    {
                        _1658 = _1657;
                    }
                    _1657 = _1658;
                    _1660++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1625 = _1657;
            int _1628 = _1627 + 1;
            _1624 = _1625;
            _1627 = _1628;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1750 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _1323.y / _1377)), 1.0, _1380) * exp(-_1624);
    vec3 _1949;
    do
    {
        vec3 _1896;
        bool _1897;
        int _1755 = 0;
        for (;;)
        {
            bool _1766;
            if (_1755 < 4)
            {
                _1766 = _1755 < roomCount;
            }
            else
            {
                _1766 = false;
            }
            if (_1766)
            {
                bool _1782;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1755].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1782 = all(lessThan(pass_TEXCOORD0, roomHigh[_1755].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1782 = false;
                }
                if (_1782)
                {
                    float _1789 = _1600.x;
                    float _1796;
                    if (_1789 < 0.0)
                    {
                        _1796 = min(_1789, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1796 = max(_1789, 9.9999997473787516355514526367188e-06);
                    }
                    float _1797 = _1600.y;
                    float _1804;
                    if (_1797 < 0.0)
                    {
                        _1804 = min(_1797, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1804 = max(_1797, 9.9999997473787516355514526367188e-06);
                    }
                    float _1805 = _1600.z;
                    float _1812;
                    if (_1805 < 0.0)
                    {
                        _1812 = min(_1805, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1812 = max(_1805, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1813 = vec3(_1796, _1804, _1812);
                    vec3 _1821 = max((roomLow[_1755].xyz - pass_TEXCOORD0) / _1813, (roomHigh[_1755].xyz - pass_TEXCOORD0) / _1813);
                    vec3 _1834 = normalize((pass_TEXCOORD0 + (_1813 * max(min(_1821.x, min(_1821.y, _1821.z)), 0.0))) - roomPlace[_1755].xyz);
                    float _1838 = exp2(-floor((clamp((_1475 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1844 = reflectionSize * _1838;
                    vec3 _1854 = _1834 / vec3((abs(_1834.x) + abs(_1834.y)) + abs(_1834.z));
                    vec2 _1872;
                    if (_1854.y >= 0.0)
                    {
                        _1872 = _1854.xz;
                    }
                    else
                    {
                        _1872 = (vec2(1.0) - abs(_1854.zx)) * vec2((_1854.x < 0.0) ? (-1.0) : 1.0, (_1854.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1896 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1838), float(_1755)) + ((((((_1872 * 0.5) + vec2(0.5)) * (_1844 - 2.0)) + vec2(1.0)) / vec2(_1844)) * _1838)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1562, clamp(_1475 * 2.0, 0.0, 1.0));
                    _1897 = true;
                    break;
                }
                _1755++;
                continue;
            }
            else
            {
                _1896 = _273;
                _1897 = false;
                break;
            }
        }
        if (_1897)
        {
            _1949 = _1896;
            break;
        }
        vec3 _1947;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1906 = _1600 * _1600;
                _1947 = (((ambientCube[int(_1600.x < 0.0)] * _1906.x) + (ambientCube[(_1600.y < 0.0) ? 3 : 2] * _1906.y)) + (ambientCube[(_1600.z < 0.0) ? 5 : 4] * _1906.z)).xyz;
                break;
            }
            float _1935 = _1600.y;
            _1947 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1935, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1491, 0.0199999995529651641845703125 + _1491, _1935)));
            break;
        } while(false);
        _1949 = _1947 * _1562;
        break;
    } while(false);
    vec3 _1952 = ((((_1563 * (1.0 + (surfaceMoreSky + (_1380 * paintLook.z)))) + (_1593 * (_1380 * paintLook.w))) * _1477) + (_1949 * ((_1485 * _1613.x) + vec3(_1613.y * clamp(50.0 * _1485.y, 0.0, 1.0))))) * _1750;
    vec3 _1962;
    if (surfaceGlow.w > 0.0)
    {
        _1962 = _1952 + (((_1593 * surfaceGlow.w) * _1477) * _1750);
    }
    else
    {
        _1962 = _1952;
    }
    vec3 _2466;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1977;
        int _1981;
        float _2211;
        do
        {
            _1977 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1978 = dFdx(_1977);
            vec3 _1979 = dFdy(_1977);
            _1981 = shadowsEnabled;
            if (_1981 == 0)
            {
                _2211 = 0.0;
                break;
            }
            float _1985 = dot(_309, _1490);
            if (_1985 <= 0.0)
            {
                _2211 = 1.0;
                break;
            }
            if (_1977.z > 1.0)
            {
                _2211 = 0.0;
                break;
            }
            float _1996 = 1.0 - (32.0 * shadowTexel);
            vec2 _2000 = _1977.xy - vec2(0.5);
            vec2 _2005 = abs((_2000 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _2009 = max(_2005.x, _2005.y) * 2.0;
            bool _2016;
            if (_2009 >= _1996)
            {
                _2016 = shadowCount > 1;
            }
            else
            {
                _2016 = false;
            }
            int _2017 = int(_2016);
            bool _2018 = false;
            bool _2019 = true;
            float _2035;
            if (!_2016)
            {
                _2035 = _2009;
            }
            else
            {
                vec2 _2030 = abs((_2000 * shadowAreas[1].x) + shadowAreas[1].yz);
                _2035 = max(_2030.x, _2030.y) * 2.0;
            }
            if (_2035 >= _1996)
            {
                _2211 = 0.0;
                break;
            }
            float _2043 = sqrt(1.0 - min(_1985 * _1985, 1.0)) / _1985;
            float _2044 = _1978.x;
            float _2045 = _1979.y;
            float _2047 = _1978.y;
            float _2048 = _1979.x;
            float _2051 = _1978.z;
            float _2053 = _1979.z;
            vec3 _2086 = vec3(_1978.xy * shadowAreas[_2017].x, _2051);
            vec3 _2091 = vec3(_1979.xy * shadowAreas[_2017].x, _2053);
            int _2094 = 0;
            int _2095 = 0;
            float _2101 = shadowTexel * 0.75;
            float _2102 = _1977.z - ((shadowTexelDepth / shadowAreas[_2017].x) * (1.0 + (2.5 * min(max(_2043, min(((length(vec2((_2051 * _2045) - (_2047 * _2053), (_2044 * _2053) - (_2051 * _2048))) / max(abs((_2044 * _2045) - (_2047 * _2048)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_2043 * 1.5) + 1.0)), 5.0))));
            vec2 _2108 = abs(_2086.xy) + abs(_2091.xy);
            float _2112 = max(max(_2108.x, _2108.y), 1.0000000116860974230803549289703e-07);
            float _2115 = min(1.0, (10.0 * shadowTexel) / _2112);
            float _2116 = 0.560000002384185791015625 * _2115;
            vec3 _2117 = _2086 * _2116;
            float _2118 = 0.189999997615814208984375 * _2115;
            vec3 _2119 = _2086 * _2118;
            vec3 _2120 = _2091 * _2116;
            vec3 _2121 = _2091 * _2118;
            float _2123 = shadowTexel * (-0.75);
            vec3 _2125 = (_2119 + _2120) + vec3(_2123, _2123, 0.0);
            vec2 _2129 = vec2(float(_2017 - 2 * (_2017 / 2)), 0.0) + vec3(((_2000 * shadowAreas[_2017].x) + vec2(0.5)) + shadowAreas[_2017].yz, _2102).xy;
            vec3 _2142 = (_2117 - _2121) + vec3(_2101, _2123, 0.0);
            vec3 _2156 = (_2121 - _2117) + vec3(_2123, _2101, 0.0);
            vec3 _2170 = (vec3(_2101, _2101, 0.0) - _2119) - _2120;
            float _2183 = 2.5 * shadowTexel;
            float _2194 = clamp(((((((textureLod(shadowMap, vec3((_2129 + _2125.xy) * shadowSpace, _2102 + min(_2125.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2129 + _2142.xy) * shadowSpace, _2102 + min(_2142.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2129 + _2156.xy) * shadowSpace, _2102 + min(_2156.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2129 + _2170.xy) * shadowSpace, _2102 + min(_2170.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2183 / clamp(1.5 * _2112, shadowTexel * 0.3125, _2183), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _2195 = 2;
            int _2196 = 1;
            float _2210;
            if ((_2016 ? 2 : 1) < shadowCount)
            {
                _2210 = 1.0 - _2194;
            }
            else
            {
                _2210 = (1.0 - _2194) * clamp((_1996 - _2035) * 8.3333339691162109375, 0.0, 1.0);
            }
            _2211 = _2210;
            break;
        } while(false);
        float _2216 = max(min(0.20000000298023223876953125, _1490.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _2223 = (1.0 - _2211) * (smoothstep(0.0, _2216, dot(_309, _1490)) * smoothstep(0.0, _2216 * 0.5, dot(normalize(_319), _1490)));
        bool _2230;
        if (_1981 != 0)
        {
            _2230 = shadowCount == 0;
        }
        else
        {
            _2230 = true;
        }
        bool _2236;
        if (!_2230)
        {
            _2236 = _1977.z > 1.0;
        }
        else
        {
            _2236 = true;
        }
        bool _2261;
        if (!_2236)
        {
            int _2242 = shadowCount - 1;
            vec2 _2251 = abs(((_1977.xy - vec2(0.5)) * shadowAreas[_2242].x) + shadowAreas[_2242].yz);
            _2261 = (max(_2251.x, _2251.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _2261 = true;
        }
        float _2385;
        if (_2261)
        {
            float _2267 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2269;
            _2269 = 1.0;
            float _2270;
            int _2272 = 0;
            for (;;)
            {
                bool _2282;
                if (_2272 < 16)
                {
                    _2282 = _2272 < capsuleCount;
                }
                else
                {
                    _2282 = false;
                }
                if (_2282)
                {
                    vec3 _2287 = capsuleBodies[_2272].xyz - pass_TEXCOORD0;
                    vec3 _2291 = _2287 - (_1490 * clamp(dot(_2287, _1490), 0.0, 10000.0));
                    if (dot(_2291, _2291) > (capsuleParts[_2272].z * capsuleParts[_2272].z))
                    {
                        _2270 = _2269;
                        int _2273 = _2272 + 1;
                        _2269 = _2270;
                        _2272 = _2273;
                        continue;
                    }
                    int _2301 = int(capsuleParts[_2272].x);
                    int _2304 = int(capsuleParts[_2272].y);
                    float _2306;
                    _2306 = _2269;
                    float _2307;
                    int _2309 = _2301;
                    for (;;)
                    {
                        bool _2318;
                        if (_2309 < (_2301 + _2304))
                        {
                            _2318 = _2309 < 96;
                        }
                        else
                        {
                            _2318 = false;
                        }
                        if (_2318)
                        {
                            float _2383;
                            do
                            {
                                vec3 _2326 = capsuleFrom[_2309].xyz - pass_TEXCOORD0;
                                vec3 _2330 = capsuleTo[_2309].xyz - capsuleFrom[_2309].xyz;
                                float _2332 = max(dot(_2330, _2330), 9.9999999392252902907785028219223e-09);
                                float _2333 = dot(_1490, _2330);
                                float _2335 = dot(_2330, _2326);
                                float _2337 = _2332 - (_2333 * _2333);
                                vec3 _2342 = _2326 + (_2330 * clamp((-_2335) / _2332, 0.0, 1.0));
                                if (dot(_2342, _2342) < ((2.25 * capsuleFrom[_2309].w) * capsuleFrom[_2309].w))
                                {
                                    _2383 = 1.0;
                                    break;
                                }
                                float _2358;
                                if (_2337 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2358 = clamp(((dot(_1490, _2326) * _2332) - (_2333 * _2335)) / _2337, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2358 = 0.0;
                                }
                                vec3 _2364 = _2326 + (_2330 * clamp(((_2333 * _2358) - _2335) / _2332, 0.0, 1.0));
                                float _2366 = clamp(dot(_1490, _2364), 0.0, 10000.0);
                                float _2367 = max(_2366, capsuleFrom[_2309].w);
                                float _2371 = length(_2364 - (_1490 * _2366)) / _2367;
                                float _2372 = capsuleFrom[_2309].w / _2367;
                                _2383 = 1.0 - clamp((min(_2371 + _2372, _2267) - max(_2371 - _2372, -_2267)) / (2.0 * _2267), 0.0, 1.0);
                                break;
                            } while(false);
                            _2307 = _2306 * _2383;
                            _2306 = _2307;
                            _2309++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2270 = _2306;
                    int _2273 = _2272 + 1;
                    _2269 = _2270;
                    _2272 = _2273;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2385 = _2223 * _2269;
        }
        else
        {
            _2385 = _2223;
        }
        float _2386 = dot(_1386, _1490);
        vec3 _2389 = normalize(_1490 + _1448);
        vec3 _2390 = cross(_1386, _2389);
        float _2392 = clamp(dot(_1490, _2389), 0.0, 1.0);
        float _2395 = clamp(dot(_1386, _2389), 0.0, 1.0) * _1492;
        float _2399 = _1492 / (dot(_2390, _2390) + (_2395 * _2395));
        float _2462;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2462 = 1.0;
                break;
            }
            vec2 _2439 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2441 = abs(_2439 - vec2(0.5));
            _2462 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2439, 0.0).x, clamp((0.5 - max(_2441.x, _2441.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2466 = _1962 + ((((sunColor * clamp(_2386, 0.0, 1.0)) * (_1477 + (_1485 * min((_2399 * _2399) / (max(_2392 * _2392, 0.100000001490116119384765625) * ((_1492 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1477) * (surfaceGlow.w * clamp(-_2386, 0.0, 1.0)))) * (_2385 * _2462));
    }
    else
    {
        _2466 = _1962;
    }
    vec3 _2468;
    _2468 = _2466;
    vec3 _2469;
    int _2471 = 0;
    for (;;)
    {
        bool _2481;
        if (_2471 < 32)
        {
            _2481 = _2471 < lightCount;
        }
        else
        {
            _2481 = false;
        }
        if (_2481)
        {
            vec3 _2486 = lightPlace[_2471].xyz - pass_TEXCOORD0;
            float _2487 = dot(_2486, _2486);
            float _2490 = lightPlace[_2471].w * lightPlace[_2471].w;
            if (_2487 < _2490)
            {
                int _2502 = int(lightColor[_2471].w) & 3;
                vec3 _2515;
                if (_2502 >= 2)
                {
                    _2515 = _2486 + (lightSide[_2471].xyz * clamp((-dot(_2486, lightSide[_2471].xyz)) / max(dot(lightSide[_2471].xyz, lightSide[_2471].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2515 = _2486;
                }
                float _2516 = dot(_2515, _2515);
                vec3 _2519 = _2515 * inversesqrt(max(_2516, 9.9999999747524270787835121154785e-07));
                float _2520 = _2487 / _2490;
                float _2523 = clamp(1.0 - (_2520 * _2520), 0.0, 1.0);
                float _2529 = (_2523 * _2523) / max(_2516, max(lightAim[_2471].w * lightAim[_2471].w, 0.00999999977648258209228515625));
                float _2553;
                if (_2502 == 1)
                {
                    float _2541 = clamp((dot(-_2519, lightAim[_2471].xyz) - lightSide[_2471].x) * lightSide[_2471].y, 0.0, 1.0);
                    _2553 = _2529 * (_2541 * _2541);
                }
                else
                {
                    float _2552;
                    if (_2502 == 2)
                    {
                        _2552 = _2529 * clamp(-dot(_2519, lightAim[_2471].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2552 = _2529;
                    }
                    _2553 = _2552;
                }
                bvec3 _2562 = bvec3((int(lightColor[_2471].w) & 64) != 0);
                vec3 _2567 = normalize(_2519 + _1448);
                vec3 _2568 = cross(_1386, _2567);
                float _2570 = clamp(dot(_2519, _2567), 0.0, 1.0);
                float _2573 = clamp(dot(_1386, _2567), 0.0, 1.0) * _1492;
                float _2577 = _1492 / (dot(_2568, _2568) + (_2573 * _2573));
                vec3 _2589 = (min(lightColor[_2471].xyz * _2553, vec3(1000.0)) * clamp(dot(_1386, _2519), 0.0, 1.0)) * (vec3(_2562.x ? vec3(0.0).x : _1477.x, _2562.y ? vec3(0.0).y : _1477.y, _2562.z ? vec3(0.0).z : _1477.z) + (_1485 * min((_2577 * _2577) / (max(_2570 * _2570, 0.100000001490116119384765625) * ((_1492 * 4.0) + 2.0)), 64.0)));
                bool _2595;
                if (lightColor[_2471].w >= 128.0)
                {
                    _2595 = any(greaterThan(_2589, vec3(0.0)));
                }
                else
                {
                    _2595 = false;
                }
                vec3 _2724;
                if (_2595)
                {
                    float _2599 = max(length(_2486), 0.001000000047497451305389404296875);
                    vec3 _2601 = _2486 / vec3(_2599);
                    float _2606 = max(max(lightAim[_2471].w, 0.0199999995529651641845703125) / _2599, 0.00200000009499490261077880859375);
                    float _2608;
                    _2608 = 1.0;
                    float _2609;
                    int _2611 = 0;
                    for (;;)
                    {
                        bool _2621;
                        if (_2611 < 16)
                        {
                            _2621 = _2611 < capsuleCount;
                        }
                        else
                        {
                            _2621 = false;
                        }
                        if (_2621)
                        {
                            vec3 _2626 = capsuleBodies[_2611].xyz - pass_TEXCOORD0;
                            vec3 _2630 = _2626 - (_2601 * clamp(dot(_2626, _2601), 0.0, _2599));
                            if (dot(_2630, _2630) > (capsuleParts[_2611].z * capsuleParts[_2611].z))
                            {
                                _2609 = _2608;
                                int _2612 = _2611 + 1;
                                _2608 = _2609;
                                _2611 = _2612;
                                continue;
                            }
                            int _2640 = int(capsuleParts[_2611].x);
                            int _2643 = int(capsuleParts[_2611].y);
                            float _2645;
                            _2645 = _2608;
                            float _2646;
                            int _2648 = _2640;
                            for (;;)
                            {
                                bool _2657;
                                if (_2648 < (_2640 + _2643))
                                {
                                    _2657 = _2648 < 96;
                                }
                                else
                                {
                                    _2657 = false;
                                }
                                if (_2657)
                                {
                                    float _2722;
                                    do
                                    {
                                        vec3 _2665 = capsuleFrom[_2648].xyz - pass_TEXCOORD0;
                                        vec3 _2669 = capsuleTo[_2648].xyz - capsuleFrom[_2648].xyz;
                                        float _2671 = max(dot(_2669, _2669), 9.9999999392252902907785028219223e-09);
                                        float _2672 = dot(_2601, _2669);
                                        float _2674 = dot(_2669, _2665);
                                        float _2676 = _2671 - (_2672 * _2672);
                                        vec3 _2681 = _2665 + (_2669 * clamp((-_2674) / _2671, 0.0, 1.0));
                                        if (dot(_2681, _2681) < ((2.25 * capsuleFrom[_2648].w) * capsuleFrom[_2648].w))
                                        {
                                            _2722 = 1.0;
                                            break;
                                        }
                                        float _2697;
                                        if (_2676 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2697 = clamp(((dot(_2601, _2665) * _2671) - (_2672 * _2674)) / _2676, 0.0, _2599);
                                        }
                                        else
                                        {
                                            _2697 = 0.0;
                                        }
                                        vec3 _2703 = _2665 + (_2669 * clamp(((_2672 * _2697) - _2674) / _2671, 0.0, 1.0));
                                        float _2705 = clamp(dot(_2601, _2703), 0.0, _2599);
                                        float _2706 = max(_2705, capsuleFrom[_2648].w);
                                        float _2710 = length(_2703 - (_2601 * _2705)) / _2706;
                                        float _2711 = capsuleFrom[_2648].w / _2706;
                                        _2722 = 1.0 - clamp((min(_2710 + _2711, _2606) - max(_2710 - _2711, -_2606)) / (2.0 * _2606), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2646 = _2645 * _2722;
                                    _2645 = _2646;
                                    _2648++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _2609 = _2645;
                            int _2612 = _2611 + 1;
                            _2608 = _2609;
                            _2611 = _2612;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2724 = _2589 * _2608;
                }
                else
                {
                    _2724 = _2589;
                }
                _2469 = _2468 + _2724;
            }
            else
            {
                _2469 = _2468;
            }
            _2468 = _2469;
            _2471++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2744;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2737 = texture(texture5, pass_TEXCOORD1).xyz;
        _2744 = surfaceGlow.xyz * (_2737 * ((_2737 * ((_2737 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2744 = surfaceGlow.xyz;
    }
    vec3 _2748 = (_2468 + _2744) * exposure;
    vec3 _2821;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2821 = _2748;
            break;
        }
        vec3 _2756 = pass_TEXCOORD0 - viewPos;
        float _2758 = max(length(_2756), 0.001000000047497451305389404296875);
        float _2760 = dot(_2756, sunDirection) / _2758;
        float _2763 = airAhead * airAhead;
        float _2769 = inversesqrt(max((1.0 + _2763) - ((2.0 * airAhead) * _2760), 9.9999997473787516355514526367188e-05));
        float _2798 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2801 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2802 = _2801 - _2798;
        float _2816;
        if (abs(_2802) > 0.001000000047497451305389404296875)
        {
            _2816 = (exp(-_2798) - exp(-_2801)) / _2802;
        }
        else
        {
            _2816 = exp(-_2798);
        }
        _2821 = mix(((airEven * (1.0 + (_2760 * _2760))) + (airForward * ((((1.0 - _2763) * _2769) * _2769) * _2769))) + airAround, _2748, exp((-airHides) * (_2758 * _2816)));
        break;
    } while(false);
    vec3 _2859;
    if (isUnbounded != 0)
    {
        _2859 = _2821;
    }
    else
    {
        vec3 _2858;
        do
        {
            float _2834 = max(_2821.x, max(_2821.y, _2821.z));
            if (_2834 < 0.7599999904632568359375)
            {
                _2858 = _2821;
                break;
            }
            float _2840 = 1.0 - (0.0576000027358531951904296875 / (_2834 + (-0.519999980926513671875)));
            _2858 = mix(mix(vec3(_2840), (_2821 * _2840) / vec3(_2834), vec3(1.0 / ((0.1500000059604644775390625 * (_2834 - _2840)) + 1.0))), mix(_2821, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2821, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2821)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2859 = _2858;
    }
    vec3 _2931;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2931 = _2859;
            break;
        }
        vec3 _2867 = pass_TEXCOORD0 - viewPos;
        float _2872 = sqrt(dot(_2867, _2867) * dot(sunDirection.xz, sunDirection.xz));
        float _2881;
        if (_2872 > 9.9999997473787516355514526367188e-05)
        {
            _2881 = clamp(dot(_2867.xz, sunDirection.xz) / _2872, 0.0, 1.0);
        }
        else
        {
            _2881 = 0.0;
        }
        float _2908 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2911 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2912 = _2911 - _2908;
        float _2926;
        if (abs(_2912) > 0.001000000047497451305389404296875)
        {
            _2926 = (exp(-_2908) - exp(-_2911)) / _2912;
        }
        else
        {
            _2926 = exp(-_2908);
        }
        _2931 = mix(mix(fogColor, fogSunColor, vec3(_2881)) + (fogGlow * pow(clamp(dot(normalize(_2867), sunDirection), 0.0, 1.0), 12.0)), _2859, vec3(exp(((-fogThickness) * length(_2867)) * _2926)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2931, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
