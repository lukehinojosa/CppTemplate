// Made from lit_plain_rooms_capsules_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. c8c38ae8d077dd18
vec3 _283;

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
    vec3 _318 = normalize(pass_TEXCOORD3);
    vec3 _319 = dFdx(pass_TEXCOORD0);
    vec3 _320 = dFdy(pass_TEXCOORD0);
    vec3 _321 = cross(_319, _320);
    vec3 _328;
    if (dot(_321, _318) < 0.0)
    {
        _328 = -_321;
    }
    else
    {
        _328 = _321;
    }
    vec2 _333 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _334 = _319.xz;
    vec2 _335 = _334 * paintLook.x;
    vec2 _336 = _320.xz;
    vec2 _337 = _336 * paintLook.x;
    float _338 = _318.x;
    float _340 = _318.z;
    bool _342 = abs(_338) > abs(_340);
    vec2 _348;
    if (_342)
    {
        _348 = pass_TEXCOORD0.zy;
    }
    else
    {
        _348 = pass_TEXCOORD0.xy;
    }
    vec2 _349 = _348 * paintLook.x;
    vec2 _355;
    if (_342)
    {
        _355 = _319.zy;
    }
    else
    {
        _355 = _319.xy;
    }
    vec2 _356 = _355 * paintLook.x;
    vec2 _362;
    if (_342)
    {
        _362 = _320.zy;
    }
    else
    {
        _362 = _320.xy;
    }
    vec2 _363 = _362 * paintLook.x;
    float _364 = _318.y;
    float _365 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _364);
    float _366 = 1.0 - _365;
    float _367 = _333.x;
    float _369 = _333.y;
    vec2 _376 = vec2((_367 * 0.800000011920928955078125) - (_369 * 0.60000002384185791015625), (_367 * 0.60000002384185791015625) + (_369 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _377 = _335.x;
    float _379 = _335.y;
    vec2 _386 = vec2((_377 * 0.800000011920928955078125) - (_379 * 0.60000002384185791015625), (_377 * 0.60000002384185791015625) + (_379 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _387 = _337.x;
    float _389 = _337.y;
    vec2 _396 = vec2((_387 * 0.800000011920928955078125) - (_389 * 0.60000002384185791015625), (_387 * 0.60000002384185791015625) + (_389 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _308[5];
    _308[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _308[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _308[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _308[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _308[0] = clamp((((1.0 - _308[1]) - _308[2]) - _308[3]) - _308[4], 0.0, 1.0);
    float _426;
    float _429;
    _426 = paintLayers[3].w;
    _429 = 0.0;
    vec4 _309[5];
    vec3 _310[5];
    vec3 _311[5];
    float _427;
    float _430;
    for (int _431 = 0; _431 < 5; _426 = _427, _429 = _430, _431++)
    {
        _309[_431] = vec4(0.0);
        _310[_431] = vec3(0.0);
        _311[_431] = vec3(1.0);
        if (_308[_431] > 0.0040000001899898052215576171875)
        {
            vec4 _483;
            if (_366 < 1.0)
            {
                vec4 _482;
                do
                {
                    if (_431 == 0)
                    {
                        _482 = textureGrad(texture0, _333, _335, _337);
                        break;
                    }
                    if (_431 == 1)
                    {
                        _482 = textureGrad(texture1, _333, _335, _337);
                        break;
                    }
                    if (_431 == 2)
                    {
                        _482 = textureGrad(texture2, _333, _335, _337);
                        break;
                    }
                    if (_431 == 3)
                    {
                        _482 = textureGrad(texture3, _333, _335, _337);
                        break;
                    }
                    _482 = textureGrad(texture4, _333, _335, _337);
                    break;
                } while(false);
                _483 = _482;
            }
            else
            {
                _483 = vec4(0.0);
            }
            vec4 _523;
            if (_366 > 0.0)
            {
                vec4 _522;
                do
                {
                    if (_431 == 0)
                    {
                        _522 = textureGrad(texture0, _349, _356, _363);
                        break;
                    }
                    if (_431 == 1)
                    {
                        _522 = textureGrad(texture1, _349, _356, _363);
                        break;
                    }
                    if (_431 == 2)
                    {
                        _522 = textureGrad(texture2, _349, _356, _363);
                        break;
                    }
                    if (_431 == 3)
                    {
                        _522 = textureGrad(texture3, _349, _356, _363);
                        break;
                    }
                    _522 = textureGrad(texture4, _349, _356, _363);
                    break;
                } while(false);
                _523 = _522;
            }
            else
            {
                _523 = vec4(0.0);
            }
            _309[_431] = mix(_483, _523, vec4(_366));
            vec4 _560;
            do
            {
                if (_431 == 0)
                {
                    _560 = textureGrad(texture0, _376, _386, _396);
                    break;
                }
                if (_431 == 1)
                {
                    _560 = textureGrad(texture1, _376, _386, _396);
                    break;
                }
                if (_431 == 2)
                {
                    _560 = textureGrad(texture2, _376, _386, _396);
                    break;
                }
                if (_431 == 3)
                {
                    _560 = textureGrad(texture3, _376, _386, _396);
                    break;
                }
                _560 = textureGrad(texture4, _376, _386, _396);
                break;
            } while(false);
            _309[_431].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _560.z));
            vec2 _571 = ((_483.xy * 2.0) - vec2(1.0)) * (_365 * 2.0);
            vec2 _576 = ((_523.xy * 2.0) - vec2(1.0)) * (_366 * 2.0);
            vec3 _589;
            if (_342)
            {
                _589 = vec3(0.0, _576.yx);
            }
            else
            {
                _589 = vec3(_576, 0.0);
            }
            _310[_431] = vec3(_571.x, 0.0, _571.y) + _589;
            float _1324;
            if (_431 == 3)
            {
                float _594 = length(_319);
                float _595 = length(_320);
                float _599 = max(min(_594, _595), max(_594, _595) * 0.300000011920928955078125);
                vec2 _603 = pass_TEXCOORD0.xz - paintSand[0].xy;
                vec3 _627;
                if (paintSand[1].x > 0.0)
                {
                    vec2 _611 = abs(_603 - paintSand[0].zw);
                    _627 = textureLod(texture5, _603 * paintSand[1].x, 0.0).xyz * (1.0 - smoothstep(0.85000002384185791015625, 1.0, max(_611.x, _611.y) / paintSand[1].y));
                }
                else
                {
                    _627 = vec3(0.0);
                }
                float _629 = smoothstep(0.0500000007450580596923828125, 0.60000002384185791015625, _627.x);
                float _631 = (1.0 - _629) * _365;
                vec2 _1036;
                float _1037;
                if (_631 > 0.0)
                {
                    vec3 _1028;
                    do
                    {
                        vec2 _640 = pass_TEXCOORD0.xz * 1.0499999523162841796875;
                        vec2 _641 = floor(_640);
                        ivec2 _642 = ivec2(_641);
                        vec2 _643 = _640 - _641;
                        vec2 _647 = (_643 * _643) * (vec2(3.0) - (_643 * 2.0));
                        uint _658 = ((uint(_642.x) * 73856093u) ^ (uint(_642.y) * 19349663u)) ^ 250478373u;
                        uint _661 = (_658 ^ (_658 >> 15u)) * 2246822519u;
                        uint _664 = (_661 ^ (_661 >> 13u)) * 3266489917u;
                        float _669 = float((_664 ^ (_664 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _670 = _642 + ivec2(1, 0);
                        uint _678 = ((uint(_670.x) * 73856093u) ^ (uint(_670.y) * 19349663u)) ^ 250478373u;
                        uint _681 = (_678 ^ (_678 >> 15u)) * 2246822519u;
                        uint _684 = (_681 ^ (_681 >> 13u)) * 3266489917u;
                        float _689 = float((_684 ^ (_684 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _690 = _642 + ivec2(0, 1);
                        uint _698 = ((uint(_690.x) * 73856093u) ^ (uint(_690.y) * 19349663u)) ^ 250478373u;
                        uint _701 = (_698 ^ (_698 >> 15u)) * 2246822519u;
                        uint _704 = (_701 ^ (_701 >> 13u)) * 3266489917u;
                        float _709 = float((_704 ^ (_704 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _712 = _642 + ivec2(1);
                        uint _720 = ((uint(_712.x) * 73856093u) ^ (uint(_712.y) * 19349663u)) ^ 250478373u;
                        uint _723 = (_720 ^ (_720 >> 15u)) * 2246822519u;
                        uint _726 = (_723 ^ (_723 >> 13u)) * 3266489917u;
                        float _732 = ((_669 - _689) - _709) + (float((_726 ^ (_726 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _733 = _689 - _669;
                        float _734 = _709 - _669;
                        float _741 = _647.x;
                        float _744 = _647.y;
                        float _751 = ((((_669 + (_733 * _741)) + (_734 * _744)) + ((_732 * _741) * _744)) * 2.0) - 1.0;
                        vec2 _755 = pass_TEXCOORD0.xz * 3.099999904632568359375;
                        vec2 _756 = floor(_755);
                        ivec2 _757 = ivec2(_756);
                        vec2 _758 = _755 - _756;
                        vec2 _762 = (_758 * _758) * (vec2(3.0) - (_758 * 2.0));
                        uint _773 = ((uint(_757.x) * 73856093u) ^ (uint(_757.y) * 19349663u)) ^ 417463955u;
                        uint _776 = (_773 ^ (_773 >> 15u)) * 2246822519u;
                        uint _779 = (_776 ^ (_776 >> 13u)) * 3266489917u;
                        float _784 = float((_779 ^ (_779 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _785 = _757 + ivec2(1, 0);
                        uint _793 = ((uint(_785.x) * 73856093u) ^ (uint(_785.y) * 19349663u)) ^ 417463955u;
                        uint _796 = (_793 ^ (_793 >> 15u)) * 2246822519u;
                        uint _799 = (_796 ^ (_796 >> 13u)) * 3266489917u;
                        float _804 = float((_799 ^ (_799 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _805 = _757 + ivec2(0, 1);
                        uint _813 = ((uint(_805.x) * 73856093u) ^ (uint(_805.y) * 19349663u)) ^ 417463955u;
                        uint _816 = (_813 ^ (_813 >> 15u)) * 2246822519u;
                        uint _819 = (_816 ^ (_816 >> 13u)) * 3266489917u;
                        float _824 = float((_819 ^ (_819 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _827 = _757 + ivec2(1);
                        uint _835 = ((uint(_827.x) * 73856093u) ^ (uint(_827.y) * 19349663u)) ^ 417463955u;
                        uint _838 = (_835 ^ (_835 >> 15u)) * 2246822519u;
                        uint _841 = (_838 ^ (_838 >> 13u)) * 3266489917u;
                        float _847 = ((_784 - _804) - _824) + (float((_841 ^ (_841 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _848 = _804 - _784;
                        float _849 = _824 - _784;
                        float _856 = _762.x;
                        float _859 = _762.y;
                        float _866 = ((((_784 + (_848 * _856)) + (_849 * _859)) + ((_847 * _856) * _859)) * 2.0) - 1.0;
                        vec2 _882 = ((paintSand[1].zw * vec2(10.5263156890869140625)) + (vec3((((_643 * 6.0) * (vec2(1.0) - _643)) * (vec2(_733, _734) + (_647.yx * _732))) * 2.0, _751).xy * 1.5750000476837158203125)) + (vec3((((_758 * 6.0) * (vec2(1.0) - _758)) * (vec2(_848, _849) + (_762.yx * _847))) * 2.0, _866).xy * 0.99199998378753662109375);
                        float _887 = abs(dot(_882, _334)) + abs(dot(_882, _336));
                        float _889 = 1.0 - smoothstep(0.25, 0.699999988079071044921875, _887);
                        if (_889 <= 0.0)
                        {
                            _1028 = vec3(0.0, 0.0, 0.4000000059604644775390625);
                            break;
                        }
                        vec2 _893 = pass_TEXCOORD0.xz * 0.800000011920928955078125;
                        vec2 _894 = floor(_893);
                        ivec2 _895 = ivec2(_894);
                        vec2 _896 = _893 - _894;
                        vec2 _900 = (_896 * _896) * (vec2(3.0) - (_896 * 2.0));
                        uint _908 = ((uint(_895.x) * 73856093u) ^ (uint(_895.y) * 19349663u)) ^ 584449537u;
                        uint _911 = (_908 ^ (_908 >> 15u)) * 2246822519u;
                        uint _914 = (_911 ^ (_911 >> 13u)) * 3266489917u;
                        float _919 = float((_914 ^ (_914 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _920 = _895 + ivec2(1, 0);
                        uint _928 = ((uint(_920.x) * 73856093u) ^ (uint(_920.y) * 19349663u)) ^ 584449537u;
                        uint _931 = (_928 ^ (_928 >> 15u)) * 2246822519u;
                        uint _934 = (_931 ^ (_931 >> 13u)) * 3266489917u;
                        float _939 = float((_934 ^ (_934 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _940 = _895 + ivec2(0, 1);
                        uint _948 = ((uint(_940.x) * 73856093u) ^ (uint(_940.y) * 19349663u)) ^ 584449537u;
                        uint _951 = (_948 ^ (_948 >> 15u)) * 2246822519u;
                        uint _954 = (_951 ^ (_951 >> 13u)) * 3266489917u;
                        float _959 = float((_954 ^ (_954 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _962 = _895 + ivec2(1);
                        uint _970 = ((uint(_962.x) * 73856093u) ^ (uint(_962.y) * 19349663u)) ^ 584449537u;
                        uint _973 = (_970 ^ (_970 >> 15u)) * 2246822519u;
                        uint _976 = (_973 ^ (_973 >> 13u)) * 3266489917u;
                        float _984 = _900.x;
                        float _988 = _900.y;
                        float _1000 = 0.4000000059604644775390625 + (0.60000002384185791015625 * clamp(((((((_919 + ((_939 - _919) * _984)) + ((_959 - _919) * _988)) + (((((_919 - _939) - _959) + (float((_976 ^ (_976 >> 16u)) >> 8u) * 5.9604644775390625e-08)) * _984) * _988)) * 2.0) - 1.0) * 0.89999997615814208984375) + 0.550000011920928955078125, 0.0, 1.0));
                        float _1001 = fract(((dot(pass_TEXCOORD0.xz, paintSand[1].zw) * 10.5263156890869140625) + (_751 * 1.5)) + (_866 * 0.319999992847442626953125));
                        float _1003 = clamp(_1001 * 1.470588207244873046875, 0.0, 1.0);
                        float _1008 = max(0.0500000007450580596923828125, _887 * 0.5);
                        float _1011 = smoothstep(0.680000007152557373046875 - _1008, 0.680000007152557373046875 + _1008, _1001);
                        float _1013 = 1.0 - clamp((_1001 - 0.680000007152557373046875) * 3.125, 0.0, 1.0);
                        vec2 _1022 = _882 * (((mix(_1003 * 2.94117641448974609375, _1013 * (-6.25), _1011) * 0.0089999996125698089599609375) * _1000) * _889);
                        _1028 = vec3(_1022, mix(0.4000000059604644775390625, mix(_1003 * _1003, _1013 * _1013, _1011), _1000 * _889));
                        break;
                    } while(false);
                    vec3 _1029 = _1028 * _631;
                    _1036 = _1029.xy;
                    _1037 = 1.0 + ((_1029.z - (0.4000000059604644775390625 * _631)) * 0.119999997317790985107421875);
                }
                else
                {
                    _1036 = vec2(0.0);
                    _1037 = 1.0;
                }
                float _1041 = (_629 * mix(0.25, 1.0, _627.y)) * _364;
                float _1044 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _599 * 33.33333587646484375);
                vec3 _1165;
                if (_1044 > 0.0)
                {
                    vec2 _1049 = pass_TEXCOORD0.xz * vec2(33.33333587646484375);
                    vec2 _1050 = floor(_1049);
                    ivec2 _1051 = ivec2(_1050);
                    vec2 _1052 = _1049 - _1050;
                    vec2 _1056 = (_1052 * _1052) * (vec2(3.0) - (_1052 * 2.0));
                    uint _1067 = ((uint(_1051.x) * 73856093u) ^ (uint(_1051.y) * 19349663u)) ^ 918420701u;
                    uint _1070 = (_1067 ^ (_1067 >> 15u)) * 2246822519u;
                    uint _1073 = (_1070 ^ (_1070 >> 13u)) * 3266489917u;
                    float _1078 = float((_1073 ^ (_1073 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1079 = _1051 + ivec2(1, 0);
                    uint _1087 = ((uint(_1079.x) * 73856093u) ^ (uint(_1079.y) * 19349663u)) ^ 918420701u;
                    uint _1090 = (_1087 ^ (_1087 >> 15u)) * 2246822519u;
                    uint _1093 = (_1090 ^ (_1090 >> 13u)) * 3266489917u;
                    float _1098 = float((_1093 ^ (_1093 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1099 = _1051 + ivec2(0, 1);
                    uint _1107 = ((uint(_1099.x) * 73856093u) ^ (uint(_1099.y) * 19349663u)) ^ 918420701u;
                    uint _1110 = (_1107 ^ (_1107 >> 15u)) * 2246822519u;
                    uint _1113 = (_1110 ^ (_1110 >> 13u)) * 3266489917u;
                    float _1118 = float((_1113 ^ (_1113 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1121 = _1051 + ivec2(1);
                    uint _1129 = ((uint(_1121.x) * 73856093u) ^ (uint(_1121.y) * 19349663u)) ^ 918420701u;
                    uint _1132 = (_1129 ^ (_1129 >> 15u)) * 2246822519u;
                    uint _1135 = (_1132 ^ (_1132 >> 13u)) * 3266489917u;
                    float _1141 = ((_1078 - _1098) - _1118) + (float((_1135 ^ (_1135 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1142 = _1098 - _1078;
                    float _1143 = _1118 - _1078;
                    float _1150 = _1056.x;
                    float _1153 = _1056.y;
                    _1165 = vec3((((_1052 * 6.0) * (vec2(1.0) - _1052)) * (vec2(_1142, _1143) + (_1056.yx * _1141))) * 2.0, ((((_1078 + (_1142 * _1150)) + (_1143 * _1153)) + ((_1141 * _1150) * _1153)) * 2.0) - 1.0) * _1044;
                }
                else
                {
                    _1165 = vec3(0.0);
                }
                float _1172 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _599 * 249.9999847412109375);
                vec3 _1293;
                if (_1172 > 0.0)
                {
                    vec2 _1177 = pass_TEXCOORD0.xz * vec2(249.9999847412109375);
                    vec2 _1178 = floor(_1177);
                    ivec2 _1179 = ivec2(_1178);
                    vec2 _1180 = _1177 - _1178;
                    vec2 _1184 = (_1180 * _1180) * (vec2(3.0) - (_1180 * 2.0));
                    uint _1195 = ((uint(_1179.x) * 73856093u) ^ (uint(_1179.y) * 19349663u)) ^ 1419377447u;
                    uint _1198 = (_1195 ^ (_1195 >> 15u)) * 2246822519u;
                    uint _1201 = (_1198 ^ (_1198 >> 13u)) * 3266489917u;
                    float _1206 = float((_1201 ^ (_1201 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1207 = _1179 + ivec2(1, 0);
                    uint _1215 = ((uint(_1207.x) * 73856093u) ^ (uint(_1207.y) * 19349663u)) ^ 1419377447u;
                    uint _1218 = (_1215 ^ (_1215 >> 15u)) * 2246822519u;
                    uint _1221 = (_1218 ^ (_1218 >> 13u)) * 3266489917u;
                    float _1226 = float((_1221 ^ (_1221 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1227 = _1179 + ivec2(0, 1);
                    uint _1235 = ((uint(_1227.x) * 73856093u) ^ (uint(_1227.y) * 19349663u)) ^ 1419377447u;
                    uint _1238 = (_1235 ^ (_1235 >> 15u)) * 2246822519u;
                    uint _1241 = (_1238 ^ (_1238 >> 13u)) * 3266489917u;
                    float _1246 = float((_1241 ^ (_1241 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1249 = _1179 + ivec2(1);
                    uint _1257 = ((uint(_1249.x) * 73856093u) ^ (uint(_1249.y) * 19349663u)) ^ 1419377447u;
                    uint _1260 = (_1257 ^ (_1257 >> 15u)) * 2246822519u;
                    uint _1263 = (_1260 ^ (_1260 >> 13u)) * 3266489917u;
                    float _1269 = ((_1206 - _1226) - _1246) + (float((_1263 ^ (_1263 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1270 = _1226 - _1206;
                    float _1271 = _1246 - _1206;
                    float _1278 = _1184.x;
                    float _1281 = _1184.y;
                    _1293 = vec3((((_1180 * 6.0) * (vec2(1.0) - _1180)) * (vec2(_1270, _1271) + (_1184.yx * _1269))) * 2.0, ((((_1206 + (_1270 * _1278)) + (_1271 * _1281)) + ((_1269 * _1278) * _1281)) * 2.0) - 1.0) * _1172;
                }
                else
                {
                    _1293 = vec3(0.0);
                }
                vec2 _1296 = (_1036 + (_1165.xy * mix(0.02999999932944774627685546875, 0.119999997317790985107421875, _1041))) + (_1293.xy * 0.100000001490116119384765625);
                float _1307 = smoothstep(0.0500000007450580596923828125, 0.75, _627.y + ((_1165.z * 0.1500000059604644775390625) * _627.y));
                _311[_431] = (mix(vec3(1.0), vec3(0.4699999988079071044921875, 0.439999997615814208984375, 0.4199999868869781494140625), vec3(_1307)) * (_1037 + ((_1293.z * 0.0500000007450580596923828125) + (_1165.z * mix(0.014999999664723873138427734375, 0.0500000007450580596923828125, _1041))))) * mix(1.0, 0.87999999523162841796875, _627.z);
                _310[_431] += (vec3(_1296.x, 0.0, _1296.y) * (1.0 - (0.800000011920928955078125 * _627.z)));
                _1324 = mix(mix(paintLayers[3].w, 0.62000000476837158203125, _1307), 0.119999997317790985107421875, _627.z);
            }
            else
            {
                _1324 = _426;
            }
            _427 = _1324;
            _430 = max(_429, _309[_431].w + (_308[_431] * 1.60000002384185791015625));
        }
        else
        {
            _427 = _426;
            _430 = _429;
        }
    }
    vec2 _1332;
    vec3 _1335;
    vec3 _1337;
    float _1339;
    _1332 = vec2(0.0);
    _1335 = vec3(0.0);
    _1337 = vec3(0.0);
    _1339 = 0.0;
    vec2 _1333;
    vec3 _1336;
    vec3 _1338;
    float _1340;
    for (int _1341 = 0; _1341 < 5; _1332 = _1333, _1335 = _1336, _1337 = _1338, _1339 = _1340, _1341++)
    {
        float _1360;
        if (_308[_1341] > 0.0040000001899898052215576171875)
        {
            _1360 = max(((_309[_1341].w + (_308[_1341] * 1.60000002384185791015625)) - _429) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _1360 = 0.0;
        }
        _1336 = _1335 + ((paintLayers[_1341].xyz * _311[_1341]) * ((_309[_1341].z * 2.0) * _1360));
        _1338 = _1337 + (_310[_1341] * _1360);
        float _1381;
        if (_1341 == 3)
        {
            _1381 = _426;
        }
        else
        {
            _1381 = paintLayers[_1341].w;
        }
        _1333 = _1332 + (vec2(_1381, _309[_1341].w) * _1360);
        _1340 = _1339 + _1360;
    }
    float _1386 = max(_1339, 9.9999997473787516355514526367188e-05);
    float _1389 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _1390 = vec3(_1386);
    float _1392 = 1.0 - _1389;
    vec3 _1395 = normalize(_318 - ((_1337 / _1390) * _1392));
    float _1398 = mix(_1332.x / _1386, 1.0, _1389);
    float _1413;
    if (_308[0] > 0.0040000001899898052215576171875)
    {
        _1413 = 0.5 + _309[0].z;
    }
    else
    {
        _1413 = 1.0;
    }
    vec3 _1415;
    _1415 = vec3(0.0);
    for (int _1418 = 0; _1418 < 5; )
    {
        _1415 += (max((pow(max(paintLayers[_1418].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _308[_1418]);
        _1418++;
        continue;
    }
    vec3 _1443 = clamp((pass_TEXCOORD2.xyz - (_1415 * _1392)) / vec3(max(_1389, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _1451 = mix(_1335 / _1390, (_1443 * ((_1443 * ((_1443 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _1413, vec3(_1389));
    vec3 _1457 = normalize(viewPos - pass_TEXCOORD0);
    float _1470;
    if ((surfaceMaps & 1) != 0)
    {
        _1470 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _1470 = surfaceNumbers.x;
    }
    vec3 _1518;
    float _1519;
    if (surfaceWetness > 0.0)
    {
        vec3 _1476 = pass_TEXCOORD0 * 9.0;
        float _1477 = _1476.x;
        float _1478 = _1476.z;
        float _1486 = _1476.y;
        float _1511 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_1477 + (2.099999904632568359375 * sin(_1478 * 0.699999988079071044921875))) + sin((_1478 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_1477 * 0.800000011920928955078125) + _1486)))) + (0.5 * sin(((_1477 + _1478) * 2.900000095367431640625) + (_1486 * 2.0)))) * 0.01200000010430812835693359375)));
        _1518 = _1451 * mix(1.0, 0.5, _1511 * (1.0 - _1470));
        _1519 = mix(_1398, min(_1398, 0.180000007152557373046875), _1511);
    }
    else
    {
        _1518 = _1451;
        _1519 = _1398;
    }
    float _1520 = clamp(_1519, 0.07999999821186065673828125, 1.0);
    vec3 _1521 = dFdx(_1395);
    vec3 _1522 = dFdy(_1395);
    float _1527 = _1520 * _1520;
    float _1533 = sqrt(sqrt(clamp((_1527 * _1527) + min(0.25 * (dot(_1521, _1521) + dot(_1522, _1522)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1535 = _1518 * (1.0 - _1470);
    vec3 _1543 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1518, vec3(_1470)) * _1392;
    vec3 _1548 = normalize(sunDirection);
    float _1549 = _1533 * _1533;
    float _1550 = max(_1549, 0.02999999932944774627685546875);
    vec3 _1551 = _1395 * _1395;
    float _1557 = _1551.x;
    float _1564 = _1551.y;
    float _1572 = _1551.z;
    vec3 _1575 = (((ambientCube[int(_1395.x < 0.0)] * _1557) + (ambientCube[(_1395.y < 0.0) ? 3 : 2] * _1564)) + (ambientCube[(_1395.z < 0.0) ? 5 : 4] * _1572)).xyz;
    float _1620;
    vec3 _1621;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1584 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1589 = _318 * _318;
        vec3 _1614 = ((_1584 * _1584) * bakedRange) * clamp(_1575 / max((((ambientCube[int(_338 < 0.0)] * _1589.x) + (ambientCube[(_364 < 0.0) ? 3 : 2] * _1589.y)) + (ambientCube[(_340 < 0.0) ? 5 : 4] * _1589.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1620 = clamp(dot(_1614, vec3(0.333000004291534423828125)) / max(dot(_1575, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1621 = _1614;
    }
    else
    {
        _1620 = 1.0;
        _1621 = _1575;
    }
    vec3 _1630 = -_1395;
    vec3 _1651 = (((ambientCube[int(_1630.x < 0.0)] * _1557) + (ambientCube[(_1630.y < 0.0) ? 3 : 2] * _1564)) + (ambientCube[(_1630.z < 0.0) ? 5 : 4] * _1572)).xyz;
    vec3 _1658 = reflect(-_1457, _1395);
    vec4 _1660 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1533) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1661 = _1660.x;
    vec2 _1671 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1661 * _1661, exp2((-9.27999973297119140625) * max(dot(_1395, _1457), 0.001000000047497451305389404296875))) * _1661) + _1660.y)) + _1660.zw;
    float _1682;
    _1682 = 0.0;
    float _1683;
    int _1685 = 0;
    for (;;)
    {
        bool _1695;
        if (_1685 < 16)
        {
            _1695 = _1685 < capsuleCount;
        }
        else
        {
            _1695 = false;
        }
        if (_1695)
        {
            vec3 _1700 = capsuleBodies[_1685].xyz - pass_TEXCOORD0;
            if (dot(_1700, _1700) > (capsuleBodies[_1685].w * capsuleBodies[_1685].w))
            {
                _1683 = _1682;
                int _1686 = _1685 + 1;
                _1682 = _1683;
                _1685 = _1686;
                continue;
            }
            int _1710 = int(capsuleParts[_1685].x);
            int _1713 = int(capsuleParts[_1685].y);
            float _1715;
            _1715 = _1682;
            float _1716;
            int _1718 = _1710;
            for (;;)
            {
                bool _1727;
                if (_1718 < (_1710 + _1713))
                {
                    _1727 = _1718 < 96;
                }
                else
                {
                    _1727 = false;
                }
                if (_1727)
                {
                    vec3 _1737 = ((capsuleFrom[_1718].xyz + capsuleTo[_1718].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1737, _1737) < (capsuleTo[_1718].w * capsuleTo[_1718].w))
                    {
                        vec3 _1746 = capsuleFrom[_1718].xyz - pass_TEXCOORD0;
                        vec3 _1747 = capsuleTo[_1718].xyz - pass_TEXCOORD0;
                        vec3 _1748 = _1747 - _1746;
                        float _1750 = max(dot(_1748, _1748), 9.9999999392252902907785028219223e-09);
                        float _1753 = (-dot(_1746, _1748)) / _1750;
                        vec3 _1756 = _1746 + (_1748 * clamp(_1753, 0.0, 1.0));
                        float _1758 = max(length(_1756), capsuleFrom[_1718].w);
                        float _1763 = inversesqrt(_1750);
                        vec3 _1764 = _1748 * _1763;
                        float _1766 = max(length(_1746), capsuleFrom[_1718].w);
                        float _1768 = max(length(_1747), capsuleFrom[_1718].w);
                        float _1794 = capsuleTo[_1718].w - ((0.5 * _1750) * _1763);
                        _1716 = _1715 + ((clamp((((dot(_1395, _1746) / _1766) + (dot(_1395, _1747) / _1768)) + ((2.0 * dot(_1395, _1756)) / _1758)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1758) * _1758) / max(_1794 * _1794, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1718].w * capsuleFrom[_1718].w) / (_1758 * _1758)) + (((0.6366198062896728515625 * capsuleFrom[_1718].w) / max(length(_1746 + (_1748 * _1753)), capsuleFrom[_1718].w)) * abs((dot(_1747, _1764) / _1768) - (dot(_1746, _1764) / _1766)))));
                    }
                    else
                    {
                        _1716 = _1715;
                    }
                    _1715 = _1716;
                    _1718++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1683 = _1715;
            int _1686 = _1685 + 1;
            _1682 = _1683;
            _1685 = _1686;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1808 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _1332.y / _1386)), 1.0, _1389) * exp(-_1682);
    vec3 _2007;
    do
    {
        vec3 _1954;
        bool _1955;
        int _1813 = 0;
        for (;;)
        {
            bool _1824;
            if (_1813 < 4)
            {
                _1824 = _1813 < roomCount;
            }
            else
            {
                _1824 = false;
            }
            if (_1824)
            {
                bool _1840;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1813].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1840 = all(lessThan(pass_TEXCOORD0, roomHigh[_1813].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1840 = false;
                }
                if (_1840)
                {
                    float _1847 = _1658.x;
                    float _1854;
                    if (_1847 < 0.0)
                    {
                        _1854 = min(_1847, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1854 = max(_1847, 9.9999997473787516355514526367188e-06);
                    }
                    float _1855 = _1658.y;
                    float _1862;
                    if (_1855 < 0.0)
                    {
                        _1862 = min(_1855, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1862 = max(_1855, 9.9999997473787516355514526367188e-06);
                    }
                    float _1863 = _1658.z;
                    float _1870;
                    if (_1863 < 0.0)
                    {
                        _1870 = min(_1863, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1870 = max(_1863, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1871 = vec3(_1854, _1862, _1870);
                    vec3 _1879 = max((roomLow[_1813].xyz - pass_TEXCOORD0) / _1871, (roomHigh[_1813].xyz - pass_TEXCOORD0) / _1871);
                    vec3 _1892 = normalize((pass_TEXCOORD0 + (_1871 * max(min(_1879.x, min(_1879.y, _1879.z)), 0.0))) - roomPlace[_1813].xyz);
                    float _1896 = exp2(-floor((clamp((_1533 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1902 = reflectionSize * _1896;
                    vec3 _1912 = _1892 / vec3((abs(_1892.x) + abs(_1892.y)) + abs(_1892.z));
                    vec2 _1930;
                    if (_1912.y >= 0.0)
                    {
                        _1930 = _1912.xz;
                    }
                    else
                    {
                        _1930 = (vec2(1.0) - abs(_1912.zx)) * vec2((_1912.x < 0.0) ? (-1.0) : 1.0, (_1912.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1954 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1896), float(_1813)) + ((((((_1930 * 0.5) + vec2(0.5)) * (_1902 - 2.0)) + vec2(1.0)) / vec2(_1902)) * _1896)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1620, clamp(_1533 * 2.0, 0.0, 1.0));
                    _1955 = true;
                    break;
                }
                _1813++;
                continue;
            }
            else
            {
                _1954 = _283;
                _1955 = false;
                break;
            }
        }
        if (_1955)
        {
            _2007 = _1954;
            break;
        }
        vec3 _2005;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1964 = _1658 * _1658;
                _2005 = (((ambientCube[int(_1658.x < 0.0)] * _1964.x) + (ambientCube[(_1658.y < 0.0) ? 3 : 2] * _1964.y)) + (ambientCube[(_1658.z < 0.0) ? 5 : 4] * _1964.z)).xyz;
                break;
            }
            float _1993 = _1658.y;
            _2005 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1993, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1549, 0.0199999995529651641845703125 + _1549, _1993)));
            break;
        } while(false);
        _2007 = _2005 * _1620;
        break;
    } while(false);
    vec3 _2010 = ((((_1621 * (1.0 + (surfaceMoreSky + (_1389 * paintLook.z)))) + (_1651 * (_1389 * paintLook.w))) * _1535) + (_2007 * ((_1543 * _1671.x) + vec3(_1671.y * clamp(50.0 * _1543.y, 0.0, 1.0))))) * _1808;
    vec3 _2020;
    if (surfaceGlow.w > 0.0)
    {
        _2020 = _2010 + (((_1651 * surfaceGlow.w) * _1535) * _1808);
    }
    else
    {
        _2020 = _2010;
    }
    vec3 _2524;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _2035;
        int _2039;
        float _2269;
        do
        {
            _2035 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _2036 = dFdx(_2035);
            vec3 _2037 = dFdy(_2035);
            _2039 = shadowsEnabled;
            if (_2039 == 0)
            {
                _2269 = 0.0;
                break;
            }
            float _2043 = dot(_318, _1548);
            if (_2043 <= 0.0)
            {
                _2269 = 1.0;
                break;
            }
            if (_2035.z > 1.0)
            {
                _2269 = 0.0;
                break;
            }
            float _2054 = 1.0 - (32.0 * shadowTexel);
            vec2 _2058 = _2035.xy - vec2(0.5);
            vec2 _2063 = abs((_2058 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _2067 = max(_2063.x, _2063.y) * 2.0;
            bool _2074;
            if (_2067 >= _2054)
            {
                _2074 = shadowCount > 1;
            }
            else
            {
                _2074 = false;
            }
            int _2075 = int(_2074);
            bool _2076 = false;
            bool _2077 = true;
            float _2093;
            if (!_2074)
            {
                _2093 = _2067;
            }
            else
            {
                vec2 _2088 = abs((_2058 * shadowAreas[1].x) + shadowAreas[1].yz);
                _2093 = max(_2088.x, _2088.y) * 2.0;
            }
            if (_2093 >= _2054)
            {
                _2269 = 0.0;
                break;
            }
            float _2101 = sqrt(1.0 - min(_2043 * _2043, 1.0)) / _2043;
            float _2102 = _2036.x;
            float _2103 = _2037.y;
            float _2105 = _2036.y;
            float _2106 = _2037.x;
            float _2109 = _2036.z;
            float _2111 = _2037.z;
            vec3 _2144 = vec3(_2036.xy * shadowAreas[_2075].x, _2109);
            vec3 _2149 = vec3(_2037.xy * shadowAreas[_2075].x, _2111);
            int _2152 = 0;
            int _2153 = 0;
            float _2159 = shadowTexel * 0.75;
            float _2160 = _2035.z - ((shadowTexelDepth / shadowAreas[_2075].x) * (1.0 + (2.5 * min(max(_2101, min(((length(vec2((_2109 * _2103) - (_2105 * _2111), (_2102 * _2111) - (_2109 * _2106))) / max(abs((_2102 * _2103) - (_2105 * _2106)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_2101 * 1.5) + 1.0)), 5.0))));
            vec2 _2166 = abs(_2144.xy) + abs(_2149.xy);
            float _2170 = max(max(_2166.x, _2166.y), 1.0000000116860974230803549289703e-07);
            float _2173 = min(1.0, (10.0 * shadowTexel) / _2170);
            float _2174 = 0.560000002384185791015625 * _2173;
            vec3 _2175 = _2144 * _2174;
            float _2176 = 0.189999997615814208984375 * _2173;
            vec3 _2177 = _2144 * _2176;
            vec3 _2178 = _2149 * _2174;
            vec3 _2179 = _2149 * _2176;
            float _2181 = shadowTexel * (-0.75);
            vec3 _2183 = (_2177 + _2178) + vec3(_2181, _2181, 0.0);
            vec2 _2187 = vec2(float(_2075 - 2 * (_2075 / 2)), 0.0) + vec3(((_2058 * shadowAreas[_2075].x) + vec2(0.5)) + shadowAreas[_2075].yz, _2160).xy;
            vec3 _2200 = (_2175 - _2179) + vec3(_2159, _2181, 0.0);
            vec3 _2214 = (_2179 - _2175) + vec3(_2181, _2159, 0.0);
            vec3 _2228 = (vec3(_2159, _2159, 0.0) - _2177) - _2178;
            float _2241 = 2.5 * shadowTexel;
            float _2252 = clamp(((((((textureLod(shadowMap, vec3((_2187 + _2183.xy) * shadowSpace, _2160 + min(_2183.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2187 + _2200.xy) * shadowSpace, _2160 + min(_2200.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2187 + _2214.xy) * shadowSpace, _2160 + min(_2214.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2187 + _2228.xy) * shadowSpace, _2160 + min(_2228.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2241 / clamp(1.5 * _2170, shadowTexel * 0.3125, _2241), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _2253 = 2;
            int _2254 = 1;
            float _2268;
            if ((_2074 ? 2 : 1) < shadowCount)
            {
                _2268 = 1.0 - _2252;
            }
            else
            {
                _2268 = (1.0 - _2252) * clamp((_2054 - _2093) * 8.3333339691162109375, 0.0, 1.0);
            }
            _2269 = _2268;
            break;
        } while(false);
        float _2274 = max(min(0.20000000298023223876953125, _1548.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _2281 = (1.0 - _2269) * (smoothstep(0.0, _2274, dot(_318, _1548)) * smoothstep(0.0, _2274 * 0.5, dot(normalize(_328), _1548)));
        bool _2288;
        if (_2039 != 0)
        {
            _2288 = shadowCount == 0;
        }
        else
        {
            _2288 = true;
        }
        bool _2294;
        if (!_2288)
        {
            _2294 = _2035.z > 1.0;
        }
        else
        {
            _2294 = true;
        }
        bool _2319;
        if (!_2294)
        {
            int _2300 = shadowCount - 1;
            vec2 _2309 = abs(((_2035.xy - vec2(0.5)) * shadowAreas[_2300].x) + shadowAreas[_2300].yz);
            _2319 = (max(_2309.x, _2309.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _2319 = true;
        }
        float _2443;
        if (_2319)
        {
            float _2325 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2327;
            _2327 = 1.0;
            float _2328;
            int _2330 = 0;
            for (;;)
            {
                bool _2340;
                if (_2330 < 16)
                {
                    _2340 = _2330 < capsuleCount;
                }
                else
                {
                    _2340 = false;
                }
                if (_2340)
                {
                    vec3 _2345 = capsuleBodies[_2330].xyz - pass_TEXCOORD0;
                    vec3 _2349 = _2345 - (_1548 * clamp(dot(_2345, _1548), 0.0, 10000.0));
                    if (dot(_2349, _2349) > (capsuleParts[_2330].z * capsuleParts[_2330].z))
                    {
                        _2328 = _2327;
                        int _2331 = _2330 + 1;
                        _2327 = _2328;
                        _2330 = _2331;
                        continue;
                    }
                    int _2359 = int(capsuleParts[_2330].x);
                    int _2362 = int(capsuleParts[_2330].y);
                    float _2364;
                    _2364 = _2327;
                    float _2365;
                    int _2367 = _2359;
                    for (;;)
                    {
                        bool _2376;
                        if (_2367 < (_2359 + _2362))
                        {
                            _2376 = _2367 < 96;
                        }
                        else
                        {
                            _2376 = false;
                        }
                        if (_2376)
                        {
                            float _2441;
                            do
                            {
                                vec3 _2384 = capsuleFrom[_2367].xyz - pass_TEXCOORD0;
                                vec3 _2388 = capsuleTo[_2367].xyz - capsuleFrom[_2367].xyz;
                                float _2390 = max(dot(_2388, _2388), 9.9999999392252902907785028219223e-09);
                                float _2391 = dot(_1548, _2388);
                                float _2393 = dot(_2388, _2384);
                                float _2395 = _2390 - (_2391 * _2391);
                                vec3 _2400 = _2384 + (_2388 * clamp((-_2393) / _2390, 0.0, 1.0));
                                if (dot(_2400, _2400) < ((2.25 * capsuleFrom[_2367].w) * capsuleFrom[_2367].w))
                                {
                                    _2441 = 1.0;
                                    break;
                                }
                                float _2416;
                                if (_2395 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2416 = clamp(((dot(_1548, _2384) * _2390) - (_2391 * _2393)) / _2395, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2416 = 0.0;
                                }
                                vec3 _2422 = _2384 + (_2388 * clamp(((_2391 * _2416) - _2393) / _2390, 0.0, 1.0));
                                float _2424 = clamp(dot(_1548, _2422), 0.0, 10000.0);
                                float _2425 = max(_2424, capsuleFrom[_2367].w);
                                float _2429 = length(_2422 - (_1548 * _2424)) / _2425;
                                float _2430 = capsuleFrom[_2367].w / _2425;
                                _2441 = 1.0 - clamp((min(_2429 + _2430, _2325) - max(_2429 - _2430, -_2325)) / (2.0 * _2325), 0.0, 1.0);
                                break;
                            } while(false);
                            _2365 = _2364 * _2441;
                            _2364 = _2365;
                            _2367++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2328 = _2364;
                    int _2331 = _2330 + 1;
                    _2327 = _2328;
                    _2330 = _2331;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2443 = _2281 * _2327;
        }
        else
        {
            _2443 = _2281;
        }
        float _2444 = dot(_1395, _1548);
        vec3 _2447 = normalize(_1548 + _1457);
        vec3 _2448 = cross(_1395, _2447);
        float _2450 = clamp(dot(_1548, _2447), 0.0, 1.0);
        float _2453 = clamp(dot(_1395, _2447), 0.0, 1.0) * _1550;
        float _2457 = _1550 / (dot(_2448, _2448) + (_2453 * _2453));
        float _2520;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2520 = 1.0;
                break;
            }
            vec2 _2497 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2499 = abs(_2497 - vec2(0.5));
            _2520 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2497, 0.0).x, clamp((0.5 - max(_2499.x, _2499.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2524 = _2020 + ((((sunColor * clamp(_2444, 0.0, 1.0)) * (_1535 + (_1543 * min((_2457 * _2457) / (max(_2450 * _2450, 0.100000001490116119384765625) * ((_1550 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1535) * (surfaceGlow.w * clamp(-_2444, 0.0, 1.0)))) * (_2443 * _2520));
    }
    else
    {
        _2524 = _2020;
    }
    vec3 _2526;
    _2526 = _2524;
    vec3 _2527;
    int _2529 = 0;
    for (;;)
    {
        bool _2539;
        if (_2529 < 32)
        {
            _2539 = _2529 < lightCount;
        }
        else
        {
            _2539 = false;
        }
        if (_2539)
        {
            vec3 _2544 = lightPlace[_2529].xyz - pass_TEXCOORD0;
            float _2545 = dot(_2544, _2544);
            float _2548 = lightPlace[_2529].w * lightPlace[_2529].w;
            if (_2545 < _2548)
            {
                int _2560 = int(lightColor[_2529].w) & 3;
                vec3 _2573;
                if (_2560 >= 2)
                {
                    _2573 = _2544 + (lightSide[_2529].xyz * clamp((-dot(_2544, lightSide[_2529].xyz)) / max(dot(lightSide[_2529].xyz, lightSide[_2529].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2573 = _2544;
                }
                float _2574 = dot(_2573, _2573);
                vec3 _2577 = _2573 * inversesqrt(max(_2574, 9.9999999747524270787835121154785e-07));
                float _2578 = _2545 / _2548;
                float _2581 = clamp(1.0 - (_2578 * _2578), 0.0, 1.0);
                float _2587 = (_2581 * _2581) / max(_2574, max(lightAim[_2529].w * lightAim[_2529].w, 0.00999999977648258209228515625));
                float _2611;
                if (_2560 == 1)
                {
                    float _2599 = clamp((dot(-_2577, lightAim[_2529].xyz) - lightSide[_2529].x) * lightSide[_2529].y, 0.0, 1.0);
                    _2611 = _2587 * (_2599 * _2599);
                }
                else
                {
                    float _2610;
                    if (_2560 == 2)
                    {
                        _2610 = _2587 * clamp(-dot(_2577, lightAim[_2529].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2610 = _2587;
                    }
                    _2611 = _2610;
                }
                bvec3 _2620 = bvec3((int(lightColor[_2529].w) & 64) != 0);
                vec3 _2625 = normalize(_2577 + _1457);
                vec3 _2626 = cross(_1395, _2625);
                float _2628 = clamp(dot(_2577, _2625), 0.0, 1.0);
                float _2631 = clamp(dot(_1395, _2625), 0.0, 1.0) * _1550;
                float _2635 = _1550 / (dot(_2626, _2626) + (_2631 * _2631));
                vec3 _2647 = (min(lightColor[_2529].xyz * _2611, vec3(1000.0)) * clamp(dot(_1395, _2577), 0.0, 1.0)) * (vec3(_2620.x ? vec3(0.0).x : _1535.x, _2620.y ? vec3(0.0).y : _1535.y, _2620.z ? vec3(0.0).z : _1535.z) + (_1543 * min((_2635 * _2635) / (max(_2628 * _2628, 0.100000001490116119384765625) * ((_1550 * 4.0) + 2.0)), 64.0)));
                bool _2653;
                if (lightColor[_2529].w >= 128.0)
                {
                    _2653 = any(greaterThan(_2647, vec3(0.0)));
                }
                else
                {
                    _2653 = false;
                }
                vec3 _2782;
                if (_2653)
                {
                    float _2657 = max(length(_2544), 0.001000000047497451305389404296875);
                    vec3 _2659 = _2544 / vec3(_2657);
                    float _2664 = max(max(lightAim[_2529].w, 0.0199999995529651641845703125) / _2657, 0.00200000009499490261077880859375);
                    float _2666;
                    _2666 = 1.0;
                    float _2667;
                    int _2669 = 0;
                    for (;;)
                    {
                        bool _2679;
                        if (_2669 < 16)
                        {
                            _2679 = _2669 < capsuleCount;
                        }
                        else
                        {
                            _2679 = false;
                        }
                        if (_2679)
                        {
                            vec3 _2684 = capsuleBodies[_2669].xyz - pass_TEXCOORD0;
                            vec3 _2688 = _2684 - (_2659 * clamp(dot(_2684, _2659), 0.0, _2657));
                            if (dot(_2688, _2688) > (capsuleParts[_2669].z * capsuleParts[_2669].z))
                            {
                                _2667 = _2666;
                                int _2670 = _2669 + 1;
                                _2666 = _2667;
                                _2669 = _2670;
                                continue;
                            }
                            int _2698 = int(capsuleParts[_2669].x);
                            int _2701 = int(capsuleParts[_2669].y);
                            float _2703;
                            _2703 = _2666;
                            float _2704;
                            int _2706 = _2698;
                            for (;;)
                            {
                                bool _2715;
                                if (_2706 < (_2698 + _2701))
                                {
                                    _2715 = _2706 < 96;
                                }
                                else
                                {
                                    _2715 = false;
                                }
                                if (_2715)
                                {
                                    float _2780;
                                    do
                                    {
                                        vec3 _2723 = capsuleFrom[_2706].xyz - pass_TEXCOORD0;
                                        vec3 _2727 = capsuleTo[_2706].xyz - capsuleFrom[_2706].xyz;
                                        float _2729 = max(dot(_2727, _2727), 9.9999999392252902907785028219223e-09);
                                        float _2730 = dot(_2659, _2727);
                                        float _2732 = dot(_2727, _2723);
                                        float _2734 = _2729 - (_2730 * _2730);
                                        vec3 _2739 = _2723 + (_2727 * clamp((-_2732) / _2729, 0.0, 1.0));
                                        if (dot(_2739, _2739) < ((2.25 * capsuleFrom[_2706].w) * capsuleFrom[_2706].w))
                                        {
                                            _2780 = 1.0;
                                            break;
                                        }
                                        float _2755;
                                        if (_2734 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2755 = clamp(((dot(_2659, _2723) * _2729) - (_2730 * _2732)) / _2734, 0.0, _2657);
                                        }
                                        else
                                        {
                                            _2755 = 0.0;
                                        }
                                        vec3 _2761 = _2723 + (_2727 * clamp(((_2730 * _2755) - _2732) / _2729, 0.0, 1.0));
                                        float _2763 = clamp(dot(_2659, _2761), 0.0, _2657);
                                        float _2764 = max(_2763, capsuleFrom[_2706].w);
                                        float _2768 = length(_2761 - (_2659 * _2763)) / _2764;
                                        float _2769 = capsuleFrom[_2706].w / _2764;
                                        _2780 = 1.0 - clamp((min(_2768 + _2769, _2664) - max(_2768 - _2769, -_2664)) / (2.0 * _2664), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2704 = _2703 * _2780;
                                    _2703 = _2704;
                                    _2706++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _2667 = _2703;
                            int _2670 = _2669 + 1;
                            _2666 = _2667;
                            _2669 = _2670;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2782 = _2647 * _2666;
                }
                else
                {
                    _2782 = _2647;
                }
                _2527 = _2526 + _2782;
            }
            else
            {
                _2527 = _2526;
            }
            _2526 = _2527;
            _2529++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2802;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2795 = texture(texture5, pass_TEXCOORD1).xyz;
        _2802 = surfaceGlow.xyz * (_2795 * ((_2795 * ((_2795 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2802 = surfaceGlow.xyz;
    }
    vec3 _2806 = (_2526 + _2802) * exposure;
    vec3 _2879;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2879 = _2806;
            break;
        }
        vec3 _2814 = pass_TEXCOORD0 - viewPos;
        float _2816 = max(length(_2814), 0.001000000047497451305389404296875);
        float _2818 = dot(_2814, sunDirection) / _2816;
        float _2821 = airAhead * airAhead;
        float _2827 = inversesqrt(max((1.0 + _2821) - ((2.0 * airAhead) * _2818), 9.9999997473787516355514526367188e-05));
        float _2856 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2859 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2860 = _2859 - _2856;
        float _2874;
        if (abs(_2860) > 0.001000000047497451305389404296875)
        {
            _2874 = (exp(-_2856) - exp(-_2859)) / _2860;
        }
        else
        {
            _2874 = exp(-_2856);
        }
        _2879 = mix(((airEven * (1.0 + (_2818 * _2818))) + (airForward * ((((1.0 - _2821) * _2827) * _2827) * _2827))) + airAround, _2806, exp((-airHides) * (_2816 * _2874)));
        break;
    } while(false);
    vec3 _2917;
    if (isUnbounded != 0)
    {
        _2917 = _2879;
    }
    else
    {
        vec3 _2916;
        do
        {
            float _2892 = max(_2879.x, max(_2879.y, _2879.z));
            if (_2892 < 0.7599999904632568359375)
            {
                _2916 = _2879;
                break;
            }
            float _2898 = 1.0 - (0.0576000027358531951904296875 / (_2892 + (-0.519999980926513671875)));
            _2916 = mix(mix(vec3(_2898), (_2879 * _2898) / vec3(_2892), vec3(1.0 / ((0.1500000059604644775390625 * (_2892 - _2898)) + 1.0))), mix(_2879, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2879, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2879)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2917 = _2916;
    }
    vec3 _2989;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2989 = _2917;
            break;
        }
        vec3 _2925 = pass_TEXCOORD0 - viewPos;
        float _2930 = sqrt(dot(_2925, _2925) * dot(sunDirection.xz, sunDirection.xz));
        float _2939;
        if (_2930 > 9.9999997473787516355514526367188e-05)
        {
            _2939 = clamp(dot(_2925.xz, sunDirection.xz) / _2930, 0.0, 1.0);
        }
        else
        {
            _2939 = 0.0;
        }
        float _2966 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2969 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2970 = _2969 - _2966;
        float _2984;
        if (abs(_2970) > 0.001000000047497451305389404296875)
        {
            _2984 = (exp(-_2966) - exp(-_2969)) / _2970;
        }
        else
        {
            _2984 = exp(-_2966);
        }
        _2989 = mix(mix(fogColor, fogSunColor, vec3(_2939)) + (fogGlow * pow(clamp(dot(normalize(_2925), sunDirection), 0.0, 1.0), 12.0)), _2917, vec3(exp(((-fogThickness) * length(_2925)) * _2984)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2989, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
