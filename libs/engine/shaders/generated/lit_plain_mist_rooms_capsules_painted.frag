// Made from lit_plain_mist_rooms_capsules_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 6f357bfe647a60e9
vec3 _281;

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
    float _1471 = clamp(mix(_1332.x / _1386, 1.0, _1389), 0.07999999821186065673828125, 1.0);
    vec3 _1472 = dFdx(_1395);
    vec3 _1473 = dFdy(_1395);
    float _1478 = _1471 * _1471;
    float _1484 = sqrt(sqrt(clamp((_1478 * _1478) + min(0.25 * (dot(_1472, _1472) + dot(_1473, _1473)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1486 = _1451 * (1.0 - _1470);
    vec3 _1494 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1451, vec3(_1470)) * _1392;
    vec3 _1499 = normalize(sunDirection);
    float _1500 = _1484 * _1484;
    float _1501 = max(_1500, 0.02999999932944774627685546875);
    vec3 _1502 = _1395 * _1395;
    float _1508 = _1502.x;
    float _1515 = _1502.y;
    float _1523 = _1502.z;
    vec3 _1526 = (((ambientCube[int(_1395.x < 0.0)] * _1508) + (ambientCube[(_1395.y < 0.0) ? 3 : 2] * _1515)) + (ambientCube[(_1395.z < 0.0) ? 5 : 4] * _1523)).xyz;
    float _1571;
    vec3 _1572;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1535 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1540 = _318 * _318;
        vec3 _1565 = ((_1535 * _1535) * bakedRange) * clamp(_1526 / max((((ambientCube[int(_338 < 0.0)] * _1540.x) + (ambientCube[(_364 < 0.0) ? 3 : 2] * _1540.y)) + (ambientCube[(_340 < 0.0) ? 5 : 4] * _1540.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1571 = clamp(dot(_1565, vec3(0.333000004291534423828125)) / max(dot(_1526, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1572 = _1565;
    }
    else
    {
        _1571 = 1.0;
        _1572 = _1526;
    }
    vec3 _1581 = -_1395;
    vec3 _1602 = (((ambientCube[int(_1581.x < 0.0)] * _1508) + (ambientCube[(_1581.y < 0.0) ? 3 : 2] * _1515)) + (ambientCube[(_1581.z < 0.0) ? 5 : 4] * _1523)).xyz;
    vec3 _1609 = reflect(-_1457, _1395);
    vec4 _1611 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1484) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1612 = _1611.x;
    vec2 _1622 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1612 * _1612, exp2((-9.27999973297119140625) * max(dot(_1395, _1457), 0.001000000047497451305389404296875))) * _1612) + _1611.y)) + _1611.zw;
    float _1633;
    _1633 = 0.0;
    float _1634;
    int _1636 = 0;
    for (;;)
    {
        bool _1646;
        if (_1636 < 16)
        {
            _1646 = _1636 < capsuleCount;
        }
        else
        {
            _1646 = false;
        }
        if (_1646)
        {
            vec3 _1651 = capsuleBodies[_1636].xyz - pass_TEXCOORD0;
            if (dot(_1651, _1651) > (capsuleBodies[_1636].w * capsuleBodies[_1636].w))
            {
                _1634 = _1633;
                int _1637 = _1636 + 1;
                _1633 = _1634;
                _1636 = _1637;
                continue;
            }
            int _1661 = int(capsuleParts[_1636].x);
            int _1664 = int(capsuleParts[_1636].y);
            float _1666;
            _1666 = _1633;
            float _1667;
            int _1669 = _1661;
            for (;;)
            {
                bool _1678;
                if (_1669 < (_1661 + _1664))
                {
                    _1678 = _1669 < 96;
                }
                else
                {
                    _1678 = false;
                }
                if (_1678)
                {
                    vec3 _1688 = ((capsuleFrom[_1669].xyz + capsuleTo[_1669].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1688, _1688) < (capsuleTo[_1669].w * capsuleTo[_1669].w))
                    {
                        vec3 _1697 = capsuleFrom[_1669].xyz - pass_TEXCOORD0;
                        vec3 _1698 = capsuleTo[_1669].xyz - pass_TEXCOORD0;
                        vec3 _1699 = _1698 - _1697;
                        float _1701 = max(dot(_1699, _1699), 9.9999999392252902907785028219223e-09);
                        float _1704 = (-dot(_1697, _1699)) / _1701;
                        vec3 _1707 = _1697 + (_1699 * clamp(_1704, 0.0, 1.0));
                        float _1709 = max(length(_1707), capsuleFrom[_1669].w);
                        float _1714 = inversesqrt(_1701);
                        vec3 _1715 = _1699 * _1714;
                        float _1717 = max(length(_1697), capsuleFrom[_1669].w);
                        float _1719 = max(length(_1698), capsuleFrom[_1669].w);
                        float _1745 = capsuleTo[_1669].w - ((0.5 * _1701) * _1714);
                        _1667 = _1666 + ((clamp((((dot(_1395, _1697) / _1717) + (dot(_1395, _1698) / _1719)) + ((2.0 * dot(_1395, _1707)) / _1709)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1709) * _1709) / max(_1745 * _1745, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1669].w * capsuleFrom[_1669].w) / (_1709 * _1709)) + (((0.6366198062896728515625 * capsuleFrom[_1669].w) / max(length(_1697 + (_1699 * _1704)), capsuleFrom[_1669].w)) * abs((dot(_1698, _1715) / _1719) - (dot(_1697, _1715) / _1717)))));
                    }
                    else
                    {
                        _1667 = _1666;
                    }
                    _1666 = _1667;
                    _1669++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1634 = _1666;
            int _1637 = _1636 + 1;
            _1633 = _1634;
            _1636 = _1637;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1759 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _1332.y / _1386)), 1.0, _1389) * exp(-_1633);
    vec3 _1958;
    do
    {
        vec3 _1905;
        bool _1906;
        int _1764 = 0;
        for (;;)
        {
            bool _1775;
            if (_1764 < 4)
            {
                _1775 = _1764 < roomCount;
            }
            else
            {
                _1775 = false;
            }
            if (_1775)
            {
                bool _1791;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1764].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1791 = all(lessThan(pass_TEXCOORD0, roomHigh[_1764].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1791 = false;
                }
                if (_1791)
                {
                    float _1798 = _1609.x;
                    float _1805;
                    if (_1798 < 0.0)
                    {
                        _1805 = min(_1798, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1805 = max(_1798, 9.9999997473787516355514526367188e-06);
                    }
                    float _1806 = _1609.y;
                    float _1813;
                    if (_1806 < 0.0)
                    {
                        _1813 = min(_1806, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1813 = max(_1806, 9.9999997473787516355514526367188e-06);
                    }
                    float _1814 = _1609.z;
                    float _1821;
                    if (_1814 < 0.0)
                    {
                        _1821 = min(_1814, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1821 = max(_1814, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1822 = vec3(_1805, _1813, _1821);
                    vec3 _1830 = max((roomLow[_1764].xyz - pass_TEXCOORD0) / _1822, (roomHigh[_1764].xyz - pass_TEXCOORD0) / _1822);
                    vec3 _1843 = normalize((pass_TEXCOORD0 + (_1822 * max(min(_1830.x, min(_1830.y, _1830.z)), 0.0))) - roomPlace[_1764].xyz);
                    float _1847 = exp2(-floor((clamp((_1484 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1853 = reflectionSize * _1847;
                    vec3 _1863 = _1843 / vec3((abs(_1843.x) + abs(_1843.y)) + abs(_1843.z));
                    vec2 _1881;
                    if (_1863.y >= 0.0)
                    {
                        _1881 = _1863.xz;
                    }
                    else
                    {
                        _1881 = (vec2(1.0) - abs(_1863.zx)) * vec2((_1863.x < 0.0) ? (-1.0) : 1.0, (_1863.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1905 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1847), float(_1764)) + ((((((_1881 * 0.5) + vec2(0.5)) * (_1853 - 2.0)) + vec2(1.0)) / vec2(_1853)) * _1847)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1571, clamp(_1484 * 2.0, 0.0, 1.0));
                    _1906 = true;
                    break;
                }
                _1764++;
                continue;
            }
            else
            {
                _1905 = _281;
                _1906 = false;
                break;
            }
        }
        if (_1906)
        {
            _1958 = _1905;
            break;
        }
        vec3 _1956;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1915 = _1609 * _1609;
                _1956 = (((ambientCube[int(_1609.x < 0.0)] * _1915.x) + (ambientCube[(_1609.y < 0.0) ? 3 : 2] * _1915.y)) + (ambientCube[(_1609.z < 0.0) ? 5 : 4] * _1915.z)).xyz;
                break;
            }
            float _1944 = _1609.y;
            _1956 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1944, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1500, 0.0199999995529651641845703125 + _1500, _1944)));
            break;
        } while(false);
        _1958 = _1956 * _1571;
        break;
    } while(false);
    vec3 _1961 = ((((_1572 * (1.0 + (surfaceMoreSky + (_1389 * paintLook.z)))) + (_1602 * (_1389 * paintLook.w))) * _1486) + (_1958 * ((_1494 * _1622.x) + vec3(_1622.y * clamp(50.0 * _1494.y, 0.0, 1.0))))) * _1759;
    vec3 _1971;
    if (surfaceGlow.w > 0.0)
    {
        _1971 = _1961 + (((_1602 * surfaceGlow.w) * _1486) * _1759);
    }
    else
    {
        _1971 = _1961;
    }
    vec3 _2475;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1986;
        int _1990;
        float _2220;
        do
        {
            _1986 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1987 = dFdx(_1986);
            vec3 _1988 = dFdy(_1986);
            _1990 = shadowsEnabled;
            if (_1990 == 0)
            {
                _2220 = 0.0;
                break;
            }
            float _1994 = dot(_318, _1499);
            if (_1994 <= 0.0)
            {
                _2220 = 1.0;
                break;
            }
            if (_1986.z > 1.0)
            {
                _2220 = 0.0;
                break;
            }
            float _2005 = 1.0 - (32.0 * shadowTexel);
            vec2 _2009 = _1986.xy - vec2(0.5);
            vec2 _2014 = abs((_2009 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _2018 = max(_2014.x, _2014.y) * 2.0;
            bool _2025;
            if (_2018 >= _2005)
            {
                _2025 = shadowCount > 1;
            }
            else
            {
                _2025 = false;
            }
            int _2026 = int(_2025);
            bool _2027 = false;
            bool _2028 = true;
            float _2044;
            if (!_2025)
            {
                _2044 = _2018;
            }
            else
            {
                vec2 _2039 = abs((_2009 * shadowAreas[1].x) + shadowAreas[1].yz);
                _2044 = max(_2039.x, _2039.y) * 2.0;
            }
            if (_2044 >= _2005)
            {
                _2220 = 0.0;
                break;
            }
            float _2052 = sqrt(1.0 - min(_1994 * _1994, 1.0)) / _1994;
            float _2053 = _1987.x;
            float _2054 = _1988.y;
            float _2056 = _1987.y;
            float _2057 = _1988.x;
            float _2060 = _1987.z;
            float _2062 = _1988.z;
            vec3 _2095 = vec3(_1987.xy * shadowAreas[_2026].x, _2060);
            vec3 _2100 = vec3(_1988.xy * shadowAreas[_2026].x, _2062);
            int _2103 = 0;
            int _2104 = 0;
            float _2110 = shadowTexel * 0.75;
            float _2111 = _1986.z - ((shadowTexelDepth / shadowAreas[_2026].x) * (1.0 + (2.5 * min(max(_2052, min(((length(vec2((_2060 * _2054) - (_2056 * _2062), (_2053 * _2062) - (_2060 * _2057))) / max(abs((_2053 * _2054) - (_2056 * _2057)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_2052 * 1.5) + 1.0)), 5.0))));
            vec2 _2117 = abs(_2095.xy) + abs(_2100.xy);
            float _2121 = max(max(_2117.x, _2117.y), 1.0000000116860974230803549289703e-07);
            float _2124 = min(1.0, (10.0 * shadowTexel) / _2121);
            float _2125 = 0.560000002384185791015625 * _2124;
            vec3 _2126 = _2095 * _2125;
            float _2127 = 0.189999997615814208984375 * _2124;
            vec3 _2128 = _2095 * _2127;
            vec3 _2129 = _2100 * _2125;
            vec3 _2130 = _2100 * _2127;
            float _2132 = shadowTexel * (-0.75);
            vec3 _2134 = (_2128 + _2129) + vec3(_2132, _2132, 0.0);
            vec2 _2138 = vec2(float(_2026 - 2 * (_2026 / 2)), 0.0) + vec3(((_2009 * shadowAreas[_2026].x) + vec2(0.5)) + shadowAreas[_2026].yz, _2111).xy;
            vec3 _2151 = (_2126 - _2130) + vec3(_2110, _2132, 0.0);
            vec3 _2165 = (_2130 - _2126) + vec3(_2132, _2110, 0.0);
            vec3 _2179 = (vec3(_2110, _2110, 0.0) - _2128) - _2129;
            float _2192 = 2.5 * shadowTexel;
            float _2203 = clamp(((((((textureLod(shadowMap, vec3((_2138 + _2134.xy) * shadowSpace, _2111 + min(_2134.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2138 + _2151.xy) * shadowSpace, _2111 + min(_2151.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2138 + _2165.xy) * shadowSpace, _2111 + min(_2165.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2138 + _2179.xy) * shadowSpace, _2111 + min(_2179.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2192 / clamp(1.5 * _2121, shadowTexel * 0.3125, _2192), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _2204 = 2;
            int _2205 = 1;
            float _2219;
            if ((_2025 ? 2 : 1) < shadowCount)
            {
                _2219 = 1.0 - _2203;
            }
            else
            {
                _2219 = (1.0 - _2203) * clamp((_2005 - _2044) * 8.3333339691162109375, 0.0, 1.0);
            }
            _2220 = _2219;
            break;
        } while(false);
        float _2225 = max(min(0.20000000298023223876953125, _1499.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _2232 = (1.0 - _2220) * (smoothstep(0.0, _2225, dot(_318, _1499)) * smoothstep(0.0, _2225 * 0.5, dot(normalize(_328), _1499)));
        bool _2239;
        if (_1990 != 0)
        {
            _2239 = shadowCount == 0;
        }
        else
        {
            _2239 = true;
        }
        bool _2245;
        if (!_2239)
        {
            _2245 = _1986.z > 1.0;
        }
        else
        {
            _2245 = true;
        }
        bool _2270;
        if (!_2245)
        {
            int _2251 = shadowCount - 1;
            vec2 _2260 = abs(((_1986.xy - vec2(0.5)) * shadowAreas[_2251].x) + shadowAreas[_2251].yz);
            _2270 = (max(_2260.x, _2260.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _2270 = true;
        }
        float _2394;
        if (_2270)
        {
            float _2276 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2278;
            _2278 = 1.0;
            float _2279;
            int _2281 = 0;
            for (;;)
            {
                bool _2291;
                if (_2281 < 16)
                {
                    _2291 = _2281 < capsuleCount;
                }
                else
                {
                    _2291 = false;
                }
                if (_2291)
                {
                    vec3 _2296 = capsuleBodies[_2281].xyz - pass_TEXCOORD0;
                    vec3 _2300 = _2296 - (_1499 * clamp(dot(_2296, _1499), 0.0, 10000.0));
                    if (dot(_2300, _2300) > (capsuleParts[_2281].z * capsuleParts[_2281].z))
                    {
                        _2279 = _2278;
                        int _2282 = _2281 + 1;
                        _2278 = _2279;
                        _2281 = _2282;
                        continue;
                    }
                    int _2310 = int(capsuleParts[_2281].x);
                    int _2313 = int(capsuleParts[_2281].y);
                    float _2315;
                    _2315 = _2278;
                    float _2316;
                    int _2318 = _2310;
                    for (;;)
                    {
                        bool _2327;
                        if (_2318 < (_2310 + _2313))
                        {
                            _2327 = _2318 < 96;
                        }
                        else
                        {
                            _2327 = false;
                        }
                        if (_2327)
                        {
                            float _2392;
                            do
                            {
                                vec3 _2335 = capsuleFrom[_2318].xyz - pass_TEXCOORD0;
                                vec3 _2339 = capsuleTo[_2318].xyz - capsuleFrom[_2318].xyz;
                                float _2341 = max(dot(_2339, _2339), 9.9999999392252902907785028219223e-09);
                                float _2342 = dot(_1499, _2339);
                                float _2344 = dot(_2339, _2335);
                                float _2346 = _2341 - (_2342 * _2342);
                                vec3 _2351 = _2335 + (_2339 * clamp((-_2344) / _2341, 0.0, 1.0));
                                if (dot(_2351, _2351) < ((2.25 * capsuleFrom[_2318].w) * capsuleFrom[_2318].w))
                                {
                                    _2392 = 1.0;
                                    break;
                                }
                                float _2367;
                                if (_2346 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2367 = clamp(((dot(_1499, _2335) * _2341) - (_2342 * _2344)) / _2346, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2367 = 0.0;
                                }
                                vec3 _2373 = _2335 + (_2339 * clamp(((_2342 * _2367) - _2344) / _2341, 0.0, 1.0));
                                float _2375 = clamp(dot(_1499, _2373), 0.0, 10000.0);
                                float _2376 = max(_2375, capsuleFrom[_2318].w);
                                float _2380 = length(_2373 - (_1499 * _2375)) / _2376;
                                float _2381 = capsuleFrom[_2318].w / _2376;
                                _2392 = 1.0 - clamp((min(_2380 + _2381, _2276) - max(_2380 - _2381, -_2276)) / (2.0 * _2276), 0.0, 1.0);
                                break;
                            } while(false);
                            _2316 = _2315 * _2392;
                            _2315 = _2316;
                            _2318++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2279 = _2315;
                    int _2282 = _2281 + 1;
                    _2278 = _2279;
                    _2281 = _2282;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2394 = _2232 * _2278;
        }
        else
        {
            _2394 = _2232;
        }
        float _2395 = dot(_1395, _1499);
        vec3 _2398 = normalize(_1499 + _1457);
        vec3 _2399 = cross(_1395, _2398);
        float _2401 = clamp(dot(_1499, _2398), 0.0, 1.0);
        float _2404 = clamp(dot(_1395, _2398), 0.0, 1.0) * _1501;
        float _2408 = _1501 / (dot(_2399, _2399) + (_2404 * _2404));
        float _2471;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2471 = 1.0;
                break;
            }
            vec2 _2448 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2450 = abs(_2448 - vec2(0.5));
            _2471 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2448, 0.0).x, clamp((0.5 - max(_2450.x, _2450.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2475 = _1971 + ((((sunColor * clamp(_2395, 0.0, 1.0)) * (_1486 + (_1494 * min((_2408 * _2408) / (max(_2401 * _2401, 0.100000001490116119384765625) * ((_1501 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1486) * (surfaceGlow.w * clamp(-_2395, 0.0, 1.0)))) * (_2394 * _2471));
    }
    else
    {
        _2475 = _1971;
    }
    vec3 _2477;
    _2477 = _2475;
    vec3 _2478;
    int _2480 = 0;
    for (;;)
    {
        bool _2490;
        if (_2480 < 32)
        {
            _2490 = _2480 < lightCount;
        }
        else
        {
            _2490 = false;
        }
        if (_2490)
        {
            vec3 _2495 = lightPlace[_2480].xyz - pass_TEXCOORD0;
            float _2496 = dot(_2495, _2495);
            float _2499 = lightPlace[_2480].w * lightPlace[_2480].w;
            if (_2496 < _2499)
            {
                int _2511 = int(lightColor[_2480].w) & 3;
                vec3 _2524;
                if (_2511 >= 2)
                {
                    _2524 = _2495 + (lightSide[_2480].xyz * clamp((-dot(_2495, lightSide[_2480].xyz)) / max(dot(lightSide[_2480].xyz, lightSide[_2480].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2524 = _2495;
                }
                float _2525 = dot(_2524, _2524);
                vec3 _2528 = _2524 * inversesqrt(max(_2525, 9.9999999747524270787835121154785e-07));
                float _2529 = _2496 / _2499;
                float _2532 = clamp(1.0 - (_2529 * _2529), 0.0, 1.0);
                float _2538 = (_2532 * _2532) / max(_2525, max(lightAim[_2480].w * lightAim[_2480].w, 0.00999999977648258209228515625));
                float _2562;
                if (_2511 == 1)
                {
                    float _2550 = clamp((dot(-_2528, lightAim[_2480].xyz) - lightSide[_2480].x) * lightSide[_2480].y, 0.0, 1.0);
                    _2562 = _2538 * (_2550 * _2550);
                }
                else
                {
                    float _2561;
                    if (_2511 == 2)
                    {
                        _2561 = _2538 * clamp(-dot(_2528, lightAim[_2480].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2561 = _2538;
                    }
                    _2562 = _2561;
                }
                bvec3 _2571 = bvec3((int(lightColor[_2480].w) & 64) != 0);
                vec3 _2576 = normalize(_2528 + _1457);
                vec3 _2577 = cross(_1395, _2576);
                float _2579 = clamp(dot(_2528, _2576), 0.0, 1.0);
                float _2582 = clamp(dot(_1395, _2576), 0.0, 1.0) * _1501;
                float _2586 = _1501 / (dot(_2577, _2577) + (_2582 * _2582));
                vec3 _2598 = (min(lightColor[_2480].xyz * _2562, vec3(1000.0)) * clamp(dot(_1395, _2528), 0.0, 1.0)) * (vec3(_2571.x ? vec3(0.0).x : _1486.x, _2571.y ? vec3(0.0).y : _1486.y, _2571.z ? vec3(0.0).z : _1486.z) + (_1494 * min((_2586 * _2586) / (max(_2579 * _2579, 0.100000001490116119384765625) * ((_1501 * 4.0) + 2.0)), 64.0)));
                bool _2604;
                if (lightColor[_2480].w >= 128.0)
                {
                    _2604 = any(greaterThan(_2598, vec3(0.0)));
                }
                else
                {
                    _2604 = false;
                }
                vec3 _2733;
                if (_2604)
                {
                    float _2608 = max(length(_2495), 0.001000000047497451305389404296875);
                    vec3 _2610 = _2495 / vec3(_2608);
                    float _2615 = max(max(lightAim[_2480].w, 0.0199999995529651641845703125) / _2608, 0.00200000009499490261077880859375);
                    float _2617;
                    _2617 = 1.0;
                    float _2618;
                    int _2620 = 0;
                    for (;;)
                    {
                        bool _2630;
                        if (_2620 < 16)
                        {
                            _2630 = _2620 < capsuleCount;
                        }
                        else
                        {
                            _2630 = false;
                        }
                        if (_2630)
                        {
                            vec3 _2635 = capsuleBodies[_2620].xyz - pass_TEXCOORD0;
                            vec3 _2639 = _2635 - (_2610 * clamp(dot(_2635, _2610), 0.0, _2608));
                            if (dot(_2639, _2639) > (capsuleParts[_2620].z * capsuleParts[_2620].z))
                            {
                                _2618 = _2617;
                                int _2621 = _2620 + 1;
                                _2617 = _2618;
                                _2620 = _2621;
                                continue;
                            }
                            int _2649 = int(capsuleParts[_2620].x);
                            int _2652 = int(capsuleParts[_2620].y);
                            float _2654;
                            _2654 = _2617;
                            float _2655;
                            int _2657 = _2649;
                            for (;;)
                            {
                                bool _2666;
                                if (_2657 < (_2649 + _2652))
                                {
                                    _2666 = _2657 < 96;
                                }
                                else
                                {
                                    _2666 = false;
                                }
                                if (_2666)
                                {
                                    float _2731;
                                    do
                                    {
                                        vec3 _2674 = capsuleFrom[_2657].xyz - pass_TEXCOORD0;
                                        vec3 _2678 = capsuleTo[_2657].xyz - capsuleFrom[_2657].xyz;
                                        float _2680 = max(dot(_2678, _2678), 9.9999999392252902907785028219223e-09);
                                        float _2681 = dot(_2610, _2678);
                                        float _2683 = dot(_2678, _2674);
                                        float _2685 = _2680 - (_2681 * _2681);
                                        vec3 _2690 = _2674 + (_2678 * clamp((-_2683) / _2680, 0.0, 1.0));
                                        if (dot(_2690, _2690) < ((2.25 * capsuleFrom[_2657].w) * capsuleFrom[_2657].w))
                                        {
                                            _2731 = 1.0;
                                            break;
                                        }
                                        float _2706;
                                        if (_2685 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2706 = clamp(((dot(_2610, _2674) * _2680) - (_2681 * _2683)) / _2685, 0.0, _2608);
                                        }
                                        else
                                        {
                                            _2706 = 0.0;
                                        }
                                        vec3 _2712 = _2674 + (_2678 * clamp(((_2681 * _2706) - _2683) / _2680, 0.0, 1.0));
                                        float _2714 = clamp(dot(_2610, _2712), 0.0, _2608);
                                        float _2715 = max(_2714, capsuleFrom[_2657].w);
                                        float _2719 = length(_2712 - (_2610 * _2714)) / _2715;
                                        float _2720 = capsuleFrom[_2657].w / _2715;
                                        _2731 = 1.0 - clamp((min(_2719 + _2720, _2615) - max(_2719 - _2720, -_2615)) / (2.0 * _2615), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2655 = _2654 * _2731;
                                    _2654 = _2655;
                                    _2657++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _2618 = _2654;
                            int _2621 = _2620 + 1;
                            _2617 = _2618;
                            _2620 = _2621;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2733 = _2598 * _2617;
                }
                else
                {
                    _2733 = _2598;
                }
                _2478 = _2477 + _2733;
            }
            else
            {
                _2478 = _2477;
            }
            _2477 = _2478;
            _2480++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2753;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2746 = texture(texture5, pass_TEXCOORD1).xyz;
        _2753 = surfaceGlow.xyz * (_2746 * ((_2746 * ((_2746 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2753 = surfaceGlow.xyz;
    }
    vec3 _2757 = (_2477 + _2753) * exposure;
    vec3 _2830;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2830 = _2757;
            break;
        }
        vec3 _2765 = pass_TEXCOORD0 - viewPos;
        float _2767 = max(length(_2765), 0.001000000047497451305389404296875);
        float _2769 = dot(_2765, sunDirection) / _2767;
        float _2772 = airAhead * airAhead;
        float _2778 = inversesqrt(max((1.0 + _2772) - ((2.0 * airAhead) * _2769), 9.9999997473787516355514526367188e-05));
        float _2807 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2810 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2811 = _2810 - _2807;
        float _2825;
        if (abs(_2811) > 0.001000000047497451305389404296875)
        {
            _2825 = (exp(-_2807) - exp(-_2810)) / _2811;
        }
        else
        {
            _2825 = exp(-_2807);
        }
        _2830 = mix(((airEven * (1.0 + (_2769 * _2769))) + (airForward * ((((1.0 - _2772) * _2778) * _2778) * _2778))) + airAround, _2757, exp((-airHides) * (_2767 * _2825)));
        break;
    } while(false);
    vec3 _2868;
    if (isUnbounded != 0)
    {
        _2868 = _2830;
    }
    else
    {
        vec3 _2867;
        do
        {
            float _2843 = max(_2830.x, max(_2830.y, _2830.z));
            if (_2843 < 0.7599999904632568359375)
            {
                _2867 = _2830;
                break;
            }
            float _2849 = 1.0 - (0.0576000027358531951904296875 / (_2843 + (-0.519999980926513671875)));
            _2867 = mix(mix(vec3(_2849), (_2830 * _2849) / vec3(_2843), vec3(1.0 / ((0.1500000059604644775390625 * (_2843 - _2849)) + 1.0))), mix(_2830, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2830, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2830)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2868 = _2867;
    }
    bool _2873;
    vec3 _2891;
    do
    {
        _2873 = mistAhead.w <= 0.0;
        if (_2873)
        {
            _2891 = viewPos;
            break;
        }
        vec3 _2878 = pass_TEXCOORD0 - mistEye;
        _2891 = mistEye + (_2878 * min(1.0 / max(dot(_2878, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2963;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2963 = _2868;
            break;
        }
        vec3 _2899 = pass_TEXCOORD0 - _2891;
        float _2904 = sqrt(dot(_2899, _2899) * dot(sunDirection.xz, sunDirection.xz));
        float _2913;
        if (_2904 > 9.9999997473787516355514526367188e-05)
        {
            _2913 = clamp(dot(_2899.xz, sunDirection.xz) / _2904, 0.0, 1.0);
        }
        else
        {
            _2913 = 0.0;
        }
        float _2940 = max((_2891.y - fogFloor) * fogThinning, -4.0);
        float _2943 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2944 = _2943 - _2940;
        float _2958;
        if (abs(_2944) > 0.001000000047497451305389404296875)
        {
            _2958 = (exp(-_2940) - exp(-_2943)) / _2944;
        }
        else
        {
            _2958 = exp(-_2940);
        }
        _2963 = mix(mix(fogColor, fogSunColor, vec3(_2913)) + (fogGlow * pow(clamp(dot(normalize(_2899), sunDirection), 0.0, 1.0), 12.0)), _2868, vec3(exp(((-fogThickness) * length(_2899)) * _2958)));
        break;
    } while(false);
    vec3 _3097;
    do
    {
        if (_2873)
        {
            _3097 = _2963;
            break;
        }
        vec3 _2970 = pass_TEXCOORD0 - mistEye;
        float _2974 = dot(_2970, mistAhead.xyz);
        vec2 _2988 = vec2(0.5) + ((vec2(dot(_2970, mistAcross.xyz), dot(_2970, mistUpward.xyz)) * 0.5) / vec2(max(_2974, 9.9999997473787516355514526367188e-05)));
        float _2996 = sqrt(clamp(_2974 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2999 = floor(_2996 + (-0.5));
        float _3000 = (_2996 - 1.0) - _2999;
        float _3001 = _2999 - 1.0;
        vec4 _3026;
        do
        {
            if (_3001 < 0.0)
            {
                _3026 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3016 = mistTile.xy * 0.5;
            _3026 = textureLod(mistMap, (vec2(_3001 - mistTile.z * trunc(_3001 / mistTile.z), floor(_3001 / mistTile.z)) + clamp(_2988, _3016, vec2(1.0) - _3016)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3027 = 0.5 - _3000;
        float _3033 = min(_2999 + 1.0, mistUpward.w - 1.0);
        vec4 _3058;
        do
        {
            if (_3033 < 0.0)
            {
                _3058 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3048 = mistTile.xy * 0.5;
            _3058 = textureLod(mistMap, (vec2(_3033 - mistTile.z * trunc(_3033 / mistTile.z), floor(_3033 / mistTile.z)) + clamp(_2988, _3048, vec2(1.0) - _3048)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3059 = 0.5 + _3000;
        vec4 _3087;
        do
        {
            if (_2999 < 0.0)
            {
                _3087 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3077 = mistTile.xy * 0.5;
            _3087 = textureLod(mistMap, (vec2(_2999 - mistTile.z * trunc(_2999 / mistTile.z), floor(_2999 / mistTile.z)) + clamp(_2988, _3077, vec2(1.0) - _3077)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _3092 = ((_3026 * ((0.5 * _3027) * _3027)) + (_3087 * (0.75 - (_3000 * _3000)))) + (_3058 * ((0.5 * _3059) * _3059));
        _3097 = (_2963 * _3092.w) + _3092.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_3097, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
