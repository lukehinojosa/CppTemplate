// Made from lit_plain_mist_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 56d8cd2da7658ce2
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
    vec3 _293 = normalize(pass_TEXCOORD3);
    vec3 _294 = dFdx(pass_TEXCOORD0);
    vec3 _295 = dFdy(pass_TEXCOORD0);
    vec3 _296 = cross(_294, _295);
    vec3 _303;
    if (dot(_296, _293) < 0.0)
    {
        _303 = -_296;
    }
    else
    {
        _303 = _296;
    }
    vec2 _308 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _309 = _294.xz;
    vec2 _310 = _309 * paintLook.x;
    vec2 _311 = _295.xz;
    vec2 _312 = _311 * paintLook.x;
    float _313 = _293.x;
    float _315 = _293.z;
    bool _317 = abs(_313) > abs(_315);
    vec2 _323;
    if (_317)
    {
        _323 = pass_TEXCOORD0.zy;
    }
    else
    {
        _323 = pass_TEXCOORD0.xy;
    }
    vec2 _324 = _323 * paintLook.x;
    vec2 _330;
    if (_317)
    {
        _330 = _294.zy;
    }
    else
    {
        _330 = _294.xy;
    }
    vec2 _331 = _330 * paintLook.x;
    vec2 _337;
    if (_317)
    {
        _337 = _295.zy;
    }
    else
    {
        _337 = _295.xy;
    }
    vec2 _338 = _337 * paintLook.x;
    float _339 = _293.y;
    float _340 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _339);
    float _341 = 1.0 - _340;
    float _342 = _308.x;
    float _344 = _308.y;
    vec2 _351 = vec2((_342 * 0.800000011920928955078125) - (_344 * 0.60000002384185791015625), (_342 * 0.60000002384185791015625) + (_344 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _352 = _310.x;
    float _354 = _310.y;
    vec2 _361 = vec2((_352 * 0.800000011920928955078125) - (_354 * 0.60000002384185791015625), (_352 * 0.60000002384185791015625) + (_354 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _362 = _312.x;
    float _364 = _312.y;
    vec2 _371 = vec2((_362 * 0.800000011920928955078125) - (_364 * 0.60000002384185791015625), (_362 * 0.60000002384185791015625) + (_364 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _283[5];
    _283[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _283[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _283[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _283[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _283[0] = clamp((((1.0 - _283[1]) - _283[2]) - _283[3]) - _283[4], 0.0, 1.0);
    float _401;
    float _404;
    _401 = paintLayers[3].w;
    _404 = 0.0;
    vec4 _284[5];
    vec3 _285[5];
    vec3 _286[5];
    float _402;
    float _405;
    for (int _406 = 0; _406 < 5; _401 = _402, _404 = _405, _406++)
    {
        _284[_406] = vec4(0.0);
        _285[_406] = vec3(0.0);
        _286[_406] = vec3(1.0);
        if (_283[_406] > 0.0040000001899898052215576171875)
        {
            vec4 _458;
            if (_341 < 1.0)
            {
                vec4 _457;
                do
                {
                    if (_406 == 0)
                    {
                        _457 = textureGrad(texture0, _308, _310, _312);
                        break;
                    }
                    if (_406 == 1)
                    {
                        _457 = textureGrad(texture1, _308, _310, _312);
                        break;
                    }
                    if (_406 == 2)
                    {
                        _457 = textureGrad(texture2, _308, _310, _312);
                        break;
                    }
                    if (_406 == 3)
                    {
                        _457 = textureGrad(texture3, _308, _310, _312);
                        break;
                    }
                    _457 = textureGrad(texture4, _308, _310, _312);
                    break;
                } while(false);
                _458 = _457;
            }
            else
            {
                _458 = vec4(0.0);
            }
            vec4 _498;
            if (_341 > 0.0)
            {
                vec4 _497;
                do
                {
                    if (_406 == 0)
                    {
                        _497 = textureGrad(texture0, _324, _331, _338);
                        break;
                    }
                    if (_406 == 1)
                    {
                        _497 = textureGrad(texture1, _324, _331, _338);
                        break;
                    }
                    if (_406 == 2)
                    {
                        _497 = textureGrad(texture2, _324, _331, _338);
                        break;
                    }
                    if (_406 == 3)
                    {
                        _497 = textureGrad(texture3, _324, _331, _338);
                        break;
                    }
                    _497 = textureGrad(texture4, _324, _331, _338);
                    break;
                } while(false);
                _498 = _497;
            }
            else
            {
                _498 = vec4(0.0);
            }
            _284[_406] = mix(_458, _498, vec4(_341));
            vec4 _535;
            do
            {
                if (_406 == 0)
                {
                    _535 = textureGrad(texture0, _351, _361, _371);
                    break;
                }
                if (_406 == 1)
                {
                    _535 = textureGrad(texture1, _351, _361, _371);
                    break;
                }
                if (_406 == 2)
                {
                    _535 = textureGrad(texture2, _351, _361, _371);
                    break;
                }
                if (_406 == 3)
                {
                    _535 = textureGrad(texture3, _351, _361, _371);
                    break;
                }
                _535 = textureGrad(texture4, _351, _361, _371);
                break;
            } while(false);
            _284[_406].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _535.z));
            vec2 _546 = ((_458.xy * 2.0) - vec2(1.0)) * (_340 * 2.0);
            vec2 _551 = ((_498.xy * 2.0) - vec2(1.0)) * (_341 * 2.0);
            vec3 _564;
            if (_317)
            {
                _564 = vec3(0.0, _551.yx);
            }
            else
            {
                _564 = vec3(_551, 0.0);
            }
            _285[_406] = vec3(_546.x, 0.0, _546.y) + _564;
            float _1292;
            if (_406 == 3)
            {
                float _569 = length(_294);
                float _570 = length(_295);
                float _574 = max(min(_569, _570), max(_569, _570) * 0.300000011920928955078125);
                vec2 _578 = pass_TEXCOORD0.xz - paintSand[0].xy;
                vec2 _602;
                if (paintSand[1].x > 0.0)
                {
                    vec2 _586 = abs(_578 - paintSand[0].zw);
                    _602 = textureLod(texture5, _578 * paintSand[1].x, 0.0).xy * (1.0 - smoothstep(0.85000002384185791015625, 1.0, max(_586.x, _586.y) / paintSand[1].y));
                }
                else
                {
                    _602 = vec2(0.0);
                }
                float _604 = smoothstep(0.0500000007450580596923828125, 0.60000002384185791015625, _602.x);
                float _606 = (1.0 - _604) * _340;
                vec2 _1011;
                float _1012;
                if (_606 > 0.0)
                {
                    vec3 _1003;
                    do
                    {
                        vec2 _615 = pass_TEXCOORD0.xz * 1.0499999523162841796875;
                        vec2 _616 = floor(_615);
                        ivec2 _617 = ivec2(_616);
                        vec2 _618 = _615 - _616;
                        vec2 _622 = (_618 * _618) * (vec2(3.0) - (_618 * 2.0));
                        uint _633 = ((uint(_617.x) * 73856093u) ^ (uint(_617.y) * 19349663u)) ^ 250478373u;
                        uint _636 = (_633 ^ (_633 >> 15u)) * 2246822519u;
                        uint _639 = (_636 ^ (_636 >> 13u)) * 3266489917u;
                        float _644 = float((_639 ^ (_639 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _645 = _617 + ivec2(1, 0);
                        uint _653 = ((uint(_645.x) * 73856093u) ^ (uint(_645.y) * 19349663u)) ^ 250478373u;
                        uint _656 = (_653 ^ (_653 >> 15u)) * 2246822519u;
                        uint _659 = (_656 ^ (_656 >> 13u)) * 3266489917u;
                        float _664 = float((_659 ^ (_659 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _665 = _617 + ivec2(0, 1);
                        uint _673 = ((uint(_665.x) * 73856093u) ^ (uint(_665.y) * 19349663u)) ^ 250478373u;
                        uint _676 = (_673 ^ (_673 >> 15u)) * 2246822519u;
                        uint _679 = (_676 ^ (_676 >> 13u)) * 3266489917u;
                        float _684 = float((_679 ^ (_679 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _687 = _617 + ivec2(1);
                        uint _695 = ((uint(_687.x) * 73856093u) ^ (uint(_687.y) * 19349663u)) ^ 250478373u;
                        uint _698 = (_695 ^ (_695 >> 15u)) * 2246822519u;
                        uint _701 = (_698 ^ (_698 >> 13u)) * 3266489917u;
                        float _707 = ((_644 - _664) - _684) + (float((_701 ^ (_701 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _708 = _664 - _644;
                        float _709 = _684 - _644;
                        float _716 = _622.x;
                        float _719 = _622.y;
                        float _726 = ((((_644 + (_708 * _716)) + (_709 * _719)) + ((_707 * _716) * _719)) * 2.0) - 1.0;
                        vec2 _730 = pass_TEXCOORD0.xz * 3.099999904632568359375;
                        vec2 _731 = floor(_730);
                        ivec2 _732 = ivec2(_731);
                        vec2 _733 = _730 - _731;
                        vec2 _737 = (_733 * _733) * (vec2(3.0) - (_733 * 2.0));
                        uint _748 = ((uint(_732.x) * 73856093u) ^ (uint(_732.y) * 19349663u)) ^ 417463955u;
                        uint _751 = (_748 ^ (_748 >> 15u)) * 2246822519u;
                        uint _754 = (_751 ^ (_751 >> 13u)) * 3266489917u;
                        float _759 = float((_754 ^ (_754 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _760 = _732 + ivec2(1, 0);
                        uint _768 = ((uint(_760.x) * 73856093u) ^ (uint(_760.y) * 19349663u)) ^ 417463955u;
                        uint _771 = (_768 ^ (_768 >> 15u)) * 2246822519u;
                        uint _774 = (_771 ^ (_771 >> 13u)) * 3266489917u;
                        float _779 = float((_774 ^ (_774 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _780 = _732 + ivec2(0, 1);
                        uint _788 = ((uint(_780.x) * 73856093u) ^ (uint(_780.y) * 19349663u)) ^ 417463955u;
                        uint _791 = (_788 ^ (_788 >> 15u)) * 2246822519u;
                        uint _794 = (_791 ^ (_791 >> 13u)) * 3266489917u;
                        float _799 = float((_794 ^ (_794 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _802 = _732 + ivec2(1);
                        uint _810 = ((uint(_802.x) * 73856093u) ^ (uint(_802.y) * 19349663u)) ^ 417463955u;
                        uint _813 = (_810 ^ (_810 >> 15u)) * 2246822519u;
                        uint _816 = (_813 ^ (_813 >> 13u)) * 3266489917u;
                        float _822 = ((_759 - _779) - _799) + (float((_816 ^ (_816 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _823 = _779 - _759;
                        float _824 = _799 - _759;
                        float _831 = _737.x;
                        float _834 = _737.y;
                        float _841 = ((((_759 + (_823 * _831)) + (_824 * _834)) + ((_822 * _831) * _834)) * 2.0) - 1.0;
                        vec2 _857 = ((paintSand[1].zw * vec2(10.5263156890869140625)) + (vec3((((_618 * 6.0) * (vec2(1.0) - _618)) * (vec2(_708, _709) + (_622.yx * _707))) * 2.0, _726).xy * 1.5750000476837158203125)) + (vec3((((_733 * 6.0) * (vec2(1.0) - _733)) * (vec2(_823, _824) + (_737.yx * _822))) * 2.0, _841).xy * 0.99199998378753662109375);
                        float _862 = abs(dot(_857, _309)) + abs(dot(_857, _311));
                        float _864 = 1.0 - smoothstep(0.25, 0.699999988079071044921875, _862);
                        if (_864 <= 0.0)
                        {
                            _1003 = vec3(0.0, 0.0, 0.4000000059604644775390625);
                            break;
                        }
                        vec2 _868 = pass_TEXCOORD0.xz * 0.800000011920928955078125;
                        vec2 _869 = floor(_868);
                        ivec2 _870 = ivec2(_869);
                        vec2 _871 = _868 - _869;
                        vec2 _875 = (_871 * _871) * (vec2(3.0) - (_871 * 2.0));
                        uint _883 = ((uint(_870.x) * 73856093u) ^ (uint(_870.y) * 19349663u)) ^ 584449537u;
                        uint _886 = (_883 ^ (_883 >> 15u)) * 2246822519u;
                        uint _889 = (_886 ^ (_886 >> 13u)) * 3266489917u;
                        float _894 = float((_889 ^ (_889 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _895 = _870 + ivec2(1, 0);
                        uint _903 = ((uint(_895.x) * 73856093u) ^ (uint(_895.y) * 19349663u)) ^ 584449537u;
                        uint _906 = (_903 ^ (_903 >> 15u)) * 2246822519u;
                        uint _909 = (_906 ^ (_906 >> 13u)) * 3266489917u;
                        float _914 = float((_909 ^ (_909 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _915 = _870 + ivec2(0, 1);
                        uint _923 = ((uint(_915.x) * 73856093u) ^ (uint(_915.y) * 19349663u)) ^ 584449537u;
                        uint _926 = (_923 ^ (_923 >> 15u)) * 2246822519u;
                        uint _929 = (_926 ^ (_926 >> 13u)) * 3266489917u;
                        float _934 = float((_929 ^ (_929 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _937 = _870 + ivec2(1);
                        uint _945 = ((uint(_937.x) * 73856093u) ^ (uint(_937.y) * 19349663u)) ^ 584449537u;
                        uint _948 = (_945 ^ (_945 >> 15u)) * 2246822519u;
                        uint _951 = (_948 ^ (_948 >> 13u)) * 3266489917u;
                        float _959 = _875.x;
                        float _963 = _875.y;
                        float _975 = 0.4000000059604644775390625 + (0.60000002384185791015625 * clamp(((((((_894 + ((_914 - _894) * _959)) + ((_934 - _894) * _963)) + (((((_894 - _914) - _934) + (float((_951 ^ (_951 >> 16u)) >> 8u) * 5.9604644775390625e-08)) * _959) * _963)) * 2.0) - 1.0) * 0.89999997615814208984375) + 0.550000011920928955078125, 0.0, 1.0));
                        float _976 = fract(((dot(pass_TEXCOORD0.xz, paintSand[1].zw) * 10.5263156890869140625) + (_726 * 1.5)) + (_841 * 0.319999992847442626953125));
                        float _978 = clamp(_976 * 1.470588207244873046875, 0.0, 1.0);
                        float _983 = max(0.0500000007450580596923828125, _862 * 0.5);
                        float _986 = smoothstep(0.680000007152557373046875 - _983, 0.680000007152557373046875 + _983, _976);
                        float _988 = 1.0 - clamp((_976 - 0.680000007152557373046875) * 3.125, 0.0, 1.0);
                        vec2 _997 = _857 * (((mix(_978 * 2.94117641448974609375, _988 * (-6.25), _986) * 0.0089999996125698089599609375) * _975) * _864);
                        _1003 = vec3(_997, mix(0.4000000059604644775390625, mix(_978 * _978, _988 * _988, _986), _975 * _864));
                        break;
                    } while(false);
                    vec3 _1004 = _1003 * _606;
                    _1011 = _1004.xy;
                    _1012 = 1.0 + ((_1004.z - (0.4000000059604644775390625 * _606)) * 0.119999997317790985107421875);
                }
                else
                {
                    _1011 = vec2(0.0);
                    _1012 = 1.0;
                }
                float _1016 = (_604 * mix(0.25, 1.0, _602.y)) * _339;
                float _1019 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _574 * 33.33333587646484375);
                vec3 _1140;
                if (_1019 > 0.0)
                {
                    vec2 _1024 = pass_TEXCOORD0.xz * vec2(33.33333587646484375);
                    vec2 _1025 = floor(_1024);
                    ivec2 _1026 = ivec2(_1025);
                    vec2 _1027 = _1024 - _1025;
                    vec2 _1031 = (_1027 * _1027) * (vec2(3.0) - (_1027 * 2.0));
                    uint _1042 = ((uint(_1026.x) * 73856093u) ^ (uint(_1026.y) * 19349663u)) ^ 918420701u;
                    uint _1045 = (_1042 ^ (_1042 >> 15u)) * 2246822519u;
                    uint _1048 = (_1045 ^ (_1045 >> 13u)) * 3266489917u;
                    float _1053 = float((_1048 ^ (_1048 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1054 = _1026 + ivec2(1, 0);
                    uint _1062 = ((uint(_1054.x) * 73856093u) ^ (uint(_1054.y) * 19349663u)) ^ 918420701u;
                    uint _1065 = (_1062 ^ (_1062 >> 15u)) * 2246822519u;
                    uint _1068 = (_1065 ^ (_1065 >> 13u)) * 3266489917u;
                    float _1073 = float((_1068 ^ (_1068 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1074 = _1026 + ivec2(0, 1);
                    uint _1082 = ((uint(_1074.x) * 73856093u) ^ (uint(_1074.y) * 19349663u)) ^ 918420701u;
                    uint _1085 = (_1082 ^ (_1082 >> 15u)) * 2246822519u;
                    uint _1088 = (_1085 ^ (_1085 >> 13u)) * 3266489917u;
                    float _1093 = float((_1088 ^ (_1088 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1096 = _1026 + ivec2(1);
                    uint _1104 = ((uint(_1096.x) * 73856093u) ^ (uint(_1096.y) * 19349663u)) ^ 918420701u;
                    uint _1107 = (_1104 ^ (_1104 >> 15u)) * 2246822519u;
                    uint _1110 = (_1107 ^ (_1107 >> 13u)) * 3266489917u;
                    float _1116 = ((_1053 - _1073) - _1093) + (float((_1110 ^ (_1110 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1117 = _1073 - _1053;
                    float _1118 = _1093 - _1053;
                    float _1125 = _1031.x;
                    float _1128 = _1031.y;
                    _1140 = vec3((((_1027 * 6.0) * (vec2(1.0) - _1027)) * (vec2(_1117, _1118) + (_1031.yx * _1116))) * 2.0, ((((_1053 + (_1117 * _1125)) + (_1118 * _1128)) + ((_1116 * _1125) * _1128)) * 2.0) - 1.0) * _1019;
                }
                else
                {
                    _1140 = vec3(0.0);
                }
                float _1147 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _574 * 249.9999847412109375);
                vec3 _1268;
                if (_1147 > 0.0)
                {
                    vec2 _1152 = pass_TEXCOORD0.xz * vec2(249.9999847412109375);
                    vec2 _1153 = floor(_1152);
                    ivec2 _1154 = ivec2(_1153);
                    vec2 _1155 = _1152 - _1153;
                    vec2 _1159 = (_1155 * _1155) * (vec2(3.0) - (_1155 * 2.0));
                    uint _1170 = ((uint(_1154.x) * 73856093u) ^ (uint(_1154.y) * 19349663u)) ^ 1419377447u;
                    uint _1173 = (_1170 ^ (_1170 >> 15u)) * 2246822519u;
                    uint _1176 = (_1173 ^ (_1173 >> 13u)) * 3266489917u;
                    float _1181 = float((_1176 ^ (_1176 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1182 = _1154 + ivec2(1, 0);
                    uint _1190 = ((uint(_1182.x) * 73856093u) ^ (uint(_1182.y) * 19349663u)) ^ 1419377447u;
                    uint _1193 = (_1190 ^ (_1190 >> 15u)) * 2246822519u;
                    uint _1196 = (_1193 ^ (_1193 >> 13u)) * 3266489917u;
                    float _1201 = float((_1196 ^ (_1196 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1202 = _1154 + ivec2(0, 1);
                    uint _1210 = ((uint(_1202.x) * 73856093u) ^ (uint(_1202.y) * 19349663u)) ^ 1419377447u;
                    uint _1213 = (_1210 ^ (_1210 >> 15u)) * 2246822519u;
                    uint _1216 = (_1213 ^ (_1213 >> 13u)) * 3266489917u;
                    float _1221 = float((_1216 ^ (_1216 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1224 = _1154 + ivec2(1);
                    uint _1232 = ((uint(_1224.x) * 73856093u) ^ (uint(_1224.y) * 19349663u)) ^ 1419377447u;
                    uint _1235 = (_1232 ^ (_1232 >> 15u)) * 2246822519u;
                    uint _1238 = (_1235 ^ (_1235 >> 13u)) * 3266489917u;
                    float _1244 = ((_1181 - _1201) - _1221) + (float((_1238 ^ (_1238 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1245 = _1201 - _1181;
                    float _1246 = _1221 - _1181;
                    float _1253 = _1159.x;
                    float _1256 = _1159.y;
                    _1268 = vec3((((_1155 * 6.0) * (vec2(1.0) - _1155)) * (vec2(_1245, _1246) + (_1159.yx * _1244))) * 2.0, ((((_1181 + (_1245 * _1253)) + (_1246 * _1256)) + ((_1244 * _1253) * _1256)) * 2.0) - 1.0) * _1147;
                }
                else
                {
                    _1268 = vec3(0.0);
                }
                vec2 _1271 = (_1011 + (_1140.xy * mix(0.02999999932944774627685546875, 0.119999997317790985107421875, _1016))) + (_1268.xy * 0.100000001490116119384765625);
                float _1282 = smoothstep(0.0500000007450580596923828125, 0.75, _602.y + ((_1140.z * 0.1500000059604644775390625) * _602.y));
                _286[_406] = mix(vec3(1.0), vec3(0.4699999988079071044921875, 0.439999997615814208984375, 0.4199999868869781494140625), vec3(_1282)) * (_1012 + ((_1268.z * 0.0500000007450580596923828125) + (_1140.z * mix(0.014999999664723873138427734375, 0.0500000007450580596923828125, _1016))));
                _285[_406] += vec3(_1271.x, 0.0, _1271.y);
                _1292 = mix(paintLayers[3].w, 0.62000000476837158203125, _1282);
            }
            else
            {
                _1292 = _401;
            }
            _402 = _1292;
            _405 = max(_404, _284[_406].w + (_283[_406] * 1.60000002384185791015625));
        }
        else
        {
            _402 = _401;
            _405 = _404;
        }
    }
    vec2 _1300;
    vec3 _1303;
    vec3 _1305;
    float _1307;
    _1300 = vec2(0.0);
    _1303 = vec3(0.0);
    _1305 = vec3(0.0);
    _1307 = 0.0;
    vec2 _1301;
    vec3 _1304;
    vec3 _1306;
    float _1308;
    for (int _1309 = 0; _1309 < 5; _1300 = _1301, _1303 = _1304, _1305 = _1306, _1307 = _1308, _1309++)
    {
        float _1328;
        if (_283[_1309] > 0.0040000001899898052215576171875)
        {
            _1328 = max(((_284[_1309].w + (_283[_1309] * 1.60000002384185791015625)) - _404) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _1328 = 0.0;
        }
        _1304 = _1303 + ((paintLayers[_1309].xyz * _286[_1309]) * ((_284[_1309].z * 2.0) * _1328));
        _1306 = _1305 + (_285[_1309] * _1328);
        float _1349;
        if (_1309 == 3)
        {
            _1349 = _401;
        }
        else
        {
            _1349 = paintLayers[_1309].w;
        }
        _1301 = _1300 + (vec2(_1349, _284[_1309].w) * _1328);
        _1308 = _1307 + _1328;
    }
    float _1354 = max(_1307, 9.9999997473787516355514526367188e-05);
    float _1357 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _1358 = vec3(_1354);
    float _1360 = 1.0 - _1357;
    vec3 _1363 = normalize(_293 - ((_1305 / _1358) * _1360));
    float _1372 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _1300.y / _1354)), 1.0, _1357);
    float _1381;
    if (_283[0] > 0.0040000001899898052215576171875)
    {
        _1381 = 0.5 + _284[0].z;
    }
    else
    {
        _1381 = 1.0;
    }
    vec3 _1383;
    _1383 = vec3(0.0);
    for (int _1386 = 0; _1386 < 5; )
    {
        _1383 += (max((pow(max(paintLayers[_1386].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _283[_1386]);
        _1386++;
        continue;
    }
    vec3 _1411 = clamp((pass_TEXCOORD2.xyz - (_1383 * _1360)) / vec3(max(_1357, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _1419 = mix(_1303 / _1358, (_1411 * ((_1411 * ((_1411 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _1381, vec3(_1357));
    vec3 _1425 = normalize(viewPos - pass_TEXCOORD0);
    float _1438;
    if ((surfaceMaps & 1) != 0)
    {
        _1438 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _1438 = surfaceNumbers.x;
    }
    float _1439 = clamp(mix(_1300.x / _1354, 1.0, _1357), 0.07999999821186065673828125, 1.0);
    vec3 _1440 = dFdx(_1363);
    vec3 _1441 = dFdy(_1363);
    float _1446 = _1439 * _1439;
    float _1452 = sqrt(sqrt(clamp((_1446 * _1446) + min(0.25 * (dot(_1440, _1440) + dot(_1441, _1441)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1454 = _1419 * (1.0 - _1438);
    vec3 _1462 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1419, vec3(_1438)) * _1360;
    vec3 _1467 = normalize(sunDirection);
    float _1468 = _1452 * _1452;
    float _1469 = max(_1468, 0.02999999932944774627685546875);
    vec3 _1470 = _1363 * _1363;
    float _1476 = _1470.x;
    float _1483 = _1470.y;
    float _1491 = _1470.z;
    vec3 _1494 = (((ambientCube[int(_1363.x < 0.0)] * _1476) + (ambientCube[(_1363.y < 0.0) ? 3 : 2] * _1483)) + (ambientCube[(_1363.z < 0.0) ? 5 : 4] * _1491)).xyz;
    float _1539;
    vec3 _1540;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1503 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1508 = _293 * _293;
        vec3 _1533 = ((_1503 * _1503) * bakedRange) * clamp(_1494 / max((((ambientCube[int(_313 < 0.0)] * _1508.x) + (ambientCube[(_339 < 0.0) ? 3 : 2] * _1508.y)) + (ambientCube[(_315 < 0.0) ? 5 : 4] * _1508.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1539 = clamp(dot(_1533, vec3(0.333000004291534423828125)) / max(dot(_1494, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1540 = _1533;
    }
    else
    {
        _1539 = 1.0;
        _1540 = _1494;
    }
    vec3 _1549 = -_1363;
    vec3 _1570 = (((ambientCube[int(_1549.x < 0.0)] * _1476) + (ambientCube[(_1549.y < 0.0) ? 3 : 2] * _1483)) + (ambientCube[(_1549.z < 0.0) ? 5 : 4] * _1491)).xyz;
    vec3 _1577 = reflect(-_1425, _1363);
    vec4 _1579 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1452) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1580 = _1579.x;
    vec2 _1590 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1580 * _1580, exp2((-9.27999973297119140625) * max(dot(_1363, _1425), 0.001000000047497451305389404296875))) * _1580) + _1579.y)) + _1579.zw;
    vec3 _1649;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1608 = _1577 * _1577;
            _1649 = (((ambientCube[int(_1577.x < 0.0)] * _1608.x) + (ambientCube[(_1577.y < 0.0) ? 3 : 2] * _1608.y)) + (ambientCube[(_1577.z < 0.0) ? 5 : 4] * _1608.z)).xyz;
            break;
        }
        float _1637 = _1577.y;
        _1649 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1637, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1468, 0.0199999995529651641845703125 + _1468, _1637)));
        break;
    } while(false);
    vec3 _1653 = ((((_1540 * (1.0 + (surfaceMoreSky + (_1357 * paintLook.z)))) + (_1570 * (_1357 * paintLook.w))) * _1454) + ((_1649 * _1539) * ((_1462 * _1590.x) + vec3(_1590.y * clamp(50.0 * _1462.y, 0.0, 1.0))))) * _1372;
    vec3 _1663;
    if (surfaceGlow.w > 0.0)
    {
        _1663 = _1653 + (((_1570 * surfaceGlow.w) * _1454) * _1372);
    }
    else
    {
        _1663 = _1653;
    }
    vec3 _2005;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1912;
        do
        {
            vec3 _1678 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1679 = dFdx(_1678);
            vec3 _1680 = dFdy(_1678);
            if (shadowsEnabled == 0)
            {
                _1912 = 0.0;
                break;
            }
            float _1686 = dot(_293, _1467);
            if (_1686 <= 0.0)
            {
                _1912 = 1.0;
                break;
            }
            float _1690 = _1678.z;
            if (_1690 > 1.0)
            {
                _1912 = 0.0;
                break;
            }
            float _1697 = 1.0 - (32.0 * shadowTexel);
            vec2 _1701 = _1678.xy - vec2(0.5);
            vec2 _1706 = abs((_1701 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1710 = max(_1706.x, _1706.y) * 2.0;
            bool _1717;
            if (_1710 >= _1697)
            {
                _1717 = shadowCount > 1;
            }
            else
            {
                _1717 = false;
            }
            int _1718 = int(_1717);
            bool _1719 = false;
            bool _1720 = true;
            float _1736;
            if (!_1717)
            {
                _1736 = _1710;
            }
            else
            {
                vec2 _1731 = abs((_1701 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1736 = max(_1731.x, _1731.y) * 2.0;
            }
            if (_1736 >= _1697)
            {
                _1912 = 0.0;
                break;
            }
            float _1744 = sqrt(1.0 - min(_1686 * _1686, 1.0)) / _1686;
            float _1745 = _1679.x;
            float _1746 = _1680.y;
            float _1748 = _1679.y;
            float _1749 = _1680.x;
            float _1752 = _1679.z;
            float _1754 = _1680.z;
            vec3 _1787 = vec3(_1679.xy * shadowAreas[_1718].x, _1752);
            vec3 _1792 = vec3(_1680.xy * shadowAreas[_1718].x, _1754);
            int _1795 = 0;
            int _1796 = 0;
            float _1802 = shadowTexel * 0.75;
            float _1803 = _1690 - ((shadowTexelDepth / shadowAreas[_1718].x) * (1.0 + (2.5 * min(max(_1744, min(((length(vec2((_1752 * _1746) - (_1748 * _1754), (_1745 * _1754) - (_1752 * _1749))) / max(abs((_1745 * _1746) - (_1748 * _1749)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_1744 * 1.5) + 1.0)), 5.0))));
            vec2 _1809 = abs(_1787.xy) + abs(_1792.xy);
            float _1813 = max(max(_1809.x, _1809.y), 1.0000000116860974230803549289703e-07);
            float _1816 = min(1.0, (10.0 * shadowTexel) / _1813);
            float _1817 = 0.560000002384185791015625 * _1816;
            vec3 _1818 = _1787 * _1817;
            float _1819 = 0.189999997615814208984375 * _1816;
            vec3 _1820 = _1787 * _1819;
            vec3 _1821 = _1792 * _1817;
            vec3 _1822 = _1792 * _1819;
            float _1824 = shadowTexel * (-0.75);
            vec3 _1826 = (_1820 + _1821) + vec3(_1824, _1824, 0.0);
            vec2 _1830 = vec2(float(_1718 - 2 * (_1718 / 2)), 0.0) + vec3(((_1701 * shadowAreas[_1718].x) + vec2(0.5)) + shadowAreas[_1718].yz, _1803).xy;
            vec3 _1843 = (_1818 - _1822) + vec3(_1802, _1824, 0.0);
            vec3 _1857 = (_1822 - _1818) + vec3(_1824, _1802, 0.0);
            vec3 _1871 = (vec3(_1802, _1802, 0.0) - _1820) - _1821;
            float _1884 = 2.5 * shadowTexel;
            float _1895 = clamp(((((((textureLod(shadowMap, vec3((_1830 + _1826.xy) * shadowSpace, _1803 + min(_1826.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1830 + _1843.xy) * shadowSpace, _1803 + min(_1843.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1830 + _1857.xy) * shadowSpace, _1803 + min(_1857.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1830 + _1871.xy) * shadowSpace, _1803 + min(_1871.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1884 / clamp(1.5 * _1813, shadowTexel * 0.3125, _1884), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1896 = 2;
            int _1897 = 1;
            float _1911;
            if ((_1717 ? 2 : 1) < shadowCount)
            {
                _1911 = 1.0 - _1895;
            }
            else
            {
                _1911 = (1.0 - _1895) * clamp((_1697 - _1736) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1912 = _1911;
            break;
        } while(false);
        float _1917 = max(min(0.20000000298023223876953125, _1467.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _1925 = dot(_1363, _1467);
        vec3 _1928 = normalize(_1467 + _1425);
        vec3 _1929 = cross(_1363, _1928);
        float _1931 = clamp(dot(_1467, _1928), 0.0, 1.0);
        float _1934 = clamp(dot(_1363, _1928), 0.0, 1.0) * _1469;
        float _1938 = _1469 / (dot(_1929, _1929) + (_1934 * _1934));
        float _2001;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2001 = 1.0;
                break;
            }
            vec2 _1978 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1980 = abs(_1978 - vec2(0.5));
            _2001 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1978, 0.0).x, clamp((0.5 - max(_1980.x, _1980.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2005 = _1663 + ((((sunColor * clamp(_1925, 0.0, 1.0)) * (_1454 + (_1462 * min((_1938 * _1938) / (max(_1931 * _1931, 0.100000001490116119384765625) * ((_1469 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1454) * (surfaceGlow.w * clamp(-_1925, 0.0, 1.0)))) * (((1.0 - _1912) * (smoothstep(0.0, _1917, dot(_293, _1467)) * smoothstep(0.0, _1917 * 0.5, dot(normalize(_303), _1467)))) * _2001));
    }
    else
    {
        _2005 = _1663;
    }
    vec3 _2007;
    _2007 = _2005;
    vec3 _2008;
    int _2010 = 0;
    for (;;)
    {
        bool _2020;
        if (_2010 < 32)
        {
            _2020 = _2010 < lightCount;
        }
        else
        {
            _2020 = false;
        }
        if (_2020)
        {
            vec3 _2025 = lightPlace[_2010].xyz - pass_TEXCOORD0;
            float _2026 = dot(_2025, _2025);
            float _2029 = lightPlace[_2010].w * lightPlace[_2010].w;
            if (_2026 < _2029)
            {
                int _2041 = int(lightColor[_2010].w) & 3;
                vec3 _2054;
                if (_2041 >= 2)
                {
                    _2054 = _2025 + (lightSide[_2010].xyz * clamp((-dot(_2025, lightSide[_2010].xyz)) / max(dot(lightSide[_2010].xyz, lightSide[_2010].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2054 = _2025;
                }
                float _2055 = dot(_2054, _2054);
                vec3 _2058 = _2054 * inversesqrt(max(_2055, 9.9999999747524270787835121154785e-07));
                float _2059 = _2026 / _2029;
                float _2062 = clamp(1.0 - (_2059 * _2059), 0.0, 1.0);
                float _2068 = (_2062 * _2062) / max(_2055, max(lightAim[_2010].w * lightAim[_2010].w, 0.00999999977648258209228515625));
                float _2092;
                if (_2041 == 1)
                {
                    float _2080 = clamp((dot(-_2058, lightAim[_2010].xyz) - lightSide[_2010].x) * lightSide[_2010].y, 0.0, 1.0);
                    _2092 = _2068 * (_2080 * _2080);
                }
                else
                {
                    float _2091;
                    if (_2041 == 2)
                    {
                        _2091 = _2068 * clamp(-dot(_2058, lightAim[_2010].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2091 = _2068;
                    }
                    _2092 = _2091;
                }
                bvec3 _2101 = bvec3((int(lightColor[_2010].w) & 64) != 0);
                vec3 _2106 = normalize(_2058 + _1425);
                vec3 _2107 = cross(_1363, _2106);
                float _2109 = clamp(dot(_2058, _2106), 0.0, 1.0);
                float _2112 = clamp(dot(_1363, _2106), 0.0, 1.0) * _1469;
                float _2116 = _1469 / (dot(_2107, _2107) + (_2112 * _2112));
                _2008 = _2007 + ((min(lightColor[_2010].xyz * _2092, vec3(1000.0)) * clamp(dot(_1363, _2058), 0.0, 1.0)) * (vec3(_2101.x ? vec3(0.0).x : _1454.x, _2101.y ? vec3(0.0).y : _1454.y, _2101.z ? vec3(0.0).z : _1454.z) + (_1462 * min((_2116 * _2116) / (max(_2109 * _2109, 0.100000001490116119384765625) * ((_1469 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _2008 = _2007;
            }
            _2007 = _2008;
            _2010++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2148;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2141 = texture(texture5, pass_TEXCOORD1).xyz;
        _2148 = surfaceGlow.xyz * (_2141 * ((_2141 * ((_2141 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2148 = surfaceGlow.xyz;
    }
    vec3 _2152 = (_2007 + _2148) * exposure;
    vec3 _2225;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2225 = _2152;
            break;
        }
        vec3 _2160 = pass_TEXCOORD0 - viewPos;
        float _2162 = max(length(_2160), 0.001000000047497451305389404296875);
        float _2164 = dot(_2160, sunDirection) / _2162;
        float _2167 = airAhead * airAhead;
        float _2173 = inversesqrt(max((1.0 + _2167) - ((2.0 * airAhead) * _2164), 9.9999997473787516355514526367188e-05));
        float _2202 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2205 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2206 = _2205 - _2202;
        float _2220;
        if (abs(_2206) > 0.001000000047497451305389404296875)
        {
            _2220 = (exp(-_2202) - exp(-_2205)) / _2206;
        }
        else
        {
            _2220 = exp(-_2202);
        }
        _2225 = mix(((airEven * (1.0 + (_2164 * _2164))) + (airForward * ((((1.0 - _2167) * _2173) * _2173) * _2173))) + airAround, _2152, exp((-airHides) * (_2162 * _2220)));
        break;
    } while(false);
    vec3 _2263;
    if (isUnbounded != 0)
    {
        _2263 = _2225;
    }
    else
    {
        vec3 _2262;
        do
        {
            float _2238 = max(_2225.x, max(_2225.y, _2225.z));
            if (_2238 < 0.7599999904632568359375)
            {
                _2262 = _2225;
                break;
            }
            float _2244 = 1.0 - (0.0576000027358531951904296875 / (_2238 + (-0.519999980926513671875)));
            _2262 = mix(mix(vec3(_2244), (_2225 * _2244) / vec3(_2238), vec3(1.0 / ((0.1500000059604644775390625 * (_2238 - _2244)) + 1.0))), mix(_2225, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2225, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2225)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2263 = _2262;
    }
    bool _2268;
    vec3 _2286;
    do
    {
        _2268 = mistAhead.w <= 0.0;
        if (_2268)
        {
            _2286 = viewPos;
            break;
        }
        vec3 _2273 = pass_TEXCOORD0 - mistEye;
        _2286 = mistEye + (_2273 * min(1.0 / max(dot(_2273, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2358;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2358 = _2263;
            break;
        }
        vec3 _2294 = pass_TEXCOORD0 - _2286;
        float _2299 = sqrt(dot(_2294, _2294) * dot(sunDirection.xz, sunDirection.xz));
        float _2308;
        if (_2299 > 9.9999997473787516355514526367188e-05)
        {
            _2308 = clamp(dot(_2294.xz, sunDirection.xz) / _2299, 0.0, 1.0);
        }
        else
        {
            _2308 = 0.0;
        }
        float _2335 = max((_2286.y - fogFloor) * fogThinning, -4.0);
        float _2338 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2339 = _2338 - _2335;
        float _2353;
        if (abs(_2339) > 0.001000000047497451305389404296875)
        {
            _2353 = (exp(-_2335) - exp(-_2338)) / _2339;
        }
        else
        {
            _2353 = exp(-_2335);
        }
        _2358 = mix(mix(fogColor, fogSunColor, vec3(_2308)) + (fogGlow * pow(clamp(dot(normalize(_2294), sunDirection), 0.0, 1.0), 12.0)), _2263, vec3(exp(((-fogThickness) * length(_2294)) * _2353)));
        break;
    } while(false);
    vec3 _2492;
    do
    {
        if (_2268)
        {
            _2492 = _2358;
            break;
        }
        vec3 _2365 = pass_TEXCOORD0 - mistEye;
        float _2369 = dot(_2365, mistAhead.xyz);
        vec2 _2383 = vec2(0.5) + ((vec2(dot(_2365, mistAcross.xyz), dot(_2365, mistUpward.xyz)) * 0.5) / vec2(max(_2369, 9.9999997473787516355514526367188e-05)));
        float _2391 = sqrt(clamp(_2369 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2394 = floor(_2391 + (-0.5));
        float _2395 = (_2391 - 1.0) - _2394;
        float _2396 = _2394 - 1.0;
        vec4 _2421;
        do
        {
            if (_2396 < 0.0)
            {
                _2421 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2411 = mistTile.xy * 0.5;
            _2421 = textureLod(mistMap, (vec2(_2396 - mistTile.z * trunc(_2396 / mistTile.z), floor(_2396 / mistTile.z)) + clamp(_2383, _2411, vec2(1.0) - _2411)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2422 = 0.5 - _2395;
        float _2428 = min(_2394 + 1.0, mistUpward.w - 1.0);
        vec4 _2453;
        do
        {
            if (_2428 < 0.0)
            {
                _2453 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2443 = mistTile.xy * 0.5;
            _2453 = textureLod(mistMap, (vec2(_2428 - mistTile.z * trunc(_2428 / mistTile.z), floor(_2428 / mistTile.z)) + clamp(_2383, _2443, vec2(1.0) - _2443)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2454 = 0.5 + _2395;
        vec4 _2482;
        do
        {
            if (_2394 < 0.0)
            {
                _2482 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2472 = mistTile.xy * 0.5;
            _2482 = textureLod(mistMap, (vec2(_2394 - mistTile.z * trunc(_2394 / mistTile.z), floor(_2394 / mistTile.z)) + clamp(_2383, _2472, vec2(1.0) - _2472)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2487 = ((_2421 * ((0.5 * _2422) * _2422)) + (_2482 * (0.75 - (_2395 * _2395)))) + (_2453 * ((0.5 * _2454) * _2454));
        _2492 = (_2358 * _2487.w) + _2487.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2492, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
