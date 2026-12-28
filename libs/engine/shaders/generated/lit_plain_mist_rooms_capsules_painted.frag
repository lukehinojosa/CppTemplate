// Made from lit_plain_mist_rooms_capsules_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 5ea5fe8d467027a8
vec3 _280;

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
    vec3 _317 = normalize(pass_TEXCOORD3);
    vec3 _318 = dFdx(pass_TEXCOORD0);
    vec3 _319 = dFdy(pass_TEXCOORD0);
    vec3 _320 = cross(_318, _319);
    vec3 _327;
    if (dot(_320, _317) < 0.0)
    {
        _327 = -_320;
    }
    else
    {
        _327 = _320;
    }
    vec2 _332 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _333 = _318.xz;
    vec2 _334 = _333 * paintLook.x;
    vec2 _335 = _319.xz;
    vec2 _336 = _335 * paintLook.x;
    float _337 = _317.x;
    float _339 = _317.z;
    bool _341 = abs(_337) > abs(_339);
    vec2 _347;
    if (_341)
    {
        _347 = pass_TEXCOORD0.zy;
    }
    else
    {
        _347 = pass_TEXCOORD0.xy;
    }
    vec2 _348 = _347 * paintLook.x;
    vec2 _354;
    if (_341)
    {
        _354 = _318.zy;
    }
    else
    {
        _354 = _318.xy;
    }
    vec2 _355 = _354 * paintLook.x;
    vec2 _361;
    if (_341)
    {
        _361 = _319.zy;
    }
    else
    {
        _361 = _319.xy;
    }
    vec2 _362 = _361 * paintLook.x;
    float _363 = _317.y;
    float _364 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _363);
    float _365 = 1.0 - _364;
    float _366 = _332.x;
    float _368 = _332.y;
    vec2 _375 = vec2((_366 * 0.800000011920928955078125) - (_368 * 0.60000002384185791015625), (_366 * 0.60000002384185791015625) + (_368 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _376 = _334.x;
    float _378 = _334.y;
    vec2 _385 = vec2((_376 * 0.800000011920928955078125) - (_378 * 0.60000002384185791015625), (_376 * 0.60000002384185791015625) + (_378 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _386 = _336.x;
    float _388 = _336.y;
    vec2 _395 = vec2((_386 * 0.800000011920928955078125) - (_388 * 0.60000002384185791015625), (_386 * 0.60000002384185791015625) + (_388 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _307[5];
    _307[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _307[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _307[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _307[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _307[0] = clamp((((1.0 - _307[1]) - _307[2]) - _307[3]) - _307[4], 0.0, 1.0);
    float _425;
    float _428;
    _425 = paintLayers[3].w;
    _428 = 0.0;
    vec4 _308[5];
    vec3 _309[5];
    vec3 _310[5];
    float _426;
    float _429;
    for (int _430 = 0; _430 < 5; _425 = _426, _428 = _429, _430++)
    {
        _308[_430] = vec4(0.0);
        _309[_430] = vec3(0.0);
        _310[_430] = vec3(1.0);
        if (_307[_430] > 0.0040000001899898052215576171875)
        {
            vec4 _482;
            if (_365 < 1.0)
            {
                vec4 _481;
                do
                {
                    if (_430 == 0)
                    {
                        _481 = textureGrad(texture0, _332, _334, _336);
                        break;
                    }
                    if (_430 == 1)
                    {
                        _481 = textureGrad(texture1, _332, _334, _336);
                        break;
                    }
                    if (_430 == 2)
                    {
                        _481 = textureGrad(texture2, _332, _334, _336);
                        break;
                    }
                    if (_430 == 3)
                    {
                        _481 = textureGrad(texture3, _332, _334, _336);
                        break;
                    }
                    _481 = textureGrad(texture4, _332, _334, _336);
                    break;
                } while(false);
                _482 = _481;
            }
            else
            {
                _482 = vec4(0.0);
            }
            vec4 _522;
            if (_365 > 0.0)
            {
                vec4 _521;
                do
                {
                    if (_430 == 0)
                    {
                        _521 = textureGrad(texture0, _348, _355, _362);
                        break;
                    }
                    if (_430 == 1)
                    {
                        _521 = textureGrad(texture1, _348, _355, _362);
                        break;
                    }
                    if (_430 == 2)
                    {
                        _521 = textureGrad(texture2, _348, _355, _362);
                        break;
                    }
                    if (_430 == 3)
                    {
                        _521 = textureGrad(texture3, _348, _355, _362);
                        break;
                    }
                    _521 = textureGrad(texture4, _348, _355, _362);
                    break;
                } while(false);
                _522 = _521;
            }
            else
            {
                _522 = vec4(0.0);
            }
            _308[_430] = mix(_482, _522, vec4(_365));
            vec4 _559;
            do
            {
                if (_430 == 0)
                {
                    _559 = textureGrad(texture0, _375, _385, _395);
                    break;
                }
                if (_430 == 1)
                {
                    _559 = textureGrad(texture1, _375, _385, _395);
                    break;
                }
                if (_430 == 2)
                {
                    _559 = textureGrad(texture2, _375, _385, _395);
                    break;
                }
                if (_430 == 3)
                {
                    _559 = textureGrad(texture3, _375, _385, _395);
                    break;
                }
                _559 = textureGrad(texture4, _375, _385, _395);
                break;
            } while(false);
            _308[_430].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _559.z));
            vec2 _570 = ((_482.xy * 2.0) - vec2(1.0)) * (_364 * 2.0);
            vec2 _575 = ((_522.xy * 2.0) - vec2(1.0)) * (_365 * 2.0);
            vec3 _588;
            if (_341)
            {
                _588 = vec3(0.0, _575.yx);
            }
            else
            {
                _588 = vec3(_575, 0.0);
            }
            _309[_430] = vec3(_570.x, 0.0, _570.y) + _588;
            float _1316;
            if (_430 == 3)
            {
                float _593 = length(_318);
                float _594 = length(_319);
                float _598 = max(min(_593, _594), max(_593, _594) * 0.300000011920928955078125);
                vec2 _602 = pass_TEXCOORD0.xz - paintSand[0].xy;
                vec2 _626;
                if (paintSand[1].x > 0.0)
                {
                    vec2 _610 = abs(_602 - paintSand[0].zw);
                    _626 = textureLod(texture5, _602 * paintSand[1].x, 0.0).xy * (1.0 - smoothstep(0.85000002384185791015625, 1.0, max(_610.x, _610.y) / paintSand[1].y));
                }
                else
                {
                    _626 = vec2(0.0);
                }
                float _628 = smoothstep(0.0500000007450580596923828125, 0.60000002384185791015625, _626.x);
                float _630 = (1.0 - _628) * _364;
                vec2 _1035;
                float _1036;
                if (_630 > 0.0)
                {
                    vec3 _1027;
                    do
                    {
                        vec2 _639 = pass_TEXCOORD0.xz * 1.0499999523162841796875;
                        vec2 _640 = floor(_639);
                        ivec2 _641 = ivec2(_640);
                        vec2 _642 = _639 - _640;
                        vec2 _646 = (_642 * _642) * (vec2(3.0) - (_642 * 2.0));
                        uint _657 = ((uint(_641.x) * 73856093u) ^ (uint(_641.y) * 19349663u)) ^ 250478373u;
                        uint _660 = (_657 ^ (_657 >> 15u)) * 2246822519u;
                        uint _663 = (_660 ^ (_660 >> 13u)) * 3266489917u;
                        float _668 = float((_663 ^ (_663 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _669 = _641 + ivec2(1, 0);
                        uint _677 = ((uint(_669.x) * 73856093u) ^ (uint(_669.y) * 19349663u)) ^ 250478373u;
                        uint _680 = (_677 ^ (_677 >> 15u)) * 2246822519u;
                        uint _683 = (_680 ^ (_680 >> 13u)) * 3266489917u;
                        float _688 = float((_683 ^ (_683 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _689 = _641 + ivec2(0, 1);
                        uint _697 = ((uint(_689.x) * 73856093u) ^ (uint(_689.y) * 19349663u)) ^ 250478373u;
                        uint _700 = (_697 ^ (_697 >> 15u)) * 2246822519u;
                        uint _703 = (_700 ^ (_700 >> 13u)) * 3266489917u;
                        float _708 = float((_703 ^ (_703 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _711 = _641 + ivec2(1);
                        uint _719 = ((uint(_711.x) * 73856093u) ^ (uint(_711.y) * 19349663u)) ^ 250478373u;
                        uint _722 = (_719 ^ (_719 >> 15u)) * 2246822519u;
                        uint _725 = (_722 ^ (_722 >> 13u)) * 3266489917u;
                        float _731 = ((_668 - _688) - _708) + (float((_725 ^ (_725 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _732 = _688 - _668;
                        float _733 = _708 - _668;
                        float _740 = _646.x;
                        float _743 = _646.y;
                        float _750 = ((((_668 + (_732 * _740)) + (_733 * _743)) + ((_731 * _740) * _743)) * 2.0) - 1.0;
                        vec2 _754 = pass_TEXCOORD0.xz * 3.099999904632568359375;
                        vec2 _755 = floor(_754);
                        ivec2 _756 = ivec2(_755);
                        vec2 _757 = _754 - _755;
                        vec2 _761 = (_757 * _757) * (vec2(3.0) - (_757 * 2.0));
                        uint _772 = ((uint(_756.x) * 73856093u) ^ (uint(_756.y) * 19349663u)) ^ 417463955u;
                        uint _775 = (_772 ^ (_772 >> 15u)) * 2246822519u;
                        uint _778 = (_775 ^ (_775 >> 13u)) * 3266489917u;
                        float _783 = float((_778 ^ (_778 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _784 = _756 + ivec2(1, 0);
                        uint _792 = ((uint(_784.x) * 73856093u) ^ (uint(_784.y) * 19349663u)) ^ 417463955u;
                        uint _795 = (_792 ^ (_792 >> 15u)) * 2246822519u;
                        uint _798 = (_795 ^ (_795 >> 13u)) * 3266489917u;
                        float _803 = float((_798 ^ (_798 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _804 = _756 + ivec2(0, 1);
                        uint _812 = ((uint(_804.x) * 73856093u) ^ (uint(_804.y) * 19349663u)) ^ 417463955u;
                        uint _815 = (_812 ^ (_812 >> 15u)) * 2246822519u;
                        uint _818 = (_815 ^ (_815 >> 13u)) * 3266489917u;
                        float _823 = float((_818 ^ (_818 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _826 = _756 + ivec2(1);
                        uint _834 = ((uint(_826.x) * 73856093u) ^ (uint(_826.y) * 19349663u)) ^ 417463955u;
                        uint _837 = (_834 ^ (_834 >> 15u)) * 2246822519u;
                        uint _840 = (_837 ^ (_837 >> 13u)) * 3266489917u;
                        float _846 = ((_783 - _803) - _823) + (float((_840 ^ (_840 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _847 = _803 - _783;
                        float _848 = _823 - _783;
                        float _855 = _761.x;
                        float _858 = _761.y;
                        float _865 = ((((_783 + (_847 * _855)) + (_848 * _858)) + ((_846 * _855) * _858)) * 2.0) - 1.0;
                        vec2 _881 = ((paintSand[1].zw * vec2(10.5263156890869140625)) + (vec3((((_642 * 6.0) * (vec2(1.0) - _642)) * (vec2(_732, _733) + (_646.yx * _731))) * 2.0, _750).xy * 1.5750000476837158203125)) + (vec3((((_757 * 6.0) * (vec2(1.0) - _757)) * (vec2(_847, _848) + (_761.yx * _846))) * 2.0, _865).xy * 0.99199998378753662109375);
                        float _886 = abs(dot(_881, _333)) + abs(dot(_881, _335));
                        float _888 = 1.0 - smoothstep(0.25, 0.699999988079071044921875, _886);
                        if (_888 <= 0.0)
                        {
                            _1027 = vec3(0.0, 0.0, 0.4000000059604644775390625);
                            break;
                        }
                        vec2 _892 = pass_TEXCOORD0.xz * 0.800000011920928955078125;
                        vec2 _893 = floor(_892);
                        ivec2 _894 = ivec2(_893);
                        vec2 _895 = _892 - _893;
                        vec2 _899 = (_895 * _895) * (vec2(3.0) - (_895 * 2.0));
                        uint _907 = ((uint(_894.x) * 73856093u) ^ (uint(_894.y) * 19349663u)) ^ 584449537u;
                        uint _910 = (_907 ^ (_907 >> 15u)) * 2246822519u;
                        uint _913 = (_910 ^ (_910 >> 13u)) * 3266489917u;
                        float _918 = float((_913 ^ (_913 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _919 = _894 + ivec2(1, 0);
                        uint _927 = ((uint(_919.x) * 73856093u) ^ (uint(_919.y) * 19349663u)) ^ 584449537u;
                        uint _930 = (_927 ^ (_927 >> 15u)) * 2246822519u;
                        uint _933 = (_930 ^ (_930 >> 13u)) * 3266489917u;
                        float _938 = float((_933 ^ (_933 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _939 = _894 + ivec2(0, 1);
                        uint _947 = ((uint(_939.x) * 73856093u) ^ (uint(_939.y) * 19349663u)) ^ 584449537u;
                        uint _950 = (_947 ^ (_947 >> 15u)) * 2246822519u;
                        uint _953 = (_950 ^ (_950 >> 13u)) * 3266489917u;
                        float _958 = float((_953 ^ (_953 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _961 = _894 + ivec2(1);
                        uint _969 = ((uint(_961.x) * 73856093u) ^ (uint(_961.y) * 19349663u)) ^ 584449537u;
                        uint _972 = (_969 ^ (_969 >> 15u)) * 2246822519u;
                        uint _975 = (_972 ^ (_972 >> 13u)) * 3266489917u;
                        float _983 = _899.x;
                        float _987 = _899.y;
                        float _999 = 0.4000000059604644775390625 + (0.60000002384185791015625 * clamp(((((((_918 + ((_938 - _918) * _983)) + ((_958 - _918) * _987)) + (((((_918 - _938) - _958) + (float((_975 ^ (_975 >> 16u)) >> 8u) * 5.9604644775390625e-08)) * _983) * _987)) * 2.0) - 1.0) * 0.89999997615814208984375) + 0.550000011920928955078125, 0.0, 1.0));
                        float _1000 = fract(((dot(pass_TEXCOORD0.xz, paintSand[1].zw) * 10.5263156890869140625) + (_750 * 1.5)) + (_865 * 0.319999992847442626953125));
                        float _1002 = clamp(_1000 * 1.470588207244873046875, 0.0, 1.0);
                        float _1007 = max(0.0500000007450580596923828125, _886 * 0.5);
                        float _1010 = smoothstep(0.680000007152557373046875 - _1007, 0.680000007152557373046875 + _1007, _1000);
                        float _1012 = 1.0 - clamp((_1000 - 0.680000007152557373046875) * 3.125, 0.0, 1.0);
                        vec2 _1021 = _881 * (((mix(_1002 * 2.94117641448974609375, _1012 * (-6.25), _1010) * 0.0089999996125698089599609375) * _999) * _888);
                        _1027 = vec3(_1021, mix(0.4000000059604644775390625, mix(_1002 * _1002, _1012 * _1012, _1010), _999 * _888));
                        break;
                    } while(false);
                    vec3 _1028 = _1027 * _630;
                    _1035 = _1028.xy;
                    _1036 = 1.0 + ((_1028.z - (0.4000000059604644775390625 * _630)) * 0.119999997317790985107421875);
                }
                else
                {
                    _1035 = vec2(0.0);
                    _1036 = 1.0;
                }
                float _1040 = (_628 * mix(0.25, 1.0, _626.y)) * _363;
                float _1043 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _598 * 33.33333587646484375);
                vec3 _1164;
                if (_1043 > 0.0)
                {
                    vec2 _1048 = pass_TEXCOORD0.xz * vec2(33.33333587646484375);
                    vec2 _1049 = floor(_1048);
                    ivec2 _1050 = ivec2(_1049);
                    vec2 _1051 = _1048 - _1049;
                    vec2 _1055 = (_1051 * _1051) * (vec2(3.0) - (_1051 * 2.0));
                    uint _1066 = ((uint(_1050.x) * 73856093u) ^ (uint(_1050.y) * 19349663u)) ^ 918420701u;
                    uint _1069 = (_1066 ^ (_1066 >> 15u)) * 2246822519u;
                    uint _1072 = (_1069 ^ (_1069 >> 13u)) * 3266489917u;
                    float _1077 = float((_1072 ^ (_1072 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1078 = _1050 + ivec2(1, 0);
                    uint _1086 = ((uint(_1078.x) * 73856093u) ^ (uint(_1078.y) * 19349663u)) ^ 918420701u;
                    uint _1089 = (_1086 ^ (_1086 >> 15u)) * 2246822519u;
                    uint _1092 = (_1089 ^ (_1089 >> 13u)) * 3266489917u;
                    float _1097 = float((_1092 ^ (_1092 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1098 = _1050 + ivec2(0, 1);
                    uint _1106 = ((uint(_1098.x) * 73856093u) ^ (uint(_1098.y) * 19349663u)) ^ 918420701u;
                    uint _1109 = (_1106 ^ (_1106 >> 15u)) * 2246822519u;
                    uint _1112 = (_1109 ^ (_1109 >> 13u)) * 3266489917u;
                    float _1117 = float((_1112 ^ (_1112 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1120 = _1050 + ivec2(1);
                    uint _1128 = ((uint(_1120.x) * 73856093u) ^ (uint(_1120.y) * 19349663u)) ^ 918420701u;
                    uint _1131 = (_1128 ^ (_1128 >> 15u)) * 2246822519u;
                    uint _1134 = (_1131 ^ (_1131 >> 13u)) * 3266489917u;
                    float _1140 = ((_1077 - _1097) - _1117) + (float((_1134 ^ (_1134 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1141 = _1097 - _1077;
                    float _1142 = _1117 - _1077;
                    float _1149 = _1055.x;
                    float _1152 = _1055.y;
                    _1164 = vec3((((_1051 * 6.0) * (vec2(1.0) - _1051)) * (vec2(_1141, _1142) + (_1055.yx * _1140))) * 2.0, ((((_1077 + (_1141 * _1149)) + (_1142 * _1152)) + ((_1140 * _1149) * _1152)) * 2.0) - 1.0) * _1043;
                }
                else
                {
                    _1164 = vec3(0.0);
                }
                float _1171 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _598 * 249.9999847412109375);
                vec3 _1292;
                if (_1171 > 0.0)
                {
                    vec2 _1176 = pass_TEXCOORD0.xz * vec2(249.9999847412109375);
                    vec2 _1177 = floor(_1176);
                    ivec2 _1178 = ivec2(_1177);
                    vec2 _1179 = _1176 - _1177;
                    vec2 _1183 = (_1179 * _1179) * (vec2(3.0) - (_1179 * 2.0));
                    uint _1194 = ((uint(_1178.x) * 73856093u) ^ (uint(_1178.y) * 19349663u)) ^ 1419377447u;
                    uint _1197 = (_1194 ^ (_1194 >> 15u)) * 2246822519u;
                    uint _1200 = (_1197 ^ (_1197 >> 13u)) * 3266489917u;
                    float _1205 = float((_1200 ^ (_1200 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1206 = _1178 + ivec2(1, 0);
                    uint _1214 = ((uint(_1206.x) * 73856093u) ^ (uint(_1206.y) * 19349663u)) ^ 1419377447u;
                    uint _1217 = (_1214 ^ (_1214 >> 15u)) * 2246822519u;
                    uint _1220 = (_1217 ^ (_1217 >> 13u)) * 3266489917u;
                    float _1225 = float((_1220 ^ (_1220 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1226 = _1178 + ivec2(0, 1);
                    uint _1234 = ((uint(_1226.x) * 73856093u) ^ (uint(_1226.y) * 19349663u)) ^ 1419377447u;
                    uint _1237 = (_1234 ^ (_1234 >> 15u)) * 2246822519u;
                    uint _1240 = (_1237 ^ (_1237 >> 13u)) * 3266489917u;
                    float _1245 = float((_1240 ^ (_1240 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1248 = _1178 + ivec2(1);
                    uint _1256 = ((uint(_1248.x) * 73856093u) ^ (uint(_1248.y) * 19349663u)) ^ 1419377447u;
                    uint _1259 = (_1256 ^ (_1256 >> 15u)) * 2246822519u;
                    uint _1262 = (_1259 ^ (_1259 >> 13u)) * 3266489917u;
                    float _1268 = ((_1205 - _1225) - _1245) + (float((_1262 ^ (_1262 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1269 = _1225 - _1205;
                    float _1270 = _1245 - _1205;
                    float _1277 = _1183.x;
                    float _1280 = _1183.y;
                    _1292 = vec3((((_1179 * 6.0) * (vec2(1.0) - _1179)) * (vec2(_1269, _1270) + (_1183.yx * _1268))) * 2.0, ((((_1205 + (_1269 * _1277)) + (_1270 * _1280)) + ((_1268 * _1277) * _1280)) * 2.0) - 1.0) * _1171;
                }
                else
                {
                    _1292 = vec3(0.0);
                }
                vec2 _1295 = (_1035 + (_1164.xy * mix(0.02999999932944774627685546875, 0.119999997317790985107421875, _1040))) + (_1292.xy * 0.100000001490116119384765625);
                float _1306 = smoothstep(0.0500000007450580596923828125, 0.75, _626.y + ((_1164.z * 0.1500000059604644775390625) * _626.y));
                _310[_430] = mix(vec3(1.0), vec3(0.4699999988079071044921875, 0.439999997615814208984375, 0.4199999868869781494140625), vec3(_1306)) * (_1036 + ((_1292.z * 0.0500000007450580596923828125) + (_1164.z * mix(0.014999999664723873138427734375, 0.0500000007450580596923828125, _1040))));
                _309[_430] += vec3(_1295.x, 0.0, _1295.y);
                _1316 = mix(paintLayers[3].w, 0.62000000476837158203125, _1306);
            }
            else
            {
                _1316 = _425;
            }
            _426 = _1316;
            _429 = max(_428, _308[_430].w + (_307[_430] * 1.60000002384185791015625));
        }
        else
        {
            _426 = _425;
            _429 = _428;
        }
    }
    vec2 _1324;
    vec3 _1327;
    vec3 _1329;
    float _1331;
    _1324 = vec2(0.0);
    _1327 = vec3(0.0);
    _1329 = vec3(0.0);
    _1331 = 0.0;
    vec2 _1325;
    vec3 _1328;
    vec3 _1330;
    float _1332;
    for (int _1333 = 0; _1333 < 5; _1324 = _1325, _1327 = _1328, _1329 = _1330, _1331 = _1332, _1333++)
    {
        float _1352;
        if (_307[_1333] > 0.0040000001899898052215576171875)
        {
            _1352 = max(((_308[_1333].w + (_307[_1333] * 1.60000002384185791015625)) - _428) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _1352 = 0.0;
        }
        _1328 = _1327 + ((paintLayers[_1333].xyz * _310[_1333]) * ((_308[_1333].z * 2.0) * _1352));
        _1330 = _1329 + (_309[_1333] * _1352);
        float _1373;
        if (_1333 == 3)
        {
            _1373 = _425;
        }
        else
        {
            _1373 = paintLayers[_1333].w;
        }
        _1325 = _1324 + (vec2(_1373, _308[_1333].w) * _1352);
        _1332 = _1331 + _1352;
    }
    float _1378 = max(_1331, 9.9999997473787516355514526367188e-05);
    float _1381 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _1382 = vec3(_1378);
    float _1384 = 1.0 - _1381;
    vec3 _1387 = normalize(_317 - ((_1329 / _1382) * _1384));
    float _1405;
    if (_307[0] > 0.0040000001899898052215576171875)
    {
        _1405 = 0.5 + _308[0].z;
    }
    else
    {
        _1405 = 1.0;
    }
    vec3 _1407;
    _1407 = vec3(0.0);
    for (int _1410 = 0; _1410 < 5; )
    {
        _1407 += (max((pow(max(paintLayers[_1410].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _307[_1410]);
        _1410++;
        continue;
    }
    vec3 _1435 = clamp((pass_TEXCOORD2.xyz - (_1407 * _1384)) / vec3(max(_1381, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _1443 = mix(_1327 / _1382, (_1435 * ((_1435 * ((_1435 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _1405, vec3(_1381));
    vec3 _1449 = normalize(viewPos - pass_TEXCOORD0);
    float _1462;
    if ((surfaceMaps & 1) != 0)
    {
        _1462 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _1462 = surfaceNumbers.x;
    }
    float _1463 = clamp(mix(_1324.x / _1378, 1.0, _1381), 0.07999999821186065673828125, 1.0);
    vec3 _1464 = dFdx(_1387);
    vec3 _1465 = dFdy(_1387);
    float _1470 = _1463 * _1463;
    float _1476 = sqrt(sqrt(clamp((_1470 * _1470) + min(0.25 * (dot(_1464, _1464) + dot(_1465, _1465)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1478 = _1443 * (1.0 - _1462);
    vec3 _1486 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1443, vec3(_1462)) * _1384;
    vec3 _1491 = normalize(sunDirection);
    float _1492 = _1476 * _1476;
    float _1493 = max(_1492, 0.02999999932944774627685546875);
    vec3 _1494 = _1387 * _1387;
    float _1500 = _1494.x;
    float _1507 = _1494.y;
    float _1515 = _1494.z;
    vec3 _1518 = (((ambientCube[int(_1387.x < 0.0)] * _1500) + (ambientCube[(_1387.y < 0.0) ? 3 : 2] * _1507)) + (ambientCube[(_1387.z < 0.0) ? 5 : 4] * _1515)).xyz;
    float _1563;
    vec3 _1564;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1527 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1532 = _317 * _317;
        vec3 _1557 = ((_1527 * _1527) * bakedRange) * clamp(_1518 / max((((ambientCube[int(_337 < 0.0)] * _1532.x) + (ambientCube[(_363 < 0.0) ? 3 : 2] * _1532.y)) + (ambientCube[(_339 < 0.0) ? 5 : 4] * _1532.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1563 = clamp(dot(_1557, vec3(0.333000004291534423828125)) / max(dot(_1518, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1564 = _1557;
    }
    else
    {
        _1563 = 1.0;
        _1564 = _1518;
    }
    vec3 _1573 = -_1387;
    vec3 _1594 = (((ambientCube[int(_1573.x < 0.0)] * _1500) + (ambientCube[(_1573.y < 0.0) ? 3 : 2] * _1507)) + (ambientCube[(_1573.z < 0.0) ? 5 : 4] * _1515)).xyz;
    vec3 _1601 = reflect(-_1449, _1387);
    vec4 _1603 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1476) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1604 = _1603.x;
    vec2 _1614 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1604 * _1604, exp2((-9.27999973297119140625) * max(dot(_1387, _1449), 0.001000000047497451305389404296875))) * _1604) + _1603.y)) + _1603.zw;
    float _1625;
    _1625 = 0.0;
    float _1626;
    int _1628 = 0;
    for (;;)
    {
        bool _1638;
        if (_1628 < 16)
        {
            _1638 = _1628 < capsuleCount;
        }
        else
        {
            _1638 = false;
        }
        if (_1638)
        {
            vec3 _1643 = capsuleBodies[_1628].xyz - pass_TEXCOORD0;
            if (dot(_1643, _1643) > (capsuleBodies[_1628].w * capsuleBodies[_1628].w))
            {
                _1626 = _1625;
                int _1629 = _1628 + 1;
                _1625 = _1626;
                _1628 = _1629;
                continue;
            }
            int _1653 = int(capsuleParts[_1628].x);
            int _1656 = int(capsuleParts[_1628].y);
            float _1658;
            _1658 = _1625;
            float _1659;
            int _1661 = _1653;
            for (;;)
            {
                bool _1670;
                if (_1661 < (_1653 + _1656))
                {
                    _1670 = _1661 < 96;
                }
                else
                {
                    _1670 = false;
                }
                if (_1670)
                {
                    vec3 _1680 = ((capsuleFrom[_1661].xyz + capsuleTo[_1661].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1680, _1680) < (capsuleTo[_1661].w * capsuleTo[_1661].w))
                    {
                        vec3 _1689 = capsuleFrom[_1661].xyz - pass_TEXCOORD0;
                        vec3 _1690 = capsuleTo[_1661].xyz - pass_TEXCOORD0;
                        vec3 _1691 = _1690 - _1689;
                        float _1693 = max(dot(_1691, _1691), 9.9999999392252902907785028219223e-09);
                        float _1696 = (-dot(_1689, _1691)) / _1693;
                        vec3 _1699 = _1689 + (_1691 * clamp(_1696, 0.0, 1.0));
                        float _1701 = max(length(_1699), capsuleFrom[_1661].w);
                        float _1706 = inversesqrt(_1693);
                        vec3 _1707 = _1691 * _1706;
                        float _1709 = max(length(_1689), capsuleFrom[_1661].w);
                        float _1711 = max(length(_1690), capsuleFrom[_1661].w);
                        float _1737 = capsuleTo[_1661].w - ((0.5 * _1693) * _1706);
                        _1659 = _1658 + ((clamp((((dot(_1387, _1689) / _1709) + (dot(_1387, _1690) / _1711)) + ((2.0 * dot(_1387, _1699)) / _1701)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1701) * _1701) / max(_1737 * _1737, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1661].w * capsuleFrom[_1661].w) / (_1701 * _1701)) + (((0.6366198062896728515625 * capsuleFrom[_1661].w) / max(length(_1689 + (_1691 * _1696)), capsuleFrom[_1661].w)) * abs((dot(_1690, _1707) / _1711) - (dot(_1689, _1707) / _1709)))));
                    }
                    else
                    {
                        _1659 = _1658;
                    }
                    _1658 = _1659;
                    _1661++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1626 = _1658;
            int _1629 = _1628 + 1;
            _1625 = _1626;
            _1628 = _1629;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1751 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _1324.y / _1378)), 1.0, _1381) * exp(-_1625);
    vec3 _1950;
    do
    {
        vec3 _1897;
        bool _1898;
        int _1756 = 0;
        for (;;)
        {
            bool _1767;
            if (_1756 < 4)
            {
                _1767 = _1756 < roomCount;
            }
            else
            {
                _1767 = false;
            }
            if (_1767)
            {
                bool _1783;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1756].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1783 = all(lessThan(pass_TEXCOORD0, roomHigh[_1756].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1783 = false;
                }
                if (_1783)
                {
                    float _1790 = _1601.x;
                    float _1797;
                    if (_1790 < 0.0)
                    {
                        _1797 = min(_1790, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1797 = max(_1790, 9.9999997473787516355514526367188e-06);
                    }
                    float _1798 = _1601.y;
                    float _1805;
                    if (_1798 < 0.0)
                    {
                        _1805 = min(_1798, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1805 = max(_1798, 9.9999997473787516355514526367188e-06);
                    }
                    float _1806 = _1601.z;
                    float _1813;
                    if (_1806 < 0.0)
                    {
                        _1813 = min(_1806, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1813 = max(_1806, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1814 = vec3(_1797, _1805, _1813);
                    vec3 _1822 = max((roomLow[_1756].xyz - pass_TEXCOORD0) / _1814, (roomHigh[_1756].xyz - pass_TEXCOORD0) / _1814);
                    vec3 _1835 = normalize((pass_TEXCOORD0 + (_1814 * max(min(_1822.x, min(_1822.y, _1822.z)), 0.0))) - roomPlace[_1756].xyz);
                    float _1839 = exp2(-floor((clamp((_1476 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1845 = reflectionSize * _1839;
                    vec3 _1855 = _1835 / vec3((abs(_1835.x) + abs(_1835.y)) + abs(_1835.z));
                    vec2 _1873;
                    if (_1855.y >= 0.0)
                    {
                        _1873 = _1855.xz;
                    }
                    else
                    {
                        _1873 = (vec2(1.0) - abs(_1855.zx)) * vec2((_1855.x < 0.0) ? (-1.0) : 1.0, (_1855.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1897 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1839), float(_1756)) + ((((((_1873 * 0.5) + vec2(0.5)) * (_1845 - 2.0)) + vec2(1.0)) / vec2(_1845)) * _1839)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1563, clamp(_1476 * 2.0, 0.0, 1.0));
                    _1898 = true;
                    break;
                }
                _1756++;
                continue;
            }
            else
            {
                _1897 = _280;
                _1898 = false;
                break;
            }
        }
        if (_1898)
        {
            _1950 = _1897;
            break;
        }
        vec3 _1948;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1907 = _1601 * _1601;
                _1948 = (((ambientCube[int(_1601.x < 0.0)] * _1907.x) + (ambientCube[(_1601.y < 0.0) ? 3 : 2] * _1907.y)) + (ambientCube[(_1601.z < 0.0) ? 5 : 4] * _1907.z)).xyz;
                break;
            }
            float _1936 = _1601.y;
            _1948 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1936, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1492, 0.0199999995529651641845703125 + _1492, _1936)));
            break;
        } while(false);
        _1950 = _1948 * _1563;
        break;
    } while(false);
    vec3 _1953 = ((((_1564 * (1.0 + (surfaceMoreSky + (_1381 * paintLook.z)))) + (_1594 * (_1381 * paintLook.w))) * _1478) + (_1950 * ((_1486 * _1614.x) + vec3(_1614.y * clamp(50.0 * _1486.y, 0.0, 1.0))))) * _1751;
    vec3 _1963;
    if (surfaceGlow.w > 0.0)
    {
        _1963 = _1953 + (((_1594 * surfaceGlow.w) * _1478) * _1751);
    }
    else
    {
        _1963 = _1953;
    }
    vec3 _2467;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1978;
        int _1982;
        float _2212;
        do
        {
            _1978 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1979 = dFdx(_1978);
            vec3 _1980 = dFdy(_1978);
            _1982 = shadowsEnabled;
            if (_1982 == 0)
            {
                _2212 = 0.0;
                break;
            }
            float _1986 = dot(_317, _1491);
            if (_1986 <= 0.0)
            {
                _2212 = 1.0;
                break;
            }
            if (_1978.z > 1.0)
            {
                _2212 = 0.0;
                break;
            }
            float _1997 = 1.0 - (32.0 * shadowTexel);
            vec2 _2001 = _1978.xy - vec2(0.5);
            vec2 _2006 = abs((_2001 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _2010 = max(_2006.x, _2006.y) * 2.0;
            bool _2017;
            if (_2010 >= _1997)
            {
                _2017 = shadowCount > 1;
            }
            else
            {
                _2017 = false;
            }
            int _2018 = int(_2017);
            bool _2019 = false;
            bool _2020 = true;
            float _2036;
            if (!_2017)
            {
                _2036 = _2010;
            }
            else
            {
                vec2 _2031 = abs((_2001 * shadowAreas[1].x) + shadowAreas[1].yz);
                _2036 = max(_2031.x, _2031.y) * 2.0;
            }
            if (_2036 >= _1997)
            {
                _2212 = 0.0;
                break;
            }
            float _2044 = sqrt(1.0 - min(_1986 * _1986, 1.0)) / _1986;
            float _2045 = _1979.x;
            float _2046 = _1980.y;
            float _2048 = _1979.y;
            float _2049 = _1980.x;
            float _2052 = _1979.z;
            float _2054 = _1980.z;
            vec3 _2087 = vec3(_1979.xy * shadowAreas[_2018].x, _2052);
            vec3 _2092 = vec3(_1980.xy * shadowAreas[_2018].x, _2054);
            int _2095 = 0;
            int _2096 = 0;
            float _2102 = shadowTexel * 0.75;
            float _2103 = _1978.z - ((shadowTexelDepth / shadowAreas[_2018].x) * (1.0 + (2.5 * min(max(_2044, min(((length(vec2((_2052 * _2046) - (_2048 * _2054), (_2045 * _2054) - (_2052 * _2049))) / max(abs((_2045 * _2046) - (_2048 * _2049)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_2044 * 1.5) + 1.0)), 5.0))));
            vec2 _2109 = abs(_2087.xy) + abs(_2092.xy);
            float _2113 = max(max(_2109.x, _2109.y), 1.0000000116860974230803549289703e-07);
            float _2116 = min(1.0, (10.0 * shadowTexel) / _2113);
            float _2117 = 0.560000002384185791015625 * _2116;
            vec3 _2118 = _2087 * _2117;
            float _2119 = 0.189999997615814208984375 * _2116;
            vec3 _2120 = _2087 * _2119;
            vec3 _2121 = _2092 * _2117;
            vec3 _2122 = _2092 * _2119;
            float _2124 = shadowTexel * (-0.75);
            vec3 _2126 = (_2120 + _2121) + vec3(_2124, _2124, 0.0);
            vec2 _2130 = vec2(float(_2018 - 2 * (_2018 / 2)), 0.0) + vec3(((_2001 * shadowAreas[_2018].x) + vec2(0.5)) + shadowAreas[_2018].yz, _2103).xy;
            vec3 _2143 = (_2118 - _2122) + vec3(_2102, _2124, 0.0);
            vec3 _2157 = (_2122 - _2118) + vec3(_2124, _2102, 0.0);
            vec3 _2171 = (vec3(_2102, _2102, 0.0) - _2120) - _2121;
            float _2184 = 2.5 * shadowTexel;
            float _2195 = clamp(((((((textureLod(shadowMap, vec3((_2130 + _2126.xy) * shadowSpace, _2103 + min(_2126.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2130 + _2143.xy) * shadowSpace, _2103 + min(_2143.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2130 + _2157.xy) * shadowSpace, _2103 + min(_2157.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2130 + _2171.xy) * shadowSpace, _2103 + min(_2171.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2184 / clamp(1.5 * _2113, shadowTexel * 0.3125, _2184), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _2196 = 2;
            int _2197 = 1;
            float _2211;
            if ((_2017 ? 2 : 1) < shadowCount)
            {
                _2211 = 1.0 - _2195;
            }
            else
            {
                _2211 = (1.0 - _2195) * clamp((_1997 - _2036) * 8.3333339691162109375, 0.0, 1.0);
            }
            _2212 = _2211;
            break;
        } while(false);
        float _2217 = max(min(0.20000000298023223876953125, _1491.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _2224 = (1.0 - _2212) * (smoothstep(0.0, _2217, dot(_317, _1491)) * smoothstep(0.0, _2217 * 0.5, dot(normalize(_327), _1491)));
        bool _2231;
        if (_1982 != 0)
        {
            _2231 = shadowCount == 0;
        }
        else
        {
            _2231 = true;
        }
        bool _2237;
        if (!_2231)
        {
            _2237 = _1978.z > 1.0;
        }
        else
        {
            _2237 = true;
        }
        bool _2262;
        if (!_2237)
        {
            int _2243 = shadowCount - 1;
            vec2 _2252 = abs(((_1978.xy - vec2(0.5)) * shadowAreas[_2243].x) + shadowAreas[_2243].yz);
            _2262 = (max(_2252.x, _2252.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _2262 = true;
        }
        float _2386;
        if (_2262)
        {
            float _2268 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2270;
            _2270 = 1.0;
            float _2271;
            int _2273 = 0;
            for (;;)
            {
                bool _2283;
                if (_2273 < 16)
                {
                    _2283 = _2273 < capsuleCount;
                }
                else
                {
                    _2283 = false;
                }
                if (_2283)
                {
                    vec3 _2288 = capsuleBodies[_2273].xyz - pass_TEXCOORD0;
                    vec3 _2292 = _2288 - (_1491 * clamp(dot(_2288, _1491), 0.0, 10000.0));
                    if (dot(_2292, _2292) > (capsuleParts[_2273].z * capsuleParts[_2273].z))
                    {
                        _2271 = _2270;
                        int _2274 = _2273 + 1;
                        _2270 = _2271;
                        _2273 = _2274;
                        continue;
                    }
                    int _2302 = int(capsuleParts[_2273].x);
                    int _2305 = int(capsuleParts[_2273].y);
                    float _2307;
                    _2307 = _2270;
                    float _2308;
                    int _2310 = _2302;
                    for (;;)
                    {
                        bool _2319;
                        if (_2310 < (_2302 + _2305))
                        {
                            _2319 = _2310 < 96;
                        }
                        else
                        {
                            _2319 = false;
                        }
                        if (_2319)
                        {
                            float _2384;
                            do
                            {
                                vec3 _2327 = capsuleFrom[_2310].xyz - pass_TEXCOORD0;
                                vec3 _2331 = capsuleTo[_2310].xyz - capsuleFrom[_2310].xyz;
                                float _2333 = max(dot(_2331, _2331), 9.9999999392252902907785028219223e-09);
                                float _2334 = dot(_1491, _2331);
                                float _2336 = dot(_2331, _2327);
                                float _2338 = _2333 - (_2334 * _2334);
                                vec3 _2343 = _2327 + (_2331 * clamp((-_2336) / _2333, 0.0, 1.0));
                                if (dot(_2343, _2343) < ((2.25 * capsuleFrom[_2310].w) * capsuleFrom[_2310].w))
                                {
                                    _2384 = 1.0;
                                    break;
                                }
                                float _2359;
                                if (_2338 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2359 = clamp(((dot(_1491, _2327) * _2333) - (_2334 * _2336)) / _2338, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2359 = 0.0;
                                }
                                vec3 _2365 = _2327 + (_2331 * clamp(((_2334 * _2359) - _2336) / _2333, 0.0, 1.0));
                                float _2367 = clamp(dot(_1491, _2365), 0.0, 10000.0);
                                float _2368 = max(_2367, capsuleFrom[_2310].w);
                                float _2372 = length(_2365 - (_1491 * _2367)) / _2368;
                                float _2373 = capsuleFrom[_2310].w / _2368;
                                _2384 = 1.0 - clamp((min(_2372 + _2373, _2268) - max(_2372 - _2373, -_2268)) / (2.0 * _2268), 0.0, 1.0);
                                break;
                            } while(false);
                            _2308 = _2307 * _2384;
                            _2307 = _2308;
                            _2310++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2271 = _2307;
                    int _2274 = _2273 + 1;
                    _2270 = _2271;
                    _2273 = _2274;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2386 = _2224 * _2270;
        }
        else
        {
            _2386 = _2224;
        }
        float _2387 = dot(_1387, _1491);
        vec3 _2390 = normalize(_1491 + _1449);
        vec3 _2391 = cross(_1387, _2390);
        float _2393 = clamp(dot(_1491, _2390), 0.0, 1.0);
        float _2396 = clamp(dot(_1387, _2390), 0.0, 1.0) * _1493;
        float _2400 = _1493 / (dot(_2391, _2391) + (_2396 * _2396));
        float _2463;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2463 = 1.0;
                break;
            }
            vec2 _2440 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2442 = abs(_2440 - vec2(0.5));
            _2463 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2440, 0.0).x, clamp((0.5 - max(_2442.x, _2442.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2467 = _1963 + ((((sunColor * clamp(_2387, 0.0, 1.0)) * (_1478 + (_1486 * min((_2400 * _2400) / (max(_2393 * _2393, 0.100000001490116119384765625) * ((_1493 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1478) * (surfaceGlow.w * clamp(-_2387, 0.0, 1.0)))) * (_2386 * _2463));
    }
    else
    {
        _2467 = _1963;
    }
    vec3 _2469;
    _2469 = _2467;
    vec3 _2470;
    int _2472 = 0;
    for (;;)
    {
        bool _2482;
        if (_2472 < 32)
        {
            _2482 = _2472 < lightCount;
        }
        else
        {
            _2482 = false;
        }
        if (_2482)
        {
            vec3 _2487 = lightPlace[_2472].xyz - pass_TEXCOORD0;
            float _2488 = dot(_2487, _2487);
            float _2491 = lightPlace[_2472].w * lightPlace[_2472].w;
            if (_2488 < _2491)
            {
                int _2503 = int(lightColor[_2472].w) & 3;
                vec3 _2516;
                if (_2503 >= 2)
                {
                    _2516 = _2487 + (lightSide[_2472].xyz * clamp((-dot(_2487, lightSide[_2472].xyz)) / max(dot(lightSide[_2472].xyz, lightSide[_2472].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2516 = _2487;
                }
                float _2517 = dot(_2516, _2516);
                vec3 _2520 = _2516 * inversesqrt(max(_2517, 9.9999999747524270787835121154785e-07));
                float _2521 = _2488 / _2491;
                float _2524 = clamp(1.0 - (_2521 * _2521), 0.0, 1.0);
                float _2530 = (_2524 * _2524) / max(_2517, max(lightAim[_2472].w * lightAim[_2472].w, 0.00999999977648258209228515625));
                float _2554;
                if (_2503 == 1)
                {
                    float _2542 = clamp((dot(-_2520, lightAim[_2472].xyz) - lightSide[_2472].x) * lightSide[_2472].y, 0.0, 1.0);
                    _2554 = _2530 * (_2542 * _2542);
                }
                else
                {
                    float _2553;
                    if (_2503 == 2)
                    {
                        _2553 = _2530 * clamp(-dot(_2520, lightAim[_2472].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2553 = _2530;
                    }
                    _2554 = _2553;
                }
                bvec3 _2563 = bvec3((int(lightColor[_2472].w) & 64) != 0);
                vec3 _2568 = normalize(_2520 + _1449);
                vec3 _2569 = cross(_1387, _2568);
                float _2571 = clamp(dot(_2520, _2568), 0.0, 1.0);
                float _2574 = clamp(dot(_1387, _2568), 0.0, 1.0) * _1493;
                float _2578 = _1493 / (dot(_2569, _2569) + (_2574 * _2574));
                vec3 _2590 = (min(lightColor[_2472].xyz * _2554, vec3(1000.0)) * clamp(dot(_1387, _2520), 0.0, 1.0)) * (vec3(_2563.x ? vec3(0.0).x : _1478.x, _2563.y ? vec3(0.0).y : _1478.y, _2563.z ? vec3(0.0).z : _1478.z) + (_1486 * min((_2578 * _2578) / (max(_2571 * _2571, 0.100000001490116119384765625) * ((_1493 * 4.0) + 2.0)), 64.0)));
                bool _2596;
                if (lightColor[_2472].w >= 128.0)
                {
                    _2596 = any(greaterThan(_2590, vec3(0.0)));
                }
                else
                {
                    _2596 = false;
                }
                vec3 _2725;
                if (_2596)
                {
                    float _2600 = max(length(_2487), 0.001000000047497451305389404296875);
                    vec3 _2602 = _2487 / vec3(_2600);
                    float _2607 = max(max(lightAim[_2472].w, 0.0199999995529651641845703125) / _2600, 0.00200000009499490261077880859375);
                    float _2609;
                    _2609 = 1.0;
                    float _2610;
                    int _2612 = 0;
                    for (;;)
                    {
                        bool _2622;
                        if (_2612 < 16)
                        {
                            _2622 = _2612 < capsuleCount;
                        }
                        else
                        {
                            _2622 = false;
                        }
                        if (_2622)
                        {
                            vec3 _2627 = capsuleBodies[_2612].xyz - pass_TEXCOORD0;
                            vec3 _2631 = _2627 - (_2602 * clamp(dot(_2627, _2602), 0.0, _2600));
                            if (dot(_2631, _2631) > (capsuleParts[_2612].z * capsuleParts[_2612].z))
                            {
                                _2610 = _2609;
                                int _2613 = _2612 + 1;
                                _2609 = _2610;
                                _2612 = _2613;
                                continue;
                            }
                            int _2641 = int(capsuleParts[_2612].x);
                            int _2644 = int(capsuleParts[_2612].y);
                            float _2646;
                            _2646 = _2609;
                            float _2647;
                            int _2649 = _2641;
                            for (;;)
                            {
                                bool _2658;
                                if (_2649 < (_2641 + _2644))
                                {
                                    _2658 = _2649 < 96;
                                }
                                else
                                {
                                    _2658 = false;
                                }
                                if (_2658)
                                {
                                    float _2723;
                                    do
                                    {
                                        vec3 _2666 = capsuleFrom[_2649].xyz - pass_TEXCOORD0;
                                        vec3 _2670 = capsuleTo[_2649].xyz - capsuleFrom[_2649].xyz;
                                        float _2672 = max(dot(_2670, _2670), 9.9999999392252902907785028219223e-09);
                                        float _2673 = dot(_2602, _2670);
                                        float _2675 = dot(_2670, _2666);
                                        float _2677 = _2672 - (_2673 * _2673);
                                        vec3 _2682 = _2666 + (_2670 * clamp((-_2675) / _2672, 0.0, 1.0));
                                        if (dot(_2682, _2682) < ((2.25 * capsuleFrom[_2649].w) * capsuleFrom[_2649].w))
                                        {
                                            _2723 = 1.0;
                                            break;
                                        }
                                        float _2698;
                                        if (_2677 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2698 = clamp(((dot(_2602, _2666) * _2672) - (_2673 * _2675)) / _2677, 0.0, _2600);
                                        }
                                        else
                                        {
                                            _2698 = 0.0;
                                        }
                                        vec3 _2704 = _2666 + (_2670 * clamp(((_2673 * _2698) - _2675) / _2672, 0.0, 1.0));
                                        float _2706 = clamp(dot(_2602, _2704), 0.0, _2600);
                                        float _2707 = max(_2706, capsuleFrom[_2649].w);
                                        float _2711 = length(_2704 - (_2602 * _2706)) / _2707;
                                        float _2712 = capsuleFrom[_2649].w / _2707;
                                        _2723 = 1.0 - clamp((min(_2711 + _2712, _2607) - max(_2711 - _2712, -_2607)) / (2.0 * _2607), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2647 = _2646 * _2723;
                                    _2646 = _2647;
                                    _2649++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _2610 = _2646;
                            int _2613 = _2612 + 1;
                            _2609 = _2610;
                            _2612 = _2613;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2725 = _2590 * _2609;
                }
                else
                {
                    _2725 = _2590;
                }
                _2470 = _2469 + _2725;
            }
            else
            {
                _2470 = _2469;
            }
            _2469 = _2470;
            _2472++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2745;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2738 = texture(texture5, pass_TEXCOORD1).xyz;
        _2745 = surfaceGlow.xyz * (_2738 * ((_2738 * ((_2738 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2745 = surfaceGlow.xyz;
    }
    vec3 _2749 = (_2469 + _2745) * exposure;
    vec3 _2822;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2822 = _2749;
            break;
        }
        vec3 _2757 = pass_TEXCOORD0 - viewPos;
        float _2759 = max(length(_2757), 0.001000000047497451305389404296875);
        float _2761 = dot(_2757, sunDirection) / _2759;
        float _2764 = airAhead * airAhead;
        float _2770 = inversesqrt(max((1.0 + _2764) - ((2.0 * airAhead) * _2761), 9.9999997473787516355514526367188e-05));
        float _2799 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2802 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2803 = _2802 - _2799;
        float _2817;
        if (abs(_2803) > 0.001000000047497451305389404296875)
        {
            _2817 = (exp(-_2799) - exp(-_2802)) / _2803;
        }
        else
        {
            _2817 = exp(-_2799);
        }
        _2822 = mix(((airEven * (1.0 + (_2761 * _2761))) + (airForward * ((((1.0 - _2764) * _2770) * _2770) * _2770))) + airAround, _2749, exp((-airHides) * (_2759 * _2817)));
        break;
    } while(false);
    vec3 _2860;
    if (isUnbounded != 0)
    {
        _2860 = _2822;
    }
    else
    {
        vec3 _2859;
        do
        {
            float _2835 = max(_2822.x, max(_2822.y, _2822.z));
            if (_2835 < 0.7599999904632568359375)
            {
                _2859 = _2822;
                break;
            }
            float _2841 = 1.0 - (0.0576000027358531951904296875 / (_2835 + (-0.519999980926513671875)));
            _2859 = mix(mix(vec3(_2841), (_2822 * _2841) / vec3(_2835), vec3(1.0 / ((0.1500000059604644775390625 * (_2835 - _2841)) + 1.0))), mix(_2822, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2822, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2822)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2860 = _2859;
    }
    bool _2865;
    vec3 _2883;
    do
    {
        _2865 = mistAhead.w <= 0.0;
        if (_2865)
        {
            _2883 = viewPos;
            break;
        }
        vec3 _2870 = pass_TEXCOORD0 - mistEye;
        _2883 = mistEye + (_2870 * min(1.0 / max(dot(_2870, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2955;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2955 = _2860;
            break;
        }
        vec3 _2891 = pass_TEXCOORD0 - _2883;
        float _2896 = sqrt(dot(_2891, _2891) * dot(sunDirection.xz, sunDirection.xz));
        float _2905;
        if (_2896 > 9.9999997473787516355514526367188e-05)
        {
            _2905 = clamp(dot(_2891.xz, sunDirection.xz) / _2896, 0.0, 1.0);
        }
        else
        {
            _2905 = 0.0;
        }
        float _2932 = max((_2883.y - fogFloor) * fogThinning, -4.0);
        float _2935 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2936 = _2935 - _2932;
        float _2950;
        if (abs(_2936) > 0.001000000047497451305389404296875)
        {
            _2950 = (exp(-_2932) - exp(-_2935)) / _2936;
        }
        else
        {
            _2950 = exp(-_2932);
        }
        _2955 = mix(mix(fogColor, fogSunColor, vec3(_2905)) + (fogGlow * pow(clamp(dot(normalize(_2891), sunDirection), 0.0, 1.0), 12.0)), _2860, vec3(exp(((-fogThickness) * length(_2891)) * _2950)));
        break;
    } while(false);
    vec3 _3089;
    do
    {
        if (_2865)
        {
            _3089 = _2955;
            break;
        }
        vec3 _2962 = pass_TEXCOORD0 - mistEye;
        float _2966 = dot(_2962, mistAhead.xyz);
        vec2 _2980 = vec2(0.5) + ((vec2(dot(_2962, mistAcross.xyz), dot(_2962, mistUpward.xyz)) * 0.5) / vec2(max(_2966, 9.9999997473787516355514526367188e-05)));
        float _2988 = sqrt(clamp(_2966 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2991 = floor(_2988 + (-0.5));
        float _2992 = (_2988 - 1.0) - _2991;
        float _2993 = _2991 - 1.0;
        vec4 _3018;
        do
        {
            if (_2993 < 0.0)
            {
                _3018 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3008 = mistTile.xy * 0.5;
            _3018 = textureLod(mistMap, (vec2(_2993 - mistTile.z * trunc(_2993 / mistTile.z), floor(_2993 / mistTile.z)) + clamp(_2980, _3008, vec2(1.0) - _3008)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3019 = 0.5 - _2992;
        float _3025 = min(_2991 + 1.0, mistUpward.w - 1.0);
        vec4 _3050;
        do
        {
            if (_3025 < 0.0)
            {
                _3050 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3040 = mistTile.xy * 0.5;
            _3050 = textureLod(mistMap, (vec2(_3025 - mistTile.z * trunc(_3025 / mistTile.z), floor(_3025 / mistTile.z)) + clamp(_2980, _3040, vec2(1.0) - _3040)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3051 = 0.5 + _2992;
        vec4 _3079;
        do
        {
            if (_2991 < 0.0)
            {
                _3079 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3069 = mistTile.xy * 0.5;
            _3079 = textureLod(mistMap, (vec2(_2991 - mistTile.z * trunc(_2991 / mistTile.z), floor(_2991 / mistTile.z)) + clamp(_2980, _3069, vec2(1.0) - _3069)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _3084 = ((_3018 * ((0.5 * _3019) * _3019)) + (_3079 * (0.75 - (_2992 * _2992)))) + (_3050 * ((0.5 * _3051) * _3051));
        _3089 = (_2955 * _3084.w) + _3084.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_3089, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
